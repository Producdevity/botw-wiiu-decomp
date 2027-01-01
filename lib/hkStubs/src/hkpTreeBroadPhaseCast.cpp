// Ray and box casts against the trees of Havok's broad phase. Names follow Havok's conventions, but
// are inferred from how the members are used.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "hkLifoMemory.h"
#include "hkLocalStack.h"
#include "hkcdRay.h"

namespace {

/// Node of a bounding volume tree. Leaves have no second child, and a value instead of the first.
struct hkcdTreeNode {
    f32 min(u32 axis) const { return mMin.v[axis]; }
    f32 max(u32 axis) const { return mMax[axis]; }

    hkVector4 mMin;
    be<f32> mMax[3];
    be<u16> mChildren[2];
};
BOTW_CHECK_SIZE(hkcdTreeNode, 0x20);
BOTW_CHECK_OFFSET(hkcdTreeNode, mChildren, 0x1c);

struct hkcdTree {
    const hkcdTreeNode* getNode(u32 index) const {
        const hkcdTreeNode* nodes = mNodes;
        return nodes + index;
    }

    gptr<const hkcdTreeNode> mNodes;
    BOTW_PAD(0x04, 0x14);
    be<u16> mRoot;
    BOTW_PAD(0x1a, 0x06);
};
BOTW_CHECK_SIZE(hkcdTree, 0x20);

struct hkpBroadPhaseHandleEntry {
    be<u32> mHandle;
    be<u32> mUnused;
};

/// Handles of the objects in a tree.
struct hkpHandleArray {
    gptr<const hkpBroadPhaseHandleEntry> mEntries;
    be<u32> mSize;
    be<u32> mCapacity;
};
BOTW_CHECK_SIZE(hkpHandleArray, 0x0c);

struct hkpCastRayInput {
    hkVector4 mFrom;
    be<s32> mNumCasts;
    gptr<const hkVector4> mToBase;
    be<u32> mToStride;
};
BOTW_CHECK_OFFSET(hkpCastRayInput, mNumCasts, 0x10);

struct hkpCastAabbInput {
    hkVector4 mFrom;
    hkVector4 mTo;
    hkVector4 mHalfExtents;
};

/// Receives the objects that are hit, and returns the fraction at which the cast can stop.
struct hkpBroadPhaseCastCollector {
    f32 addBroadPhaseHandle(u32 handle, u32 castIndex) {
        constexpr u32 cVtableOffset = 0x14;
        const u8* vtable = mVtable;
        return botw::abi::call<f32>(*reinterpret_cast<const be<u32>*>(vtable + cVtableOffset), this,
                                    handle, castIndex);
    }

    gptr<const u8> mVtable;
};

/// A box is cast like a ray, against nodes that are larger by half of its size.
struct ExpandedNodeBox {
    f32 min(u32 axis) const { return mNode.min(axis) - mHalfExtents[axis]; }
    f32 max(u32 axis) const { return mNode.max(axis) + mHalfExtents[axis]; }

    const hkcdTreeNode& mNode;
    const f32* mHalfExtents;
};

/// Visits the leaves that the ray hits. Nearer children are visited first.
template <typename GetBox, typename Visitor>
void castRayThroughTree(const hkcdTree& tree, hkcdRay* ray, const GetBox& getBox,
                        const hkLifoAllocator::ThreadLocal& lifo, const Visitor& visitLeaf) {
    hkLocalStack<be<u16>> stack(lifo);
    if (tree.mRoot == 0)
        return;
    const hkcdTreeNode* node = tree.getNode(tree.mRoot);
    f32 entry;
    if (!ray->intersect(getBox(*node), &entry))
        return;

    while (true) {
        if (node->mChildren[1] != 0) {
            const u16 children[2] = {node->mChildren[1], node->mChildren[0]};
            const hkcdTreeNode* nodes[2] = {tree.getNode(children[0]), tree.getNode(children[1])};
            f32 entries[2];
            const bool is_hit[2] = {ray->intersect(getBox(*nodes[0]), &entries[0]),
                                    ray->intersect(getBox(*nodes[1]), &entries[1])};
            if (is_hit[0] && is_hit[1]) {
                const u32 nearest = entries[1] < entries[0] ? 1 : 0;
                stack.push() = children[1 - nearest];
                node = nodes[nearest];
                continue;
            }
            if (is_hit[0] || is_hit[1]) {
                node = nodes[is_hit[0] ? 0 : 1];
                continue;
            }
        } else {
            ray->mMaxFraction = visitLeaf(static_cast<u16>(node->mChildren[0]));
        }
        if (stack.isEmpty())
            return;
        node = tree.getNode(stack.pop());
    }
}

/// Fraction at the end of the cast. This is a component of a vector that is set to one at startup.
f32 getMaxFraction(u32 component) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<hkVector4>(0x105bb120u)->v[component];
#else
    (void)component;
    return 1.0f;
#endif
}

f32 getOneHalf() {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<f32>>(0x105bb210u);
#else
    return 0.5f;
#endif
}

/// Broad phase that consists of one tree for each kind of object.
class hkpTreeBroadPhase {
  public:
    /// The results of ray number n go to the collector at n * collectorStride.
    void castRay(const hkpCastRayInput* input, hkpBroadPhaseCastCollector* collectors,
                 u32 collectorStride) const;
    void castAabb(const hkpCastAabbInput* input, hkpBroadPhaseCastCollector* collector) const;

  private:
    static constexpr u32 cNumTrees = 4;

    void castRays(const hkpCastRayInput* input, hkpBroadPhaseCastCollector* collectors,
                  u32 collectorStride, const hkLifoAllocator::ThreadLocal& lifo) const;

    /// The last tree has its own handles.
    const hkpHandleArray& getHandles(u32 tree) const { return mHandles[tree == cNumTrees - 1]; }

    template <typename GetBox>
    void castThroughTrees(hkcdRay* ray, const GetBox& getBox,
                          const hkLifoAllocator::ThreadLocal& lifo,
                          hkpBroadPhaseCastCollector* collector) const {
        for (u32 i = 0; i < cNumTrees; ++i) {
            const hkpBroadPhaseHandleEntry* entries = getHandles(i).mEntries;
            castRayThroughTree(mTrees[i], ray, getBox, lifo, [&](u16 value) {
                return collector->addBroadPhaseHandle(entries[value].mHandle, 0);
            });
        }
    }

  public:
    BOTW_PAD(0x00, 0x40);
    hkcdTree mTrees[cNumTrees];
    hkpHandleArray mHandles[2];
};
BOTW_CHECK_OFFSET(hkpTreeBroadPhase, mHandles, 0xc0);

void hkpTreeBroadPhase::castRay(const hkpCastRayInput* input,
                                hkpBroadPhaseCastCollector* collectors, u32 collectorStride) const {
    const hkLifoAllocator::ThreadLocal lifo;
    if (input->mNumCasts > 1) {
        castRays(input, collectors, collectorStride, lifo);
        return;
    }
    hkcdRay ray;
    const hkVector4* to = input->mToBase;
    for (u32 axis = 0; axis < 3; ++axis) {
        ray.mOrigin[axis] = input->mFrom.v[axis];
        ray.setDirection(axis, to->v[axis] - input->mFrom.v[axis]);
    }
    ray.mMaxFraction = getMaxFraction(1);
    castThroughTrees(
        &ray, [](const hkcdTreeNode& node) -> const hkcdTreeNode& { return node; }, lifo,
        collectors);
}

/// Arguments for casts of several rays with the same start.
struct MultiRayQuery {
    gptr<const hkpBroadPhaseHandleEntry> mEntries;
    gptr<gptr<hkpBroadPhaseCastCollector>> mCollectors;
    gptr<hkVector4> mEnds;
    gptr<be<f32>> mFractions; // Two per ray.
    be<u32> mHasSingleCollector;
};

void hkpTreeBroadPhase::castRays(const hkpCastRayInput* input,
                                 hkpBroadPhaseCastCollector* collectors, u32 collectorStride,
                                 const hkLifoAllocator::ThreadLocal& lifo) const {
#if BOTW_GUEST_LAYOUT
    constexpr u32 cCastRaysThroughTreeAddr = 0x041567e0u;
    const auto blockSize = [input](u32 elementSize) {
        return hkLifoAllocator::roundSize(static_cast<u32>(static_cast<s32>(input->mNumCasts)) *
                                          elementSize);
    };

    botw::GuestLocal<MultiRayQuery> query;
    query->mEntries = nullptr;
    u8* collector_block = lifo->allocate(blockSize(4));
    query->mCollectors = reinterpret_cast<gptr<hkpBroadPhaseCastCollector>*>(collector_block);
    u8* end_block = lifo->allocate(blockSize(16));
    query->mEnds = reinterpret_cast<hkVector4*>(end_block);
    u8* fraction_block = lifo->allocate(blockSize(8));
    query->mFractions = reinterpret_cast<be<f32>*>(fraction_block);
    query->mHasSingleCollector = collectorStride == 0 ? 1 : 0;

    u32 collector = botw::host_to_guest(collectors);
    for (s32 i = 0; i < input->mNumCasts; ++i) {
        query->mEnds[i] = *botw::guest_to_host<const hkVector4>(
            input->mToBase.raw() + static_cast<u32>(i) * input->mToStride);
        query->mCollectors[i] = botw::guest_to_host<hkpBroadPhaseCastCollector>(collector);
        query->mFractions[i * 2] = getMaxFraction(0);
        query->mFractions[i * 2 + 1] = getMaxFraction(1);
        collector += collectorStride;
    }

    for (u32 i = 0; i < cNumTrees; ++i) {
        query->mEntries = getHandles(i).mEntries;
        botw::abi::call<void>(cCastRaysThroughTreeAddr, &mTrees[i], input,
                              static_cast<hkVector4*>(query->mEnds),
                              static_cast<s32>(input->mNumCasts), query.ptr());
    }

    lifo->free(reinterpret_cast<u8*>(static_cast<be<f32>*>(query->mFractions)), blockSize(8));
    lifo->free(reinterpret_cast<u8*>(static_cast<hkVector4*>(query->mEnds)), blockSize(16));
    lifo->free(
        reinterpret_cast<u8*>(static_cast<gptr<hkpBroadPhaseCastCollector>*>(query->mCollectors)),
        blockSize(4));
#endif
}

void hkpTreeBroadPhase::castAabb(const hkpCastAabbInput* input,
                                 hkpBroadPhaseCastCollector* collector) const {
    hkcdRay ray;
    f32 half_extents[3];
    f32 center[3];
    const f32 half = getOneHalf();
    for (u32 axis = 0; axis < 3; ++axis) {
        // This is the center and the size of the box at its start.
        const f32 max = input->mFrom.v[axis] + input->mHalfExtents.v[axis];
        const f32 min = input->mFrom.v[axis] - input->mHalfExtents.v[axis];
        center[axis] = (min + max) * half;
        half_extents[axis] = (max - min) * half;
    }
    const f32 max_fraction = getMaxFraction(0);
    const hkLifoAllocator::ThreadLocal lifo;
    for (u32 axis = 0; axis < 3; ++axis) {
        ray.mOrigin[axis] = center[axis];
        ray.setDirection(axis, input->mTo.v[axis] - center[axis]);
    }
    ray.mMaxFraction = max_fraction;
    castThroughTrees(
        &ray, [&](const hkcdTreeNode& node) { return ExpandedNodeBox{node, half_extents}; }, lifo,
        collector);
}

} // namespace

BOTW_EXPORT(0x04146e10, &hkpTreeBroadPhase::castRay);
BOTW_EXPORT(0x04147e30, &hkpTreeBroadPhase::castAabb);

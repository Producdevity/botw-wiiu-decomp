// Ray and box casts against the trees of Havok's broad phase. Names follow Havok's conventions, but
// are inferred from how the members are used.
#include <cmath>
#include <limits>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "hkLifoMemory.h"
#include "math/seadPpcMath.h"

namespace {

struct hkVector4 {
    be<f32> v[4];
};
BOTW_CHECK_SIZE(hkVector4, 0x10);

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

/// hkArray<hkUint16> that starts with 64 elements of temporary memory.
class NodeStack {
  public:
    explicit NodeStack(const hkLifoAllocator::ThreadLocal& lifo) : mLifo(lifo) {
        mBlock = mLifo->allocate(cBlockSize);
        mArray->mData = reinterpret_cast<be<u16>*>(mBlock);
        mArray->mSize = 0;
        mArray->mCapacityAndFlags = cIsNotOwned | cNumLocal;
    }

    ~NodeStack() {
        constexpr u32 cDeallocateVtableOffset = 0x2c;
        mLifo->free(mBlock, cBlockSize);
        const u32 capacity = mArray->mCapacityAndFlags;
        if ((capacity & cIsNotOwned) != 0)
            return;
        const u32 vtable = botw::global_at<be<u32>, cHeapAllocatorAddr>();
        botw::abi::call<void>(readWord(vtable + cDeallocateVtableOffset), cHeapAllocatorAddr,
                              static_cast<be<u16>*>(mArray->mData), (capacity * 2u) & 0x7ffffffeu);
    }

    NodeStack(const NodeStack&) = delete;
    NodeStack& operator=(const NodeStack&) = delete;

    bool isEmpty() const { return mArray->mSize <= 0; }

    void push(u16 node) {
        constexpr u32 cReserveMoreAddr = 0x03f76650u;
        constexpr u32 cCapacityMask = 0x3fffffff;
        if (static_cast<u32>(static_cast<s32>(mArray->mSize)) ==
            (mArray->mCapacityAndFlags & cCapacityMask)) {
            botw::abi::call<void>(cReserveMoreAddr, cHeapAllocatorAddr, mArray.ptr(),
                                  static_cast<u32>(sizeof(u16)));
        }
        const s32 index = mArray->mSize;
        mArray->mSize = index + 1;
        mArray->mData[index] = node;
    }

    u16 pop() {
        mArray->mSize -= 1;
        return mArray->mData[mArray->mSize];
    }

  private:
    static constexpr u32 cHeapAllocatorAddr = 0x105baf54u;
    static constexpr u32 cIsNotOwned = 0x80000000u;
    static constexpr u32 cNumLocal = 64;
    static constexpr u32 cBlockSize = 128;

    struct Array {
        gptr<be<u16>> mData;
        be<s32> mSize;
        be<u32> mCapacityAndFlags;
    };

    static u32 readWord(u32 address) {
#if BOTW_GUEST_LAYOUT
        return *botw::guest_to_host<be<u32>>(address);
#else
        (void)address;
        return 0;
#endif
    }

    const hkLifoAllocator::ThreadLocal& mLifo;
    u8* mBlock;
    mutable botw::GuestLocal<Array> mArray;
};

struct Ray {
    void setDirection(u32 axis, f32 value) {
        constexpr f32 cMinDirection = std::numeric_limits<f32>::min();
        constexpr f32 cHugeValue = 3.402820018375656e+38f;
        const f32 direction = value == 0.0f ? 0.0f : value;
        mInverse[axis] = std::fabs(direction) - cMinDirection >= 0.0f
                             ? sead::ppc::reciprocal(direction)
                             : cHugeValue;
    }

    /// Returns whether the ray enters the box before mMaxFraction, and where.
    template <typename Bounds>
    bool intersect(const hkcdTreeNode& node, const Bounds& bounds, f32* entry) const {
        using sead::ppc::select;
        f32 near = 0.0f;
        f32 far = mMaxFraction;
        for (u32 axis = 0; axis < 3; ++axis) {
            const f32 a = (bounds.min(node, axis) - mOrigin[axis]) * mInverse[axis];
            const f32 b = (bounds.max(node, axis) - mOrigin[axis]) * mInverse[axis];
            const f32 first = a > b ? b : a;
            const f32 last = a > b ? a : b;
            near = axis == 0 ? select(first, first, near) : select(first - near, first, near);
            far = select(last - far, far, last);
        }
        *entry = near;
        return !(near > far);
    }

    f32 mOrigin[3];
    f32 mInverse[3];
    f32 mMaxFraction;
};

/// Bounds for rays.
struct NodeBounds {
    static f32 min(const hkcdTreeNode& node, u32 axis) { return node.min(axis); }
    static f32 max(const hkcdTreeNode& node, u32 axis) { return node.max(axis); }
};

/// A box is cast like a ray, against nodes that are larger by half of its size.
struct ExpandedNodeBounds {
    f32 min(const hkcdTreeNode& node, u32 axis) const {
        return node.min(axis) - mHalfExtents[axis];
    }
    f32 max(const hkcdTreeNode& node, u32 axis) const {
        return node.max(axis) + mHalfExtents[axis];
    }

    f32 mHalfExtents[3];
};

/// Visits the leaves that the ray hits. Nearer children are visited first.
template <typename Bounds, typename Visitor>
void castRayThroughTree(const hkcdTree& tree, Ray* ray, const Bounds& bounds,
                        const hkLifoAllocator::ThreadLocal& lifo, const Visitor& visitLeaf) {
    NodeStack stack(lifo);
    if (tree.mRoot == 0)
        return;
    const hkcdTreeNode* node = tree.getNode(tree.mRoot);
    f32 entry;
    if (!ray->intersect(*node, bounds, &entry))
        return;

    while (true) {
        if (node->mChildren[1] != 0) {
            const u16 children[2] = {node->mChildren[1], node->mChildren[0]};
            const hkcdTreeNode* nodes[2] = {tree.getNode(children[0]), tree.getNode(children[1])};
            f32 entries[2];
            const bool is_hit[2] = {ray->intersect(*nodes[0], bounds, &entries[0]),
                                    ray->intersect(*nodes[1], bounds, &entries[1])};
            if (is_hit[0] && is_hit[1]) {
                const u32 nearest = entries[1] < entries[0] ? 1 : 0;
                stack.push(children[1 - nearest]);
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

/// Initial value of the fraction. All four values of the vector are equal.
f32 getMaxFraction(u32 component) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<hkVector4>(0x105bb120u)->v[component];
#else
    (void)component;
    return std::numeric_limits<f32>::max();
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

    template <typename Bounds>
    void castThroughTrees(Ray* ray, const Bounds& bounds, const hkLifoAllocator::ThreadLocal& lifo,
                          hkpBroadPhaseCastCollector* collector) const {
        for (u32 i = 0; i < cNumTrees; ++i) {
            const hkpBroadPhaseHandleEntry* entries = getHandles(i).mEntries;
            castRayThroughTree(mTrees[i], ray, bounds, lifo, [&](u16 value) {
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
    Ray ray;
    const hkVector4* to = input->mToBase;
    for (u32 axis = 0; axis < 3; ++axis) {
        ray.mOrigin[axis] = input->mFrom.v[axis];
        ray.setDirection(axis, to->v[axis] - input->mFrom.v[axis]);
    }
    ray.mMaxFraction = getMaxFraction(1);
    castThroughTrees(&ray, NodeBounds{}, lifo, collectors);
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
    Ray ray;
    ExpandedNodeBounds bounds;
    f32 center[3];
    const f32 half = getOneHalf();
    for (u32 axis = 0; axis < 3; ++axis) {
        // This is the center and the size of the box at its start.
        const f32 max = input->mFrom.v[axis] + input->mHalfExtents.v[axis];
        const f32 min = input->mFrom.v[axis] - input->mHalfExtents.v[axis];
        center[axis] = (min + max) * half;
        bounds.mHalfExtents[axis] = (max - min) * half;
    }
    const f32 max_fraction = getMaxFraction(0);
    const hkLifoAllocator::ThreadLocal lifo;
    for (u32 axis = 0; axis < 3; ++axis) {
        ray.mOrigin[axis] = center[axis];
        ray.setDirection(axis, input->mTo.v[axis] - center[axis]);
    }
    ray.mMaxFraction = max_fraction;
    castThroughTrees(&ray, bounds, lifo, collector);
}

} // namespace

BOTW_EXPORT(0x04146e10, &hkpTreeBroadPhase::castRay);
BOTW_EXPORT(0x04147e30, &hkpTreeBroadPhase::castAabb);

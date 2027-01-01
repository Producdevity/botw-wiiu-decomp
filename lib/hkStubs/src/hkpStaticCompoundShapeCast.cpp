// Casts against Havok's static compound shape. The names of the functions come from profiling
// labels, and the names of other types follow Havok's conventions.
#include <bit>
#include <limits>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "hkLifoMemory.h"
#include "hkLocalStack.h"
#include "hkMonitorStream.h"
#include "hkTransform.h"
#include "hkcdRay.h"
#include "math/seadPpcMath.h"

namespace {

using sead::ppc::madd;
using sead::ppc::nmsub;

/// Element of an array. Large indices wrap around like 32-bit addresses.
template <typename T> T* getElement(T* array, u32 index) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<T>(botw::host_to_guest(array) + index * static_cast<u32>(sizeof(T)));
#else
    return array + static_cast<s32>(index);
#endif
}

struct hkAabb {
    f32 min(u32 axis) const { return mMin.v[axis]; }
    f32 max(u32 axis) const { return mMax.v[axis]; }

    hkVector4 mMin;
    hkVector4 mMax;
};
BOTW_CHECK_SIZE(hkAabb, 0x20);

/// Node of a tree whose boxes are stored relative to the box of their parent. Each side is moved
/// inwards by the square of a 4-bit number.
struct hkcdCompressedNode {
    static constexpr u8 cHasChildren = 0x80;

    bool isLeaf() const { return (mHighData & cHasChildren) == 0; }
    /// The first child follows its parent. This is the distance of the second one.
    u32 getSecondChildOffset() const {
        return ((static_cast<u32>(mHighData) & 0x7fu) << 16 | mLowData) * 2u;
    }

    u8 mSides[3]; // The upper 4 bits are for the minimum.
    u8 mHighData;
    be<u16> mLowData;
};
BOTW_CHECK_SIZE(hkcdCompressedNode, 0x06);

/// Position in the tree, and the decoded box.
struct NodeCursor {
    hkAabb mAabb;
    be<u32> mIndex;
    BOTW_PAD(0x24, 0x0c);
    gptr<const hkcdCompressedNode> mNode;
};
BOTW_CHECK_OFFSET(NodeCursor, mIndex, 0x20);
BOTW_CHECK_OFFSET(NodeCursor, mNode, 0x30);

struct StackEntry {
    hkAabb mAabb;
    be<u32> mIndex;
    BOTW_PAD(0x24, 0x0c);
};
BOTW_CHECK_SIZE(StackEntry, 0x30);

/// The ray as it is passed to the function that handles leaves.
struct CastRay {
    hkVector4 mOrigin;
    hkVector4 mDirection; // The fourth component is the fraction at which the cast stops.
    hkVector4 mInverse;   // The fourth component has a bit for each positive direction.
    hkVector4 mHalfExtents;
};
BOTW_CHECK_SIZE(CastRay, 0x40);

struct hkpShape;
class hkpStaticCompoundShape;

/// Arguments of the cast for the function that handles leaves.
struct CastAabbQuery {
    hkAabb mAabb;
    hkVector4 mEndCenter;
    hkVector4 mTo;
    gptr<const hkTransform> mTransform;
    gptr<const hkpStaticCompoundShape> mCompound;
    gptr<const hkpShape> mShape;
    gptr<void> mCollector;
    be<f32> mTolerance;
};
BOTW_CHECK_OFFSET(CastAabbQuery, mTransform, 0x40);
BOTW_CHECK_OFFSET(CastAabbQuery, mTolerance, 0x50);

f32 getOneHalf() {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<f32>>(0x105bb210u);
#else
    return 0.5f;
#endif
}

/// 1/226, so that 15 * 15 is almost the whole size of the parent.
f32 getSideScale() {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<f32>>(0x105bb2a0u);
#else
    return 1.0f / 226.0f;
#endif
}

/// Node box that is larger by half of the size of the box that is cast.
struct ExpandedBox {
    f32 min(u32 axis) const { return mBox.min(axis) - mHalfExtents.v[axis]; }
    f32 max(u32 axis) const { return mBox.max(axis) + mHalfExtents.v[axis]; }

    const hkAabb& mBox;
    const hkVector4& mHalfExtents;
};

/// Tree of a compound shape. The values of its leaves are indices of instances.
class hkcdCompressedTree {
  public:
    /// Visits the leaves that a ray hits. Nearer children are visited first. The visitor can change
    /// the fraction of the ray.
    template <typename GetBox, typename Visitor>
    void castRay(hkcdRay* ray, const GetBox& getBox, Visitor& visitor) const;

  private:
    const hkcdCompressedNode* getNode(u32 index) const {
        return getElement(static_cast<const hkcdCompressedNode*>(mNodes), index);
    }

    void moveTo(NodeCursor* cursor, u32 index) const {
        cursor->mIndex = index;
        cursor->mNode = getNode(index);
    }

    void getChild(const NodeCursor& parent, u32 index, NodeCursor* child) const;

  public:
    gptr<const hkcdCompressedNode> mNodes;
    be<s32> mNumNodes;
    BOTW_PAD(0x08, 0x08);
    hkAabb mBounds;
};
BOTW_CHECK_SIZE(hkcdCompressedTree, 0x30);

void hkcdCompressedTree::getChild(const NodeCursor& parent, u32 index, NodeCursor* child) const {
    moveTo(child, index);
    const hkcdCompressedNode* node = child->mNode;
    const f32 scale = getSideScale();
    for (u32 axis = 0; axis < 3; ++axis) {
        const f32 size = (parent.mAabb.max(axis) - parent.mAabb.min(axis)) * scale;
        const s32 from_min = node->mSides[axis] >> 4;
        const s32 from_max = node->mSides[axis] & 0xf;
        child->mAabb.mMin.v[axis] =
            madd(size, static_cast<f32>(from_min * from_min), parent.mAabb.min(axis));
        child->mAabb.mMax.v[axis] =
            nmsub(size, static_cast<f32>(from_max * from_max), parent.mAabb.max(axis));
    }
    child->mAabb.mMin.v[3] = 0.0f;
    child->mAabb.mMax.v[3] = 0.0f;
}

template <typename GetBox, typename Visitor>
void hkcdCompressedTree::castRay(hkcdRay* ray, const GetBox& getBox, Visitor& visitor) const {
    const hkLifoAllocator::ThreadLocal lifo;
    hkLocalStack<StackEntry> stack(lifo);
    if (mNumNodes == 0)
        return;

    botw::GuestLocal<NodeCursor> cursor;
    cursor->mAabb = mBounds;
    moveTo(cursor.ptr(), 0);
    f32 entry;
    if (!ray->intersect(getBox(cursor->mAabb), &entry))
        return;

    visitor.start();
    while (true) {
        if (!cursor->mNode->isLeaf()) {
            NodeCursor children[2];
            const u32 index = cursor->mIndex;
            getChild(*cursor, index + 1, &children[0]);
            getChild(*cursor, index + cursor->mNode->getSecondChildOffset(), &children[1]);
            f32 entries[2];
            const bool is_hit[2] = {ray->intersect(getBox(children[0].mAabb), &entries[0]),
                                    ray->intersect(getBox(children[1].mAabb), &entries[1])};
            if (is_hit[0] && is_hit[1]) {
                const u32 nearest = entries[1] < entries[0] ? 1 : 0;
                const NodeCursor& other = children[1 - nearest];
                StackEntry& stored = stack.push();
                stored.mAabb = other.mAabb;
                stored.mIndex = static_cast<u32>(other.mIndex);
                *cursor = children[nearest];
                continue;
            }
            if (is_hit[0] || is_hit[1]) {
                *cursor = children[is_hit[0] ? 0 : 1];
                continue;
            }
        } else {
            visitor.visitLeaf(cursor.ptr(), ray);
        }
        if (stack.isEmpty())
            return;
        const StackEntry& stored = stack.pop();
        cursor->mAabb = stored.mAabb;
        moveTo(cursor.ptr(), stored.mIndex);
    }
}

struct hkpShape {
    static constexpr u32 cVtableOffset_GetAabb = 0x34;
    static constexpr u32 cVtableOffset_CastRay = 0x3c;
    static constexpr u32 cVtableOffset_CastRayWithCollector = 0x44;

    u32 getFunction(u32 vtable_offset) const {
        const u8* vtable = mVtable;
        return *reinterpret_cast<const be<u32>*>(vtable + vtable_offset);
    }
    /// Shape collections return their own keys.
    bool isCollection() const { return mType == 10 || mType == 11; }

    gptr<const u8> mVtable;
    BOTW_PAD(0x04, 0x04);
    u8 mType;
};
BOTW_CHECK_OFFSET(hkpShape, mType, 0x08);

/// Shape in the compound.
struct hkpShapeInstance {
    enum Flag : u32 {
        cFlag_IsLeafShape = 0x1,
        cFlag_HasTransform = 0x2,
        cFlag_HasScale = 0x4,
        cFlag_IsDisabled = 0x10,
        cFlag_HasFilterMask = 0x60,
    };

    /// The flags are stored in the unused component of the translation.
    u32 getFlags() const {
        return *reinterpret_cast<const be<u32>*>(&mTransform.mTranslation.v[3]);
    }

    hkQsTransform mTransform;
    gptr<const hkpShape> mShape;
    BOTW_PAD(0x34, 0x0c);
};
BOTW_CHECK_SIZE(hkpShapeInstance, 0x40);

class hkpStaticCompoundShape {
  public:
    /// Finds the instances that a moving shape can hit.
    void castAabb(const hkpShape* shape, const hkTransform* transform, const hkVector4* to,
                  void* collector, f32 tolerance) const;

    BOTW_PAD(0x00, 0x18);
    u8 mNumBitsForChildKey;
    BOTW_PAD(0x19, 0x07);
    gptr<const hkpShapeInstance> mInstances;
    BOTW_PAD(0x24, 0x1c);
    hkcdCompressedTree mTree;
};
BOTW_CHECK_OFFSET(hkpStaticCompoundShape, mNumBitsForChildKey, 0x18);
BOTW_CHECK_OFFSET(hkpStaticCompoundShape, mInstances, 0x20);
BOTW_CHECK_OFFSET(hkpStaticCompoundShape, mTree, 0x40);

/// Passes leaves on to another function.
struct AabbCastVisitor {
    void start() {}
    void visitLeaf(const NodeCursor* cursor, hkcdRay* ray) {
        constexpr u32 cVisitLeafAddr = 0x04136658u;
        botw::abi::call<void>(cVisitLeafAddr, mQuery, cursor, mRay);
        ray->mMaxFraction = mRay->mDirection.v[3];
    }

    const CastAabbQuery* mQuery;
    CastRay* mRay;
};

void hkpStaticCompoundShape::castAabb(const hkpShape* shape, const hkTransform* transform,
                                      const hkVector4* to, void* collector, f32 tolerance) const {
    constexpr u32 cStartLabelAddr = 0x1040d720u; // "TtSCS::castAabb"
    constexpr u32 cEndLabelAddr = 0x1040d7ccu;

    hkMonitorStream* stream = hkMonitorStream::getInstance();
    stream->add(cStartLabelAddr);

    botw::GuestLocal<CastAabbQuery> query;
    query->mTo = *to;
    query->mTransform = transform;
    query->mCompound = this;
    query->mShape = shape;
    query->mCollector = collector;
    query->mTolerance = tolerance;
    botw::abi::call<void>(shape->getFunction(hkpShape::cVtableOffset_GetAabb), shape, transform,
                          &query->mAabb, tolerance);

    botw::GuestLocal<CastRay> ray;
    const f32 half = getOneHalf();
    u32 positive_axes = 0;
    for (u32 i = 0; i < 4; ++i) {
        const f32 min = query->mAabb.mMin.v[i];
        const f32 max = query->mAabb.mMax.v[i];
        const f32 center = (min + max) * half;
        query->mEndCenter.v[i] = center + (to->v[i] - transform->mTranslation.v[i]);
        ray->mOrigin.v[i] = center;
        ray->mHalfExtents.v[i] = (max - min) * half;
        if (i == 3)
            break;
        const f32 direction = hkcdRay::normalizeZero(query->mEndCenter.v[i] - center);
        ray->mDirection.v[i] = direction;
        ray->mInverse.v[i] = hkcdRay::invertDirection(direction);
        if (!(-(direction + std::numeric_limits<f32>::min()) >= 0.0f))
            positive_axes |= 1u << i;
    }
    ray->mDirection.v[3] = 1.0f;
    constexpr u32 cIntInRealTag = 0x3f000000; // Makes the bits a valid float.
    *reinterpret_cast<be<u32>*>(&ray->mInverse.v[3]) = positive_axes | cIntInRealTag;

    hkcdRay cast_ray;
    for (u32 axis = 0; axis < 3; ++axis) {
        cast_ray.mOrigin[axis] = ray->mOrigin.v[axis];
        cast_ray.mInverse[axis] = ray->mInverse.v[axis];
    }
    cast_ray.mMaxFraction = ray->mDirection.v[3];
    AabbCastVisitor visitor{query.ptr(), ray.ptr()};
    mTree.castRay(
        &cast_ray, [&](const hkAabb& box) { return ExpandedBox{box, ray->mHalfExtents}; }, visitor);
    stream->add(cEndLabelAddr);
}

struct hkpCdBody {
    gptr<const void> mShape;
    be<u32> mShapeKey;
    gptr<const void> mMotion;
    gptr<const hkpCdBody> mParent;
};
BOTW_CHECK_SIZE(hkpCdBody, 0x10);

struct hkpShapeRayCastInput {
    hkVector4 mFrom;
    hkVector4 mTo;
    be<u32> mFilterInfo;
    be<u32> mFilter;
    be<u32> mUserData[2];
};
BOTW_CHECK_SIZE(hkpShapeRayCastInput, 0x30);

struct hkpShapeRayCastOutput {
    hkVector4 mNormal;
    be<f32> mHitFraction;
    be<s32> mExtraInfo;
    be<u32> mPadding[2];
    be<u32> mShapeKeys[8]; // Path through nested shapes that ends with an invalid key.
    be<s32> mShapeKeyIndex;
};
BOTW_CHECK_OFFSET(hkpShapeRayCastOutput, mShapeKeys, 0x20);
BOTW_CHECK_OFFSET(hkpShapeRayCastOutput, mShapeKeyIndex, 0x40);

constexpr u32 cInvalidShapeKey = 0xffffffffu;

/// State of a ray cast for all instances.
struct RayCastQuery {
    gptr<const hkpStaticCompoundShape> mCompound;
    BOTW_PAD(0x04, 0x0c);
    hkpShapeRayCastInput mInput; // The end moves to the closest hit.
    gptr<hkpShapeRayCastOutput> mOutput;
    be<f32> mHitFraction;
    BOTW_PAD(0x48, 0x18);
    be<u32> mHitInstance;
    gptr<const hkpCdBody> mCdBody;
    gptr<void> mCollector;
};
BOTW_CHECK_OFFSET(RayCastQuery, mInput, 0x10);
BOTW_CHECK_OFFSET(RayCastQuery, mOutput, 0x40);
BOTW_CHECK_OFFSET(RayCastQuery, mHitInstance, 0x60);
BOTW_CHECK_OFFSET(RayCastQuery, mCollector, 0x68);

/// Collector that applies the filters of the instance, and passes hits on to another collector.
struct InstanceRayCollector {
    be<f32> mEarlyOutFraction;
    be<u32> mVtable;
    gptr<const RayCastQuery> mQuery;
    be<u32> mInstanceIndex;
    gptr<const hkpShapeInstance> mInstance;
    u8 mHasFilterMask;
    u8 mHasTransform;
    gptr<void> mCollector;
    gptr<const hkpCdBody> mCdBody;
};
BOTW_CHECK_SIZE(InstanceRayCollector, 0x20);
BOTW_CHECK_OFFSET(InstanceRayCollector, mHasFilterMask, 0x14);

/// Collector that keeps the closest hit.
struct ClosestRayHitCollector {
    be<f32> mEarlyOutFraction;
    be<u32> mVtable;
    BOTW_PAD(0x08, 0x08);
    hkpShapeRayCastOutput mHit;
    BOTW_PAD(0x54, 0x0c);
    be<u32> mRootCollidable; // Zero if nothing has been hit.
};
BOTW_CHECK_OFFSET(ClosestRayHitCollector, mHit, 0x10);
BOTW_CHECK_OFFSET(ClosestRayHitCollector, mRootCollidable, 0x60);

/// Objects that are passed to the shape of an instance.
struct InstanceCall {
    hkpCdBody mShapeBody;
    InstanceRayCollector mInstanceCollector;
    hkpCdBody mCompoundBody;
    hkpShapeRayCastInput mInput;
    BOTW_PAD(0x70, 0x80);
    ClosestRayHitCollector mClosestHit;
};
BOTW_CHECK_OFFSET(InstanceCall, mInput, 0x40);
BOTW_CHECK_OFFSET(InstanceCall, mClosestHit, 0xf0);

class RayCastVisitor {
  public:
    RayCastVisitor(RayCastQuery* query, const CastRay* ray) : mQuery(query), mRay(ray) {}

    void start() {
#if BOTW_GUEST_LAYOUT
        constexpr u32 cTlsGetAddr = 0x04005288u;
        constexpr u32 cStreamTlsIndexAddr = 0x1045cc1cu;
        mStream = botw::abi::call<gptr<hkMonitorStream>*>(cTlsGetAddr, cStreamTlsIndexAddr);
#endif
    }

    void visitLeaf(const NodeCursor* cursor, hkcdRay* ray);

  private:
    void transformInput(const hkpShapeInstance* instance, hkpShapeRayCastInput* input) const;
    bool castClosest(const hkpShapeInstance* instance, InstanceCall* call);
    bool castFiltered(const hkpShapeInstance* instance, InstanceCall* call);
    void castWithCollector(const hkpShapeInstance* instance, InstanceCall* call);
    void setInstanceCollector(const hkpShapeInstance* instance, void* collector, bool has_transform,
                              InstanceCall* call) const;
    void shortenRay(hkcdRay* ray);

    u32 getInstanceKey() const {
        return sead::ppc::shiftLeft(mInstanceIndex, mQuery->mCompound->mNumBitsForChildKey);
    }

    RayCastQuery* mQuery;
    const CastRay* mRay;
#if BOTW_GUEST_LAYOUT
    gptr<hkMonitorStream>* mStream = nullptr;
#endif
    u32 mInstanceIndex = 0;
};

/// Converts the ray to the space of the instance.
void RayCastVisitor::transformInput(const hkpShapeInstance* instance,
                                    hkpShapeRayCastInput* input) const {
    const u32 flags = instance->getFlags();
    if ((flags & hkpShapeInstance::cFlag_HasTransform) == 0)
        return;
    botw::GuestLocal<hkTransform> transform;
    instance->mTransform.copyToTransform(transform.ptr());
    const hkVector4* columns = transform->mRotation.mColumns;
    for (hkVector4* point : {&input->mFrom, &input->mTo}) {
        f32 offset[3];
        for (u32 axis = 0; axis < 3; ++axis)
            offset[axis] = point->v[axis] - transform->mTranslation.v[axis];
        const auto rotate = [&](f32 x, f32 y, f32 z) {
            return madd(z, offset[2], madd(y, offset[1], x * offset[0]));
        };
        for (u32 axis = 0; axis < 3; ++axis)
            point->v[axis] = rotate(columns[axis].v[0], columns[axis].v[1], columns[axis].v[2]);
        // The unused component has no meaning. This is a side effect of processing pairs.
        point->v[3] = rotate(columns[2].v[1], columns[2].v[0], columns[2].v[3]);
        if ((flags & hkpShapeInstance::cFlag_HasScale) != 0) {
            for (u32 i = 0; i < 4; ++i)
                point->v[i] = point->v[i] * sead::ppc::reciprocal(instance->mTransform.mScale.v[i]);
        }
    }
}

/// Without filters, the shape writes the result directly.
bool RayCastVisitor::castClosest(const hkpShapeInstance* instance, InstanceCall* call) {
    const hkpShape* shape = instance->mShape;
    // The result is a struct with a single byte, which is returned in the upper bits.
    const u32 is_hit =
        botw::abi::call<u32>(shape->getFunction(hkpShape::cVtableOffset_CastRay), shape,
                             &call->mInput, static_cast<hkpShapeRayCastOutput*>(mQuery->mOutput));
    if (is_hit >> 24 == 0)
        return false;

    hkpShapeRayCastOutput* output = mQuery->mOutput;
    const s32 level = output->mShapeKeyIndex;
    be<u32>* key = getElement(&output->mShapeKeys[0], static_cast<u32>(level));
    const u32 child_key = *key;
    const bool is_nested =
        (instance->getFlags() & hkpShapeInstance::cFlag_IsLeafShape) != 0 && shape->isCollection();
    if (is_nested || child_key == cInvalidShapeKey) {
        *key = getInstanceKey();
        *getElement(&output->mShapeKeys[0], static_cast<u32>(level) + 1u) = cInvalidShapeKey;
    } else {
        *key = getInstanceKey() | child_key;
    }
    return true;
}

void RayCastVisitor::setInstanceCollector(const hkpShapeInstance* instance, void* collector,
                                          bool has_transform, InstanceCall* call) const {
    constexpr u32 cVtableAddr = 0x1040d810u;
    InstanceRayCollector& self = call->mInstanceCollector;
    self.mEarlyOutFraction = 1.0f;
    self.mVtable = cVtableAddr;
    self.mQuery = mQuery;
    self.mInstanceIndex = mInstanceIndex;
    self.mInstance = instance;
    self.mHasFilterMask =
        (instance->getFlags() & hkpShapeInstance::cFlag_HasFilterMask) != 0 ? 1 : 0;
    self.mHasTransform = has_transform ? 1 : 0;
    self.mCollector = collector;
    self.mCdBody = &call->mShapeBody;
}

bool RayCastVisitor::castFiltered(const hkpShapeInstance* instance, InstanceCall* call) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 cMemcpyAddr = 0x04005298u;
    constexpr u32 cClosestHitVtableAddr = 0x1043dac4u;
    const void* identity = botw::guest_to_host<const void>(0x105bb2c0u);
    const hkpShape* shape = instance->mShape;

    ClosestRayHitCollector& closest = call->mClosestHit;
    closest.mEarlyOutFraction = 1.0f;
    closest.mVtable = cClosestHitVtableAddr;
    closest.mHit.mHitFraction = 1.0f;
    closest.mHit.mExtraInfo = -1;
    closest.mHit.mShapeKeys[0] = cInvalidShapeKey;
    closest.mHit.mShapeKeyIndex = 0;
    closest.mRootCollidable = 0;

    call->mCompoundBody.mShape = static_cast<const hkpStaticCompoundShape*>(mQuery->mCompound);
    call->mCompoundBody.mShapeKey = cInvalidShapeKey;
    call->mCompoundBody.mMotion = identity;
    call->mCompoundBody.mParent = nullptr;
    call->mShapeBody.mShape = shape;
    call->mShapeBody.mShapeKey = 0;
    call->mShapeBody.mMotion = identity;
    call->mShapeBody.mParent = &call->mCompoundBody;
    setInstanceCollector(instance, &closest, false, call);
    botw::abi::call<void>(shape->getFunction(hkpShape::cVtableOffset_CastRayWithCollector), shape,
                          &call->mInput, &call->mShapeBody, &call->mInstanceCollector);
    if (closest.mRootCollidable == 0)
        return false;

    hkpShapeRayCastOutput* output = mQuery->mOutput;
    const bool is_first_level = output->mShapeKeyIndex == 0;
    output->mNormal = closest.mHit.mNormal;
    output->mHitFraction = static_cast<f32>(closest.mHit.mHitFraction);
    output->mExtraInfo = static_cast<s32>(closest.mHit.mExtraInfo);
    botw::abi::call<void>(cMemcpyAddr, &output->mPadding[0], &closest.mHit.mPadding[0], 8u);
    if (is_first_level) {
        botw::abi::call<void>(cMemcpyAddr, &output->mShapeKeys[0], &closest.mHit.mShapeKeys[0],
                              32u);
        output->mShapeKeyIndex = static_cast<s32>(closest.mHit.mShapeKeyIndex);
    } else {
        // Append the keys to the ones of the outer shapes.
        const u32 level = static_cast<u32>(static_cast<s32>(output->mShapeKeyIndex));
        u32 key;
        u32 i = 0;
        do {
            key = closest.mHit.mShapeKeys[i];
            *getElement(&output->mShapeKeys[0], level + i) = key;
            ++i;
        } while (key != cInvalidShapeKey);
    }
    return true;
#else
    (void)instance;
    (void)call;
    return false;
#endif
}

/// Reports all hits. The ray is not shortened here.
void RayCastVisitor::castWithCollector(const hkpShapeInstance* instance, InstanceCall* call) {
    const hkpShape* shape = instance->mShape;
    const hkpCdBody* body = mQuery->mCdBody;
    call->mShapeBody.mShape = shape;
    call->mShapeBody.mShapeKey = 0;
    call->mShapeBody.mMotion = static_cast<const void*>(body->mMotion);
    call->mShapeBody.mParent = body;
    setInstanceCollector(instance, mQuery->mCollector,
                         (instance->getFlags() & hkpShapeInstance::cFlag_HasTransform) != 0, call);
    botw::abi::call<void>(shape->getFunction(hkpShape::cVtableOffset_CastRayWithCollector), shape,
                          &call->mInput, &call->mShapeBody, &call->mInstanceCollector);
}

/// Moves the end of the ray to the last hit.
void RayCastVisitor::shortenRay(hkcdRay* ray) {
    const f32 fraction = mQuery->mOutput->mHitFraction * ray->mMaxFraction;
    mQuery->mHitFraction = fraction;
    ray->mMaxFraction = fraction;
    for (u32 i = 0; i < 4; ++i) {
        const f32 direction = i < 3 ? static_cast<f32>(mRay->mDirection.v[i]) : fraction;
        mQuery->mInput.mTo.v[i] = madd(direction, fraction, mRay->mOrigin.v[i]);
    }
    mQuery->mOutput->mHitFraction = 1.0f;
    mQuery->mHitInstance = mInstanceIndex;
}

void RayCastVisitor::visitLeaf(const NodeCursor* cursor, hkcdRay* ray) {
    constexpr u32 cStartLabelAddr = 0x1040d898u; // "TtRayCastQuery::processLeaf"
    constexpr u32 cEndLabelAddr = 0x1040d7ccu;
#if BOTW_GUEST_LAYOUT
    hkMonitorStream* stream = *mStream;
#else
    hkMonitorStream* stream = hkMonitorStream::getInstance();
#endif
    stream->add(cStartLabelAddr);

    const hkcdCompressedNode* node = cursor->mNode;
    mInstanceIndex = static_cast<u32>(node->mHighData) << 16 | node->mLowData;
    const hkpShapeInstance* instances = mQuery->mCompound->mInstances;
    const hkpShapeInstance* instance = getElement(instances, mInstanceIndex);
    const u32 flags = instance->getFlags();
    if ((flags & hkpShapeInstance::cFlag_IsDisabled) == 0) {
        botw::GuestLocal<InstanceCall> call;
        call->mInput = mQuery->mInput;
        transformInput(instance, &call->mInput);
        if (mQuery->mCollector) {
            castWithCollector(instance, call.ptr());
        } else {
            const bool has_filter =
                call->mInput.mFilter != 0 || (flags & hkpShapeInstance::cFlag_HasFilterMask) != 0;
            const bool is_hit =
                has_filter ? castFiltered(instance, call.ptr()) : castClosest(instance, call.ptr());
            if (is_hit)
                shortenRay(ray);
        }
    }
    stream->add(cEndLabelAddr);
}

struct RayCastInput {
    hkVector4 mOrigin;
    hkVector4 mDirection;
    hkVector4 mInverse;
};

/// Returns two copies of the fraction at which the ray ends.
[[maybe_unused]] u64 castRay(const hkcdCompressedTree* tree, const RayCastInput* input,
                             RayCastQuery* query) {
    CastRay ray_data;
    ray_data.mOrigin = input->mOrigin;
    ray_data.mDirection = input->mDirection;
    hkcdRay ray;
    for (u32 axis = 0; axis < 3; ++axis) {
        ray.mOrigin[axis] = input->mOrigin.v[axis];
        ray.mInverse[axis] = input->mInverse.v[axis];
    }
    ray.mMaxFraction = input->mDirection.v[3];

    RayCastVisitor visitor(query, &ray_data);
    tree->castRay(&ray, [](const hkAabb& box) -> const hkAabb& { return box; }, visitor);
    const u32 fraction = std::bit_cast<u32>(ray.mMaxFraction);
    return static_cast<u64>(fraction) << 32 | fraction;
}

} // namespace

BOTW_EXPORT(0x04137ff4, &castRay);
BOTW_EXPORT(0x04132780, &hkpStaticCompoundShape::castAabb);

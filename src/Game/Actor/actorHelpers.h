// Actor views and helpers shared by actions, AIs, queries and behaviors.
// Verified against Wii U v208.
#pragma once

#include <array>
#include <bit>
#include <limits>

#include "Game/Actor/Action/actionCommon.h"
#include "container/seadBuffer.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"
#include "random/seadRandom.h"

namespace uking::actor {

namespace detail = uking::action::detail;

struct MapObjectLinks {
    BOTW_PAD(0x00, 0x08);
    sead::Buffer<gptr<void>> mObjects;
};
BOTW_CHECK_OFFSET(MapObjectLinks, mObjects, 0x08);

struct MapObjectView {
    BOTW_PAD(0x00, 0x28);
    gptr<MapObjectLinks> mLinks;
};
BOTW_CHECK_OFFSET(MapObjectView, mLinks, 0x28);

struct ModelView;

struct ActorView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const void> mVtable;
    BOTW_PAD(0xec, 0x08);
    gptr<void> mMainBody;
    BOTW_PAD(0xf8, 0x100);
    be<f32> mMtx[3][4];
    BOTW_PAD(0x228, 0x34);
    sead::Vector3f mVelocity;
    sead::Vector3f mAngularVelocity;
    sead::Vector3f mScale;
    BOTW_PAD(0x280, 0xb0);
    gptr<ModelView> mModel;
    BOTW_PAD(0x334, 0x30);
    be<u32> mFlags;
    BOTW_PAD(0x368, 0x24);
    gptr<void> mAwareness;
    BOTW_PAD(0x390, 0x04);
    gptr<void> mASList;
    BOTW_PAD(0x398, 0x164);
    gptr<MapObjectView> mMapObject;

    static constexpr s32 kVtableOffset = 0xe8;

    sead::Vector3f getPosition() const {
        return {static_cast<f32>(mMtx[0][3]), static_cast<f32>(mMtx[1][3]),
                static_cast<f32>(mMtx[2][3])};
    }
};
BOTW_CHECK_OFFSET(ActorView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(ActorView, mMainBody, 0xf4);
BOTW_CHECK_OFFSET(ActorView, mMtx, 0x1f8);
BOTW_CHECK_OFFSET(ActorView, mVelocity, 0x25c);
BOTW_CHECK_OFFSET(ActorView, mAngularVelocity, 0x268);
BOTW_CHECK_OFFSET(ActorView, mScale, 0x274);
BOTW_CHECK_OFFSET(ActorView, mModel, 0x330);
BOTW_CHECK_OFFSET(ActorView, mFlags, 0x364);
BOTW_CHECK_OFFSET(ActorView, mAwareness, 0x38c);
BOTW_CHECK_OFFSET(ActorView, mASList, 0x394);
BOTW_CHECK_OFFSET(ActorView, mMapObject, 0x4fc);

/// Actor that is made of several sub-actors (swarms).
struct SwarmSubActor {
    BOTW_PAD(0x00, 0x58);
    sead::Vector3f mHomePos;
    sead::Vector3f mOffset;
};
BOTW_CHECK_OFFSET(SwarmSubActor, mHomePos, 0x58);
BOTW_CHECK_OFFSET(SwarmSubActor, mOffset, 0x64);

struct SwarmActorView {
    BOTW_PAD(0x00, 0xe8c);
    sead::Buffer<gptr<SwarmSubActor>> mSubActors;
};
BOTW_CHECK_OFFSET(SwarmActorView, mSubActors, 0xe8c);

inline ActorView* actorView(const gptr<ksys::act::Actor>& actor) {
    return static_cast<ActorView*>(static_cast<void*>(detail::ptrOf(actor)));
}

struct ModelUnitView {
    BOTW_PAD(0x00, 0x74);
    gptr<const void> mVtable;
    BOTW_PAD(0x78, 0x24);
    gptr<gptr<void>> mSkeleton;

    static constexpr s32 kVtableOffset = 0x74;
};
BOTW_CHECK_OFFSET(ModelUnitView, mVtable, 0x74);
BOTW_CHECK_OFFSET(ModelUnitView, mSkeleton, 0x9c);

struct ModelView {
    BOTW_PAD(0x00, 0x1c);
    be<u32> mUnitNum;
    BOTW_PAD(0x20, 0x04);
    gptr<gptr<gptr<ModelUnitView>>> mUnits;

    /// Entry of a model unit, or null for an index that is out of range.
    gptr<ModelUnitView>* getUnitEntry(s32 index) const {
        const auto unit_index = static_cast<u32>(index);
        return unit_index < mUnitNum ? detail::ptrOf(detail::ptrOf(mUnits)[unit_index]) : nullptr;
    }
};
BOTW_CHECK_OFFSET(ModelView, mUnitNum, 0x1c);
BOTW_CHECK_OFFSET(ModelView, mUnits, 0x24);

/// gsys::BoneAccessKey
struct BoneKey {
    be<s16> mModelUnitIndex;
    be<s16> mBoneIndex;

    bool isValid() const { return mModelUnitIndex != -1 && mBoneIndex != -1; }
};
BOTW_CHECK_SIZE(BoneKey, 0x04);

/// Runtime type info that the game registers on first use.
struct RuntimeType {
    u32 guard;
    u32 info;
    u32 vtable;
};

/// sead::DynamicCast for an object that keeps its vtable pointer at VptrOffset.
template <typename T, RuntimeType Type, s32 VptrOffset = ActorView::kVtableOffset>
T* dynamicCast(void* object) {
    if (detail::readGlobal<u32>(Type.guard) == 0u) {
        detail::writeGlobal<u32>(Type.guard, 1u);
        detail::writeGlobal<u32>(Type.info, Type.vtable);
    }
    if (object == nullptr ||
        detail::vcallAt<u32>(object, VptrOffset, 0x0c, detail::globalPtr(Type.info)) == 0u) {
        return nullptr;
    }
    return static_cast<T*>(object);
}

using Mtx34 = std::array<std::array<be<f32>, 4>, 3>;

/// Matrix that moves by a vector. The rotation is the identity matrix of the game.
inline Mtx34 makeTranslation(const sead::Vector3f& translation) {
    const auto& identity =
        *detail::globalPtr<const std::array<std::array<be<f32>, 3>, 3>>(0x10549810u);
    Mtx34 mtx;
    for (u32 row = 0; row < identity.size(); ++row) {
        for (u32 column = 0; column < identity[row].size(); ++column)
            mtx[row][column] = identity[row][column];
    }
    mtx[0][3] = translation.x;
    mtx[1][3] = translation.y;
    mtx[2][3] = translation.z;
    return mtx;
}

inline sead::Vector3f getTranslation(const Mtx34& mtx) {
    return {static_cast<f32>(mtx[0][3]), static_cast<f32>(mtx[1][3]), static_cast<f32>(mtx[2][3])};
}

/// World matrix of a bone. The key must be valid.
inline Mtx34 getBoneWorldMtx(const ModelView* model, const BoneKey& key) {
    static constexpr s32 kGetBoneWorldMtx = 0x74;
    const s32 bone_index = key.mBoneIndex;
    botw::GuestLocal<Mtx34> mtx;
    detail::vcallAt<void>(detail::ptrOf(*model->getUnitEntry(key.mModelUnitIndex)),
                          ModelUnitView::kVtableOffset, kGetBoneWorldMtx, mtx.ptr(), bone_index);
    return *mtx;
}

/// Pointer to a non-virtual member function, laid out as the game passes it.
struct MemberFunction {
    explicit MemberFunction(u32 function) : mThisOffset(0), mVtableIndex(-1), mFunction(function) {}

    be<s16> mThisOffset;
    be<s16> mVtableIndex;
    be<u32> mFunction;
};
BOTW_CHECK_SIZE(MemberFunction, 0x08);

/// ksys::act::BaseProcLink
struct ProcLink {
    gptr<void> mHandle;
    be<u32> mId;
    u8 mFlag;
};
BOTW_CHECK_SIZE(ProcLink, 0x0c);

/// ksys::act::ActorConstDataAccess: keeps an actor acquired while the access is in scope.
class ActorAccess {
  public:
    struct Data {
        be<bool> mAcquired{false};
        BOTW_PAD(0x01, 3);
        gptr<void> mProc{};
        be<bool> mAccessed{false};
        BOTW_PAD(0x09, 3);
    };
    BOTW_CHECK_SIZE(Data, 0x0c);

    ActorAccess() = default;
    ActorAccess(const ActorAccess&) = delete;
    ActorAccess& operator=(const ActorAccess&) = delete;
    ~ActorAccess() { botw::abi::call<void>(0x031f9d70u, mData.ptr(), 2u); }

    /// Acquires the actor of a link, if it still exists.
    template <RuntimeType ActorType> void acquire(const ProcLink& link) {
        if (link.mId == kInvalidId) {
            setActor(nullptr);
            return;
        }
        auto* lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link.mHandle));
        auto* proc =
            botw::abi::call<void*>(0x0378d8dcu, detail::ptrOf(link.mHandle),
                                   static_cast<u32>(link.mId), static_cast<u32>(link.mFlag));
        if (proc != nullptr)
            setActor(dynamicCast<ActorView, ActorType>(proc));
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    Data* ptr() { return mData.ptr(); }
    bool hasProc() { return detail::ptrOf(mData->mProc) != nullptr; }

  private:
    static constexpr u32 kInvalidId = 0xffffffffu;

    void setActor(ActorView* actor) { botw::abi::call<void>(0x031f9dc0u, mData.ptr(), actor); }

    botw::GuestLocal<Data> mData{};
};

/// Float to integer conversion that saturates, like the console does.
inline s32 toInt(f32 value) {
    static constexpr f32 kLimit = 2147483648.0f;
    if (value >= kLimit)
        return std::numeric_limits<s32>::max();
    if (!(value > -kLimit))
        return std::numeric_limits<s32>::min();
    return static_cast<s32>(value);
}

/// Integer division that gives 0 for a zero divisor, like the console does.
inline s32 divide(s32 dividend, s32 divisor) { return divisor != 0 ? dividend / divisor : 0; }

inline sead::Random* globalRandom() { return detail::readGlobalPtr<sead::Random>(0x1046c948u); }

/// Duration of the current frame, as measured for a core.
inline f32 getDeltaTime(u32 core) {
    auto* vfr = detail::readGlobalPtr<u8>(0x1047c258u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core * 4u);
    const auto* time = detail::readPtr<const be<f32>>(vfr, 0xc0 + (slot < 3u ? slot * 4 : 0));
    return detail::readField<f32>(time, 0);
}

/// Duration of the current frame, as measured for the running core.
inline f32 getDeltaTime() { return getDeltaTime(botw::abi::call<u32>(0x04005070u)); }

inline void acquireGuestSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = 0u;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, kBeOne, false, __ATOMIC_ACQUIRE,
                                        __ATOMIC_RELAXED)) {
        expected = 0u;
    }
#else
    (void)lock_addr;
#endif
}

inline void releaseGuestSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = kBeOne;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, 0u, false, __ATOMIC_RELEASE,
                                        __ATOMIC_RELAXED)) {
        expected = kBeOne;
    }
#else
    (void)lock_addr;
#endif
}

} // namespace uking::actor

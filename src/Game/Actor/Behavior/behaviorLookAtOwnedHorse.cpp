// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorLookAtOwnedHorse.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct Vec3fView {
    be<f32> x;
    be<f32> y;
    be<f32> z;
};
BOTW_CHECK_SIZE(Vec3fView, 0x0c);

struct Mtx34PosView {
    BOTW_PAD(0x00, 0x0c);
    be<f32> m03;
    BOTW_PAD(0x10, 0x0c);
    be<f32> m13;
    BOTW_PAD(0x20, 0x0c);
    be<f32> m23;
};
BOTW_CHECK_OFFSET(Mtx34PosView, m03, 0x0c);
BOTW_CHECK_OFFSET(Mtx34PosView, m13, 0x1c);
BOTW_CHECK_OFFSET(Mtx34PosView, m23, 0x2c);

struct ActorMtxView {
    BOTW_PAD(0x000, 0x204);
    be<f32> mPosX;
    BOTW_PAD(0x208, 0x00c);
    be<f32> mPosY;
    BOTW_PAD(0x218, 0x00c);
    be<f32> mPosZ;
};
BOTW_CHECK_OFFSET(ActorMtxView, mPosX, 0x204);
BOTW_CHECK_OFFSET(ActorMtxView, mPosY, 0x214);
BOTW_CHECK_OFFSET(ActorMtxView, mPosZ, 0x224);

struct NeckControlView {
    BOTW_PAD(0x00, 0x04);
    Vec3fView mTargetPos;
    BOTW_PAD(0x10, 0x98);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(NeckControlView, mTargetPos, 0x04);
BOTW_CHECK_OFFSET(NeckControlView, mFlags, 0xa8);

struct BaseProcLinkView {
    gptr<void> mMgr;
    be<s32> mId;
    u8 mFlag;
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(BaseProcLinkView, 0x0c);

struct HorseOwnerView {
    BOTW_PAD(0x000, 0xaec);
    BaseProcLinkView mHorseLink;
};
BOTW_CHECK_OFFSET(HorseOwnerView, mHorseLink, 0xaec);

struct ActorProcView {
    BOTW_PAD(0x00, 0xe8);
    gptr<be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ActorProcView, mVtable, 0xe8);

struct ActorLinkConstDataAccessView {
    u8 mAcquired;
    BOTW_PAD(0x01, 0x03);
    gptr<void> mProc;
    u8 mFlag;
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(ActorLinkConstDataAccessView, 0x0c);

constexpr u32 kActorTypeInfoFlagAddr = 0x10485cd8u;
constexpr u32 kActorTypeInfoAddr = 0x10485cdcu;
constexpr u32 kActorTypeInfoInitVal = 0x1017d5c4u;
constexpr u32 kHorseOwnerTypeInfoFlagAddr = 0x104868f4u;
constexpr u32 kHorseOwnerTypeInfoAddr = 0x104868f8u;
constexpr u32 kHorseOwnerTypeInfoInitVal = 0x1017d5e4u;
#endif
} // namespace

bool LookAtOwnedHorse::init_(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    if (!botw::abi::call<bool>(0x029c2fd8u, this, heap))
        return false;
    auto* init_flag = botw::guest_to_host<be<u32>>(kHorseOwnerTypeInfoFlagAddr);
    auto* type_info = botw::guest_to_host<be<u32>>(kHorseOwnerTypeInfoAddr);
    if (static_cast<u32>(*init_flag) == 0u) {
        *init_flag = 1u;
        *type_info = kHorseOwnerTypeInfoInitVal;
    }
    auto* actor = reinterpret_cast<ActorProcView*>(mActor.get());
    if (actor != nullptr) {
        auto* vtable = actor->mVtable.get();
        const u32 fn = static_cast<u32>(vtable[3]);
        if (botw::abi::call<u32>(fn, actor, type_info) == 0u)
            actor = nullptr;
    }
    mHorseOwner = actor;
    return true;
#else
    (void)heap;
    return true;
#endif
}

void LookAtOwnedHorse::destroy(LookAtOwnedHorse* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029c2fc4u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void LookAtOwnedHorse::calc() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c3128u, this);
    auto* neck = botw::abi::call<NeckControlView*>(0x037a4ed8u, mActor.get());
    if (!neck)
        return;
    if (botw::abi::call<u32>(0x0318afb4u, neck) != 0u)
        return;
    auto* owner = static_cast<HorseOwnerView*>(mHorseOwner.get());
    if (!owner)
        return;

    botw::GuestLocal<ActorLinkConstDataAccessView> access;
    access->mFlag = 0u;
    access->mAcquired = 0u;
    access->mProc = nullptr;

    auto& link = owner->mHorseLink;
    if (static_cast<s32>(link.mId) == -1) {
        botw::abi::call<u32>(0x031f9dc0u, access.ptr(), nullptr);
        botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
        return;
    }

    auto* guard = botw::abi::call<void*>(0x0378d87cu, link.mMgr.get());
    auto* proc = botw::abi::call<ActorProcView*>(0x0378d8dcu, link.mMgr.get(),
                                                 static_cast<u32>(static_cast<s32>(link.mId)),
                                                 static_cast<u32>(link.mFlag));

    u32 ok = 0u;
    if (proc) {
        auto* init_flag = botw::guest_to_host<be<u32>>(kActorTypeInfoFlagAddr);
        auto* type_info = botw::guest_to_host<be<u32>>(kActorTypeInfoAddr);
        if (static_cast<u32>(*init_flag) == 0u) {
            *init_flag = 1u;
            *type_info = kActorTypeInfoInitVal;
        }
        auto* vtable = proc->mVtable.get();
        const u32 fn = static_cast<u32>(vtable[3]);
        void* actor = (botw::abi::call<u32>(fn, proc, type_info) != 0u) ? proc : nullptr;
        ok = botw::abi::call<u32>(0x031f9dc0u, access.ptr(), actor);
    }

    if (guard)
        botw::abi::call<void>(0x030bb69cu, guard);

    if (ok != 0u) {
        auto* horse_mtx = botw::abi::call<const Mtx34PosView*>(0x030e3a9cu, access.ptr());
        botw::GuestLocal<Vec3fView> horse_pos;
        horse_pos->x = static_cast<f32>(horse_mtx->m03);
        horse_pos->y = static_cast<f32>(horse_mtx->m13);
        horse_pos->z = static_cast<f32>(horse_mtx->m23);

        auto* self_actor = reinterpret_cast<const ActorMtxView*>(mActor.get());
        botw::GuestLocal<Vec3fView> self_pos;
        self_pos->x = static_cast<f32>(self_actor->mPosX);
        self_pos->y = static_cast<f32>(self_actor->mPosY);
        self_pos->z = static_cast<f32>(self_actor->mPosZ);

        const f32 dist = botw::abi::call<f32>(0x03c6fd44u, self_pos.ptr(), horse_pos.ptr());
        if (dist < static_cast<f32>(*mDistance.get())) {
            auto* target_pos = botw::abi::call<const Vec3fView*>(0x030e3c50u, access.ptr());
            neck->mTargetPos.x = static_cast<f32>(target_pos->x);
            neck->mTargetPos.y = static_cast<f32>(target_pos->y);
            neck->mTargetPos.z = static_cast<f32>(target_pos->z);
            neck->mFlags = static_cast<u32>(neck->mFlags) | 2u;
        }
    }

    botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
#endif
}

void LookAtOwnedHorse::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c36d8u, this);
    getStaticParam(&mDistance, "Distance");
#endif
}

BOTW_EXPORT(0x029c4624, &LookAtOwnedHorse::destroy);
BOTW_EXPORT(0x029c4678, &LookAtOwnedHorse::init_);
BOTW_EXPORT(0x029c4734, &LookAtOwnedHorse::calc);
BOTW_EXPORT(0x029c491c, &LookAtOwnedHorse::loadParams);

} // namespace uking::behavior

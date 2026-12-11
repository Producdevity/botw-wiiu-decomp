// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorNeckRotateToPlayerAndNPC.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorVtblView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ActorVtblView, mVtable, 0xe8);

struct ActorLinkView {
    gptr<void> mHolder;
    be<s32> mActorId;
    u8 mFlag;
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(ActorLinkView, 0x0c);

struct ActorAccessLocal {
    u8 mLocked;
    BOTW_PAD(0x01, 3);
    gptr<void> mProc;
    u8 mFlag;
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(ActorAccessLocal, 0x0c);
#endif
} // namespace

void NeckRotateToPlayerAndNPC::calc() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x037924b4u, &mTimerA);
    constexpr f32 kEps = 1.1920928955078125e-07f;
    if (!(static_cast<f32>(mTimerA) > kEps)) {
        botw::abi::call<void>(0x029c7bc0u, this);
        const f32 interval = static_cast<f32>(static_cast<s32>(*mIntervalParam));
        mTimerA = interval;
        mTimerB = interval;
        mTimerC = -1.0f;
    }

    auto* link = reinterpret_cast<ActorLinkView*>(&mTargetHandle);
    if (botw::abi::call<s32>(0x0378da88u, link) == 0) {
        botw::abi::call<void>(0x02950880u, static_cast<void*>(mActor));
        return;
    }

    botw::GuestLocal<ActorAccessLocal> acc;
    acc->mLocked = 0;
    acc->mProc = gptr<void>::from_raw(0u);
    acc->mFlag = 0;

    if (static_cast<s32>(link->mActorId) == -1) {
        botw::abi::call<void>(0x031f9dc0u, acc.ptr(), static_cast<void*>(nullptr));
    } else {
        auto* lock = botw::abi::call<void*>(0x0378d87cu, static_cast<void*>(link->mHolder));
        auto* target = botw::abi::call<ActorVtblView*>(
            0x0378d8dcu, static_cast<void*>(link->mHolder), static_cast<s32>(link->mActorId),
            static_cast<u32>(link->mFlag));
        if (target) {
            auto* guard = botw::guest_to_host<be<u32>>(0x10485cd8u);
            auto* rtti = botw::guest_to_host<be<u32>>(0x10485cdcu);
            if (static_cast<u32>(*guard) == 0u) {
                *guard = 1u;
                *rtti = 0x1017df10u;
            }
            const u32 check_fn = static_cast<u32>(target->mVtable[3]);
            if (botw::abi::call<s32>(check_fn, target, rtti) == 0)
                target = nullptr;
            botw::abi::call<void>(0x031f9dc0u, acc.ptr(), target);
        }
        if (lock)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    auto* pos = botw::abi::call<void*>(0x030e3c50u, acc.ptr());
    botw::abi::call<void>(0x029505e4u, static_cast<void*>(mActor), pos);
    botw::abi::call<void>(0x031f9d70u, acc.ptr(), 2u);
#endif
}

void NeckRotateToPlayerAndNPC::destroy(NeckRotateToPlayerAndNPC* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, &self->mTargetHandle);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void NeckRotateToPlayerAndNPC::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x02950880u, static_cast<void*>(mActor));
#endif
}

BOTW_EXPORT(0x029c7b68, &NeckRotateToPlayerAndNPC::destroy);
BOTW_EXPORT(0x029c8184, &NeckRotateToPlayerAndNPC::calc);
BOTW_EXPORT(0x029c8364, &NeckRotateToPlayerAndNPC::leave);

void NeckRotateToPlayerAndNPC::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c7bc0u, this);
    const f32 interval = static_cast<f32>(static_cast<s32>(*mIntervalParam));
    mTimerA = interval;
    mTimerB = interval;
    mTimerC = -1.0f;
#endif
}

BOTW_EXPORT(0x029c8118, &NeckRotateToPlayerAndNPC::enter);

NeckRotateToPlayerAndNPC* NeckRotateToPlayerAndNPC::construct(NeckRotateToPlayerAndNPC* self,
                                                              const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<NeckRotateToPlayerAndNPC*>(
            kOperatorNew, static_cast<u32>(sizeof(NeckRotateToPlayerAndNPC)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017df84u);
        self->mIntervalParam = gptr<const be<s32>>::from_raw(0u);
        self->mParam18 = gptr<void>::from_raw(0u);
        self->mParam1c = gptr<void>::from_raw(0u);
        self->mParam20 = gptr<void>::from_raw(0u);
        botw::abi::call<void>(0x0378dca0u, &self->mTargetHandle);
        self->mTimerA = 0.0f;
        self->mTimerB = 0.0f;
        self->mTimerC = 0.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029c7a90, &NeckRotateToPlayerAndNPC::construct);

} // namespace uking::behavior

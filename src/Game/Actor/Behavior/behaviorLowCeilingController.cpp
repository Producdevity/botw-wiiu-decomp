// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorLowCeilingController.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct TickMgrView {
    BOTW_PAD(0x00, 0xc0);
    gptr<const be<f32>> mDeltaTimes[3];
};
BOTW_CHECK_OFFSET(TickMgrView, mDeltaTimes, 0xc0);
#endif
} // namespace

bool LowCeilingController::init_(sead::Heap*) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c4b4cu, this);
#endif
    return true;
}

void LowCeilingController::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x029c4bc8u, this, 0);
#endif
}

void LowCeilingController::calc() {
#if BOTW_GUEST_LAYOUT
    if (static_cast<s32>(mShapeIdx) < 0)
        return;
    auto mgr = *botw::guest_to_host<const gptr<TickMgrView>>(0x1047c258u);
    const u32 core = botw::abi::call<u32>(0x04005070u);
    const u32 idx =
        static_cast<u32>(*botw::guest_to_host<const be<u32>>(0x1054aba0u + (core << 2)));
    const f32 dt = static_cast<f32>(*mgr->mDeltaTimes[idx < 3u ? idx : 0u]);
    const f32 zero = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1017d69cu));
    if (static_cast<u32>(mState24) == 0u) {
        if (botw::abi::call<s32>(0x029c4c64u, this) != 0) {
            const f32 next = static_cast<f32>(mTimer) + dt;
            mTimer = next;
            if (!(next < static_cast<f32>(*mChangeFrame))) {
                mTimer = zero;
                botw::abi::call<void>(0x029c4bc8u, this, 1u);
            }
        } else {
            const f32 sub = static_cast<f32>(mTimer) - dt;
            mTimer = sub >= 0.0f ? sub : zero;
        }
    } else {
        if (botw::abi::call<s32>(0x029c4c64u, this) != 0) {
            const f32 sub = static_cast<f32>(mTimer) - dt;
            mTimer = sub >= 0.0f ? sub : zero;
        } else {
            const f32 next = static_cast<f32>(mTimer) + dt;
            mTimer = next;
            if (!(next < static_cast<f32>(*mReverseFrame)))
                botw::abi::call<void>(0x029c4bc8u, this, 0u);
        }
    }
#endif
}

void LowCeilingController::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x029c4bc8u, this, 0);
#endif
}

BOTW_EXPORT(0x029c4ba4, &LowCeilingController::init_);
BOTW_EXPORT(0x029c4c5c, &LowCeilingController::enter);
BOTW_EXPORT(0x029c4ce4, &LowCeilingController::calc);
BOTW_EXPORT(0x029c4e74, &LowCeilingController::leave);

LowCeilingController* LowCeilingController::construct(LowCeilingController* self,
                                                      const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<LowCeilingController*>(
            kOperatorNew, static_cast<u32>(sizeof(LowCeilingController)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017d6d0u);
        self->mChangeFrame = gptr<const be<f32>>::from_raw(0u);
        self->mReverseFrame = gptr<const be<f32>>::from_raw(0u);
        self->mShapeName.mStringTop = gptr<const char>::from_raw(0x10263a00u);
        self->mShapeName.mVtable = gptr<const void>::from_raw(0x10263910u);
        self->mState24 = 0u;
        self->mShapeIdx = -1;
        self->mTimer = 0.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029c4a68, &LowCeilingController::construct);

} // namespace uking::behavior

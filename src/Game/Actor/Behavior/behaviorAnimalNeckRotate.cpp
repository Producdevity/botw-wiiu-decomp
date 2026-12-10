// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAnimalNeckRotate.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct AnimalNeckCtrlView {
    BOTW_PAD(0x00, 0x6c);
    be<f32> mYawMin;
    be<f32> mYawTarget;
    be<f32> mPitchMin;
    be<f32> mPitchTarget;
};
BOTW_CHECK_OFFSET(AnimalNeckCtrlView, mYawMin, 0x6c);
BOTW_CHECK_OFFSET(AnimalNeckCtrlView, mYawTarget, 0x70);
BOTW_CHECK_OFFSET(AnimalNeckCtrlView, mPitchMin, 0x74);
BOTW_CHECK_OFFSET(AnimalNeckCtrlView, mPitchTarget, 0x78);
#endif
} // namespace

void AnimalNeckRotate::destroy(AnimalNeckRotate* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, &self->mTimer, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void AnimalNeckRotate::leave() {
#if BOTW_GUEST_LAYOUT
    auto* ctrl = botw::abi::call<AnimalNeckCtrlView*>(0x02b757a8u, mActor.raw());
    if (!ctrl)
        return;
    botw::abi::call<void>(0x02950880u, mActor.raw());
    botw::GuestLocal<be<f32>> zero(0.0f);
    botw::abi::call<void>(0x0318f2f4u, ctrl, zero.ptr(), 0u);
    ctrl->mYawTarget = static_cast<f32>(ctrl->mYawMin);
    ctrl->mPitchTarget = static_cast<f32>(ctrl->mPitchMin);
#endif
}

BOTW_EXPORT(0x029ae7b4, &AnimalNeckRotate::destroy);
BOTW_EXPORT(0x029af048, &AnimalNeckRotate::leave);

} // namespace uking::behavior

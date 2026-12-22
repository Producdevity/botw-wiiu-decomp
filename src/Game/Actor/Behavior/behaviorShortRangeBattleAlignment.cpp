// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorShortRangeBattleAlignment.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct NeckCtrlAlignmentView {
    BOTW_PAD(0x00, 0x04);
    be<f32> mTargetX;
    be<f32> mTargetY;
    be<f32> mTargetZ;
    BOTW_PAD(0x10, 0x50);
    be<u16> mFlags;
    BOTW_PAD(0x62, 0x46);
    be<u32> mAlignFlags;
};
BOTW_CHECK_OFFSET(NeckCtrlAlignmentView, mTargetX, 0x04);
BOTW_CHECK_OFFSET(NeckCtrlAlignmentView, mFlags, 0x60);
BOTW_CHECK_OFFSET(NeckCtrlAlignmentView, mAlignFlags, 0xa8);

struct Vec3fGuest {
    be<f32> x;
    be<f32> y;
    be<f32> z;
};
BOTW_CHECK_SIZE(Vec3fGuest, 0x0c);
#endif
} // namespace

void ShortRangeBattleAlignment::enter() {
#if BOTW_GUEST_LAYOUT
    auto* ctrl = botw::abi::call<NeckCtrlAlignmentView*>(0x037a4ed8u, static_cast<void*>(mActor));
    if (ctrl == nullptr)
        return;
    ctrl->mAlignFlags = static_cast<u32>(ctrl->mAlignFlags) | 2u;
    ctrl->mFlags = static_cast<u16>(static_cast<u16>(ctrl->mFlags) | 0x10u);
    const u32 mode = static_cast<u32>(*mMode_s);
    if (mode == 1u) {
        ctrl->mAlignFlags = static_cast<u32>(ctrl->mAlignFlags) | 0x80u;
    } else if (mode == 2u) {
        ctrl->mAlignFlags = (static_cast<u32>(ctrl->mAlignFlags) | 0x40u) & 0xfffff3ffu;
    }
#endif
}

void ShortRangeBattleAlignment::calc() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<Vec3fGuest> target_pos;
    if (botw::abi::call<s32>(0x029da7e4u, this, target_pos.ptr()) == 0)
        return;
    if (auto* ctrl =
            botw::abi::call<NeckCtrlAlignmentView*>(0x037a4ed8u, static_cast<void*>(mActor))) {
        ctrl->mTargetX = target_pos->x;
        ctrl->mTargetY = target_pos->y;
        ctrl->mTargetZ = target_pos->z;
    }
#endif
}

void ShortRangeBattleAlignment::leave() {
#if BOTW_GUEST_LAYOUT
    if (auto* ctrl =
            botw::abi::call<NeckCtrlAlignmentView*>(0x037a4ed8u, static_cast<void*>(mActor))) {
        ctrl->mFlags = static_cast<u16>(static_cast<u16>(ctrl->mFlags) & ~0x10u);
        ctrl->mAlignFlags = static_cast<u32>(ctrl->mAlignFlags) & ~0xc0u;
    }
#endif
}

BOTW_EXPORT(0x029da6f4, &ShortRangeBattleAlignment::enter);
BOTW_EXPORT(0x029da898, &ShortRangeBattleAlignment::calc);
BOTW_EXPORT(0x029da7a0, &ShortRangeBattleAlignment::leave);

} // namespace uking::behavior

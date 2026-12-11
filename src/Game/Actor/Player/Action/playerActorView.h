// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

// Typed view of the player actor fields touched by Player action enter_ hooks.
struct PlayerActorView {
    BOTW_PAD(0x00, 0x8dc);
    be<u32> mFlagsA{};
    be<u32> mFlagsB{};
    be<u32> mFlagsC{};
    BOTW_PAD(0x8e8, 0x12a8 - 0x8e8);
    be<u8> mStateFlagA{};
    be<u8> mStateFlagB{};
    BOTW_PAD(0x12aa, 0x12d8 - 0x12aa);
    be<f32> mLadderOffset{};
    BOTW_PAD(0x12dc, 0x12ec - 0x12dc);
    be<u32> mMaskedFlags{};
    BOTW_PAD(0x12f0, 0x12fc - 0x12f0);
    be<f32> mSwimParamA{};
    be<f32> mSwimParamB{};
    be<f32> mSwimParamC{};
    BOTW_PAD(0x1308, 0x1694 - 0x1308);
    be<u32> mJumpFlags{};
    BOTW_PAD(0x1698, 0x1ac4 - 0x1698);
    be<f32> mSwimDepth{};
    BOTW_PAD(0x1ac8, 0x1ae4 - 0x1ac8);
    be<f32> mSpeedA{};
    be<f32> mSpeedB{};
    BOTW_PAD(0x1aec, 0x1b28 - 0x1aec);
    be<f32> mBaseHeight{};
};
BOTW_CHECK_OFFSET(PlayerActorView, mFlagsA, 0x8dc);
BOTW_CHECK_OFFSET(PlayerActorView, mFlagsC, 0x8e4);
BOTW_CHECK_OFFSET(PlayerActorView, mStateFlagA, 0x12a8);
BOTW_CHECK_OFFSET(PlayerActorView, mStateFlagB, 0x12a9);
BOTW_CHECK_OFFSET(PlayerActorView, mLadderOffset, 0x12d8);
BOTW_CHECK_OFFSET(PlayerActorView, mSwimParamA, 0x12fc);
BOTW_CHECK_OFFSET(PlayerActorView, mSwimParamC, 0x1304);
BOTW_CHECK_OFFSET(PlayerActorView, mMaskedFlags, 0x12ec);
BOTW_CHECK_OFFSET(PlayerActorView, mJumpFlags, 0x1694);
BOTW_CHECK_OFFSET(PlayerActorView, mSwimDepth, 0x1ac4);
BOTW_CHECK_OFFSET(PlayerActorView, mSpeedA, 0x1ae4);
BOTW_CHECK_OFFSET(PlayerActorView, mSpeedB, 0x1ae8);
BOTW_CHECK_OFFSET(PlayerActorView, mBaseHeight, 0x1b28);

inline PlayerActorView* playerView(ksys::act::ai::ActionBase* action) {
    return reinterpret_cast<PlayerActorView*>(detail::ptrOf(action->mActor));
}

} // namespace uking::action

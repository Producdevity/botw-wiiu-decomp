// Verified against Wii U v208.
#pragma once

#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

/// Riding state that the horse behaviors read.
struct HorseInfo {
    BOTW_PAD(0x00, 0x0d);
    u8 mGear;
    BOTW_PAD(0x0e, 0x01);
    u8 mForcedGear;
    BOTW_PAD(0x10, 0xf0);
    be<u32> mAttackType;

    u32 getGear() const { return mForcedGear != 0 ? mForcedGear : mGear; }
};
BOTW_CHECK_OFFSET(HorseInfo, mGear, 0x0d);
BOTW_CHECK_OFFSET(HorseInfo, mForcedGear, 0x0f);
BOTW_CHECK_OFFSET(HorseInfo, mAttackType, 0x100);

/// Names of horse animations, which are global strings of the game.
struct HorseAnimation {
    static constexpr u32 kMoveBack = 0x1054d608u;
    static constexpr u32 kMoveShift = 0x1054d610u;
    static constexpr u32 kCourbette = 0x1054d620u;
    static constexpr u32 kCourbetteForRodeo = 0x1054d628u;
    static constexpr u32 kDamage = 0x1054d670u;
    static constexpr u32 kAttackFront = 0x1054d680u;
    static constexpr u32 kKickBack = 0x1054d688u;
};

} // namespace uking::behavior

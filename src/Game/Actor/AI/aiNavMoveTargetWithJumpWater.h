// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NavMoveTargetWithJumpWater : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x24c]{};
    gptr<const be<f32>> mJumpDist_s{};
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mWaterCheckDist_s{};
    gptr<const be<bool>> mIsCheckDamage_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NavMoveTargetWithJumpWater, mJumpDist_s, 0x26c);
        BOTW_CHECK_OFFSET(NavMoveTargetWithJumpWater, mInWaterDepth_s, 0x270);
        BOTW_CHECK_OFFSET(NavMoveTargetWithJumpWater, mWaterCheckDist_s, 0x274);
        BOTW_CHECK_OFFSET(NavMoveTargetWithJumpWater, mIsCheckDamage_s, 0x278);
    }
};
BOTW_CHECK_SIZE(NavMoveTargetWithJumpWater, 0x27c);

} // namespace uking::ai

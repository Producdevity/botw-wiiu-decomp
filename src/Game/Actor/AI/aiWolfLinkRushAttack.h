// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WolfLinkRushAttack : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mAttackPosOffsetLength_s{};
    gptr<const be<f32>> mAllowUpdateTimerLength_s{};
    gptr<const be<bool>> mCheckSafeGround_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WolfLinkRushAttack, mAttackPosOffsetLength_s, 0x20);
        BOTW_CHECK_OFFSET(WolfLinkRushAttack, mAllowUpdateTimerLength_s, 0x24);
        BOTW_CHECK_OFFSET(WolfLinkRushAttack, mCheckSafeGround_s, 0x28);
        BOTW_CHECK_OFFSET(WolfLinkRushAttack, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(WolfLinkRushAttack, 0x30);

} // namespace uking::ai

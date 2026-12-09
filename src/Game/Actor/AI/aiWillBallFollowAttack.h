// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WillBallFollowAttack : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mImmidiateLightningTime_s{};
    gptr<const be<s32>> mCycleY_s{};
    gptr<const be<s32>> mDelayTimer_s{};
    gptr<const be<f32>> mImmidiateLightningXZ_s{};
    gptr<const be<f32>> mImmidiateLightningY_s{};
    gptr<const be<f32>> mAmplitudeY_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mCenterPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mImmidiateLightningTime_s, 0x20);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mCycleY_s, 0x24);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mDelayTimer_s, 0x28);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mImmidiateLightningXZ_s, 0x2c);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mImmidiateLightningY_s, 0x30);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mAmplitudeY_s, 0x34);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mTargetPos_d, 0x38);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mCenterPos_d, 0x3c);
    }
};
BOTW_CHECK_SIZE(WillBallFollowAttack, 0x40);

} // namespace uking::ai

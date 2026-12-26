// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WillBallFollowAttack : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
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
    be<f32> mElapsedTime{};
    be<f32> mDelayRemaining{};
    be<s32> mDelayMin{};
    be<s32> mDelayMax{};
    u8 mIsLightningStarted{};
    u8 mPad51[0x3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mImmidiateLightningTime_s, 0x20);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mCycleY_s, 0x24);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mDelayTimer_s, 0x28);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mImmidiateLightningXZ_s, 0x2c);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mImmidiateLightningY_s, 0x30);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mAmplitudeY_s, 0x34);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mTargetPos_d, 0x38);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mCenterPos_d, 0x3c);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mElapsedTime, 0x40);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mDelayRemaining, 0x44);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mDelayMin, 0x48);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mDelayMax, 0x4c);
        BOTW_CHECK_OFFSET(WillBallFollowAttack, mIsLightningStarted, 0x50);
    }
};
BOTW_CHECK_SIZE(WillBallFollowAttack, 0x54);

} // namespace uking::ai

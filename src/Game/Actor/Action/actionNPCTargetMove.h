// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCTargetMove : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<s32>> mUpdateTargetPosInterval_s{};
    gptr<const be<s32>> mWallHitTime_s{};
    gptr<const be<s32>> mStopTime_s{};
    gptr<const be<f32>> mGoalDistance_s{};
    gptr<const be<f32>> mRunGoalDistance_s{};
    gptr<const be<f32>> mDistOnFailure_s{};
    gptr<const be<bool>> mIsPathOptimization_s{};
    gptr<const be<bool>> mIsShelterFromRain_s{};
    sead::SafeString mASKeyName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTargetMove, mUpdateTargetPosInterval_s, 0x24);
        BOTW_CHECK_OFFSET(NPCTargetMove, mWallHitTime_s, 0x28);
        BOTW_CHECK_OFFSET(NPCTargetMove, mStopTime_s, 0x2c);
        BOTW_CHECK_OFFSET(NPCTargetMove, mGoalDistance_s, 0x30);
        BOTW_CHECK_OFFSET(NPCTargetMove, mRunGoalDistance_s, 0x34);
        BOTW_CHECK_OFFSET(NPCTargetMove, mDistOnFailure_s, 0x38);
        BOTW_CHECK_OFFSET(NPCTargetMove, mIsPathOptimization_s, 0x3c);
        BOTW_CHECK_OFFSET(NPCTargetMove, mIsShelterFromRain_s, 0x40);
        BOTW_CHECK_OFFSET(NPCTargetMove, mASKeyName_s, 0x44);
        BOTW_CHECK_OFFSET(NPCTargetMove, mTargetPos_d, 0x4c);
    }
};
BOTW_CHECK_SIZE(NPCTargetMove, 0x50);

} // namespace uking::action

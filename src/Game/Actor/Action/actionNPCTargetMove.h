// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCTargetMove : public ksys::act::ai::Action {
  public:
    static NPCTargetMove* construct(NPCTargetMove* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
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
    gptr<void> mNpcActor{};
    be<u8> mMoveFlags{};
    BOTW_PAD(0x55, 0x03);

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
        BOTW_CHECK_OFFSET(NPCTargetMove, mNpcActor, 0x50);
        BOTW_CHECK_OFFSET(NPCTargetMove, mMoveFlags, 0x54);
    }
};
BOTW_CHECK_SIZE(NPCTargetMove, 0x58);

} // namespace uking::action

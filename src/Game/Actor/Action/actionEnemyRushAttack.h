// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EnemyRushAttack : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<s32>> mUpdateTargetPosInterval_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mDisableUpdateTargetRadius_s{};
    gptr<const be<f32>> mGoalDistanceTolerance_s{};
    gptr<const be<f32>> mMovePredictionRate_s{};
    sead::SafeString mASKeyName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    u8 mSubState44[0x40]{};
    be<f32> mSavedNavParam{};
    be<f32> mStuckTimerCurrent{};
    be<f32> mStuckTimerDuration{};
    be<f32> mStuckTimerRate{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyRushAttack, mUpdateTargetPosInterval_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyRushAttack, mSpeed_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyRushAttack, mDisableUpdateTargetRadius_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyRushAttack, mGoalDistanceTolerance_s, 0x30);
        BOTW_CHECK_OFFSET(EnemyRushAttack, mMovePredictionRate_s, 0x34);
        BOTW_CHECK_OFFSET(EnemyRushAttack, mASKeyName_s, 0x38);
        BOTW_CHECK_OFFSET(EnemyRushAttack, mTargetPos_d, 0x40);
        BOTW_CHECK_OFFSET(EnemyRushAttack, mSubState44, 0x44);
        BOTW_CHECK_OFFSET(EnemyRushAttack, mSavedNavParam, 0x84);
        BOTW_CHECK_OFFSET(EnemyRushAttack, mStuckTimerCurrent, 0x88);
        BOTW_CHECK_OFFSET(EnemyRushAttack, mStuckTimerDuration, 0x8c);
        BOTW_CHECK_OFFSET(EnemyRushAttack, mStuckTimerRate, 0x90);
    }
};
BOTW_CHECK_SIZE(EnemyRushAttack, 0x94);

} // namespace uking::action

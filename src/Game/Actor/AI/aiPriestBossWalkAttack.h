// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossWalkAttack : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mAtDirType_s{};
    gptr<const be<s32>> mAtAttr_s{};
    gptr<const be<s32>> mAtType_s{};
    gptr<const be<s32>> mAtShieldBreakPower_s{};
    gptr<const be<s32>> mAtImpact_s{};
    gptr<const be<s32>> mAtPowerReduce_s{};
    gptr<const be<s32>> mAtPower_s{};
    gptr<const be<s32>> mAtDamage_s{};
    gptr<const be<f32>> mGoalDistanceTolerance_s{};
    gptr<const be<f32>> mAngleNeedTurn_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<void> mPriestBossMetaAIUnit_a{};
    be<bool> mFlag50{};
    BOTW_PAD(0x51, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossWalkAttack, mAtDirType_s, 0x20);
        BOTW_CHECK_OFFSET(PriestBossWalkAttack, mAtAttr_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossWalkAttack, mAtType_s, 0x28);
        BOTW_CHECK_OFFSET(PriestBossWalkAttack, mAtShieldBreakPower_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossWalkAttack, mAtImpact_s, 0x30);
        BOTW_CHECK_OFFSET(PriestBossWalkAttack, mAtPowerReduce_s, 0x34);
        BOTW_CHECK_OFFSET(PriestBossWalkAttack, mAtPower_s, 0x38);
        BOTW_CHECK_OFFSET(PriestBossWalkAttack, mAtDamage_s, 0x3c);
        BOTW_CHECK_OFFSET(PriestBossWalkAttack, mGoalDistanceTolerance_s, 0x40);
        BOTW_CHECK_OFFSET(PriestBossWalkAttack, mAngleNeedTurn_s, 0x44);
        BOTW_CHECK_OFFSET(PriestBossWalkAttack, mTargetPos_d, 0x48);
        BOTW_CHECK_OFFSET(PriestBossWalkAttack, mPriestBossMetaAIUnit_a, 0x4c);
        BOTW_CHECK_OFFSET(PriestBossWalkAttack, mFlag50, 0x50);
    }
};
BOTW_CHECK_SIZE(PriestBossWalkAttack, 0x54);

} // namespace uking::ai

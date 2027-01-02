// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossEyeBeamFourth : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4c]{};
    gptr<const be<s32>> mAtDirType_s{};
    gptr<const be<s32>> mAtAttr_s{};
    gptr<const be<s32>> mAtType_s{};
    gptr<const be<s32>> mAtShieldBreakPower_s{};
    gptr<const be<s32>> mAtImpact_s{};
    gptr<const be<s32>> mAtPowerReduce_s{};
    gptr<const be<s32>> mAtPower_s{};
    gptr<const be<s32>> mAtDamage_s{};
    gptr<const be<s32>> mSearchEndAngle_s{};
    gptr<be<bool>> mIsArrivedAtDestination_a{};
    gptr<sead::Vector3f> mDestinationPos_a{};
    gptr<sead::Vector3f> mFacePos_a{};
    gptr<void> mPriestBossMetaAIUnit_a{};
    u8 mFlagA0{};
    u8 mFlagA1{};
    u8 mPadA2[2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossEyeBeamFourth, mAtDirType_s, 0x6c);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamFourth, mAtAttr_s, 0x70);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamFourth, mAtType_s, 0x74);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamFourth, mAtShieldBreakPower_s, 0x78);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamFourth, mAtImpact_s, 0x7c);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamFourth, mAtPowerReduce_s, 0x80);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamFourth, mAtPower_s, 0x84);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamFourth, mAtDamage_s, 0x88);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamFourth, mSearchEndAngle_s, 0x8c);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamFourth, mIsArrivedAtDestination_a, 0x90);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamFourth, mDestinationPos_a, 0x94);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamFourth, mFacePos_a, 0x98);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamFourth, mPriestBossMetaAIUnit_a, 0x9c);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamFourth, mFlagA0, 0xa0);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamFourth, mFlagA1, 0xa1);
    }
};
BOTW_CHECK_SIZE(PriestBossEyeBeamFourth, 0xa4);

} // namespace uking::ai

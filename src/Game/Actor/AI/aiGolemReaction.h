// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GolemReaction : public ksys::act::ai::Ai {
  public:
    static GolemReaction* construct(GolemReaction* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mClimbLimitTime_s{};
    gptr<const be<s32>> mClampRestClimbTime_s{};
    gptr<const be<s32>> mIgnoreBombTime_s{};
    sead::SafeString mRightArmTgtBodyName_s{};
    sead::SafeString mLeftArmTgtBodyName_s{};
    sead::SafeString mBreakArmLXLinkKey_s{};
    sead::SafeString mBodyArmLName1_s{};
    sead::SafeString mBodyArmLName2_s{};
    sead::SafeString mChmArmLName_s{};
    sead::SafeString mArmLMaterialName_s{};
    sead::SafeString mBreakArmRXLinkKey_s{};
    sead::SafeString mBodyArmRName1_s{};
    sead::SafeString mBodyArmRName2_s{};
    sead::SafeString mChmArmRName_s{};
    sead::SafeString mArmRMaterialName_s{};
    gptr<be<f32>> mGolemClimbedTime_a{};
    gptr<void> mGolemChemicalController_a{};
    BOTW_PAD(0x94, 0x20);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GolemReaction, mClimbLimitTime_s, 0x20);
        BOTW_CHECK_OFFSET(GolemReaction, mClampRestClimbTime_s, 0x24);
        BOTW_CHECK_OFFSET(GolemReaction, mIgnoreBombTime_s, 0x28);
        BOTW_CHECK_OFFSET(GolemReaction, mRightArmTgtBodyName_s, 0x2c);
        BOTW_CHECK_OFFSET(GolemReaction, mLeftArmTgtBodyName_s, 0x34);
        BOTW_CHECK_OFFSET(GolemReaction, mBreakArmLXLinkKey_s, 0x3c);
        BOTW_CHECK_OFFSET(GolemReaction, mBodyArmLName1_s, 0x44);
        BOTW_CHECK_OFFSET(GolemReaction, mBodyArmLName2_s, 0x4c);
        BOTW_CHECK_OFFSET(GolemReaction, mChmArmLName_s, 0x54);
        BOTW_CHECK_OFFSET(GolemReaction, mArmLMaterialName_s, 0x5c);
        BOTW_CHECK_OFFSET(GolemReaction, mBreakArmRXLinkKey_s, 0x64);
        BOTW_CHECK_OFFSET(GolemReaction, mBodyArmRName1_s, 0x6c);
        BOTW_CHECK_OFFSET(GolemReaction, mBodyArmRName2_s, 0x74);
        BOTW_CHECK_OFFSET(GolemReaction, mChmArmRName_s, 0x7c);
        BOTW_CHECK_OFFSET(GolemReaction, mArmRMaterialName_s, 0x84);
        BOTW_CHECK_OFFSET(GolemReaction, mGolemClimbedTime_a, 0x8c);
        BOTW_CHECK_OFFSET(GolemReaction, mGolemChemicalController_a, 0x90);
    }
};
BOTW_CHECK_SIZE(GolemReaction, 0xb4);

} // namespace uking::ai

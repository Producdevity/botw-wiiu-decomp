// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ExpandChemicalField : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct ChemHandleView {
        BOTW_PAD(0x00, 0x0c);
        be<u32> mId{};
        gptr<void> mSystem{};
        gptr<const be<u32>> mParamPtr{};
    };
    BOTW_CHECK_OFFSET(ChemHandleView, mId, 0x0c);
    BOTW_CHECK_OFFSET(ChemHandleView, mSystem, 0x10);
    BOTW_CHECK_OFFSET(ChemHandleView, mParamPtr, 0x14);

    gptr<const be<s32>> mAttackPower_m{};
    gptr<const be<s32>> mAttackAttr_m{};
    gptr<const be<s32>> mAttackType_m{};
    gptr<const be<s32>> mCutGrassType_m{};
    gptr<const be<s32>> mAttackTarget_m{};
    gptr<const be<s32>> mAttackDirType_m{};
    gptr<const be<f32>> mScaleTime_m{};
    gptr<const be<bool>> mIsReuseActor_m{};
    gptr<const be<bool>> mIsUseAtCollision_m{};
    sead::SafeString mXLinkKey_m{};
    be<f32> mScaleRate{};
    be<f32> mTargetScale{};
    gptr<ChemHandleView> mHandleA{};
    be<u32> mHandleAId{};
    gptr<ChemHandleView> mHandleB{};
    be<u32> mHandleBId{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ExpandChemicalField, mAttackPower_m, 0x10);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mAttackAttr_m, 0x14);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mAttackType_m, 0x18);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mCutGrassType_m, 0x1c);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mAttackTarget_m, 0x20);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mAttackDirType_m, 0x24);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mScaleTime_m, 0x28);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mIsReuseActor_m, 0x2c);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mIsUseAtCollision_m, 0x30);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mXLinkKey_m, 0x34);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mScaleRate, 0x3c);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mTargetScale, 0x40);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mHandleA, 0x44);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mHandleAId, 0x48);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mHandleB, 0x4c);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mHandleBId, 0x50);
    }
};
BOTW_CHECK_SIZE(ExpandChemicalField, 0x54);

} // namespace uking::action

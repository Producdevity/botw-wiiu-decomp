// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GolemRootBase : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x110]{};
    gptr<const be<s32>> mShaderASTargetBone_s{};
    gptr<const be<s32>> mBodyShaderSeqBank_s{};
    gptr<const be<s32>> mArmRShaderSeqBank_s{};
    gptr<const be<s32>> mArmLShaderSeqBank_s{};
    sead::SafeString mUpperArmL_PartsKey_s{};
    sead::SafeString mLowerArmL_PartsKey_s{};
    sead::SafeString mUpperArmR_PartsKey_s{};
    sead::SafeString mLowerArmR_PartsKey_s{};
    sead::SafeString mChemicalFieldKey_s{};
    sead::SafeString mBodyDeactiveAS_s{};
    sead::SafeString mArmRDeactiveAS_s{};
    sead::SafeString mArmLDeactiveAS_s{};
    sead::SafeString mBodyActiveAS_s{};
    sead::SafeString mArmRActiveAS_s{};
    sead::SafeString mArmLActiveAS_s{};
    sead::SafeString mBodyMimicAS_s{};
    sead::SafeString mArmRMimicAS_s{};
    sead::SafeString mArmLMimicAS_s{};
    sead::SafeString mGolemTextureName_m{};
    gptr<void> mGolemChemicalController_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GolemRootBase, mShaderASTargetBone_s, 0x130);
        BOTW_CHECK_OFFSET(GolemRootBase, mBodyShaderSeqBank_s, 0x134);
        BOTW_CHECK_OFFSET(GolemRootBase, mArmRShaderSeqBank_s, 0x138);
        BOTW_CHECK_OFFSET(GolemRootBase, mArmLShaderSeqBank_s, 0x13c);
        BOTW_CHECK_OFFSET(GolemRootBase, mUpperArmL_PartsKey_s, 0x140);
        BOTW_CHECK_OFFSET(GolemRootBase, mLowerArmL_PartsKey_s, 0x148);
        BOTW_CHECK_OFFSET(GolemRootBase, mUpperArmR_PartsKey_s, 0x150);
        BOTW_CHECK_OFFSET(GolemRootBase, mLowerArmR_PartsKey_s, 0x158);
        BOTW_CHECK_OFFSET(GolemRootBase, mChemicalFieldKey_s, 0x160);
        BOTW_CHECK_OFFSET(GolemRootBase, mBodyDeactiveAS_s, 0x168);
        BOTW_CHECK_OFFSET(GolemRootBase, mArmRDeactiveAS_s, 0x170);
        BOTW_CHECK_OFFSET(GolemRootBase, mArmLDeactiveAS_s, 0x178);
        BOTW_CHECK_OFFSET(GolemRootBase, mBodyActiveAS_s, 0x180);
        BOTW_CHECK_OFFSET(GolemRootBase, mArmRActiveAS_s, 0x188);
        BOTW_CHECK_OFFSET(GolemRootBase, mArmLActiveAS_s, 0x190);
        BOTW_CHECK_OFFSET(GolemRootBase, mBodyMimicAS_s, 0x198);
        BOTW_CHECK_OFFSET(GolemRootBase, mArmRMimicAS_s, 0x1a0);
        BOTW_CHECK_OFFSET(GolemRootBase, mArmLMimicAS_s, 0x1a8);
        BOTW_CHECK_OFFSET(GolemRootBase, mGolemTextureName_m, 0x1b0);
        BOTW_CHECK_OFFSET(GolemRootBase, mGolemChemicalController_a, 0x1b8);
    }
};
BOTW_CHECK_SIZE(GolemRootBase, 0x1bc);

} // namespace uking::ai

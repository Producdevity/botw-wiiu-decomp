// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkASTrgShootSkyArrow : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mSeqBank_s{};
    gptr<const be<s32>> mTargetBone_s{};
    sead::SafeString mBaseBoneName_s{};
    gptr<const sead::Vector3f> mFrontDirOfBaseBone_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkASTrgShootSkyArrow, mWeaponIdx_s, 0x10);
        BOTW_CHECK_OFFSET(ForkASTrgShootSkyArrow, mSeqBank_s, 0x14);
        BOTW_CHECK_OFFSET(ForkASTrgShootSkyArrow, mTargetBone_s, 0x18);
        BOTW_CHECK_OFFSET(ForkASTrgShootSkyArrow, mBaseBoneName_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkASTrgShootSkyArrow, mFrontDirOfBaseBone_s, 0x24);
        BOTW_CHECK_OFFSET(ForkASTrgShootSkyArrow, mTargetActor_d, 0x28);
    }
};
BOTW_CHECK_SIZE(ForkASTrgShootSkyArrow, 0x2c);

} // namespace uking::action

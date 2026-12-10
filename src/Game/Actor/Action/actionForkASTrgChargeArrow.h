// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkASTrgChargeArrow : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mIsEndState_s{};
    gptr<const be<s32>> mSeqBank_s{};
    gptr<const be<s32>> mTargetBone_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkASTrgChargeArrow, mWeaponIdx_s, 0x10);
        BOTW_CHECK_OFFSET(ForkASTrgChargeArrow, mIsEndState_s, 0x14);
        BOTW_CHECK_OFFSET(ForkASTrgChargeArrow, mSeqBank_s, 0x18);
        BOTW_CHECK_OFFSET(ForkASTrgChargeArrow, mTargetBone_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(ForkASTrgChargeArrow, 0x20);

} // namespace uking::action

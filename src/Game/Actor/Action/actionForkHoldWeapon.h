// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkHoldWeapon : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mSeqBank_s{};
    gptr<const be<s32>> mTargetBone_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkHoldWeapon, mWeaponIdx_s, 0x10);
        BOTW_CHECK_OFFSET(ForkHoldWeapon, mSeqBank_s, 0x14);
        BOTW_CHECK_OFFSET(ForkHoldWeapon, mTargetBone_s, 0x18);
    }
};
BOTW_CHECK_SIZE(ForkHoldWeapon, 0x1c);

} // namespace uking::action

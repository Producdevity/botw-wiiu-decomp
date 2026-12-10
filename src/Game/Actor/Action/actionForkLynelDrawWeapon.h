// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkLynelDrawWeapon : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeaponIdx0_s{};
    gptr<const be<s32>> mWeaponIdx1_s{};
    gptr<const be<s32>> mSeqBank_s{};
    gptr<const be<s32>> mTargetBone_s{};
    gptr<const be<s32>> mASWeaponIdx_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkLynelDrawWeapon, mWeaponIdx0_s, 0x10);
        BOTW_CHECK_OFFSET(ForkLynelDrawWeapon, mWeaponIdx1_s, 0x14);
        BOTW_CHECK_OFFSET(ForkLynelDrawWeapon, mSeqBank_s, 0x18);
        BOTW_CHECK_OFFSET(ForkLynelDrawWeapon, mTargetBone_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkLynelDrawWeapon, mASWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(ForkLynelDrawWeapon, mASName_s, 0x24);
    }
};
BOTW_CHECK_SIZE(ForkLynelDrawWeapon, 0x2c);

} // namespace uking::action

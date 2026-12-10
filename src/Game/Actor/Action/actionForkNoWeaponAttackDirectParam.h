// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkNoWeaponAttackDirectParam : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x50);
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mGuardBreakPower_s{};
    gptr<const be<s32>> mImpulse_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkNoWeaponAttackDirectParam, mAttackPower_s, 0x60);
        BOTW_CHECK_OFFSET(ForkNoWeaponAttackDirectParam, mGuardBreakPower_s, 0x64);
        BOTW_CHECK_OFFSET(ForkNoWeaponAttackDirectParam, mImpulse_s, 0x68);
    }
};
BOTW_CHECK_SIZE(ForkNoWeaponAttackDirectParam, 0x6c);

} // namespace uking::action

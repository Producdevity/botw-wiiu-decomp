// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkNoWeaponAttackAllTimeMinSet : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x50);
    gptr<const be<s32>> mMinDamage_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkNoWeaponAttackAllTimeMinSet, mMinDamage_s, 0x60);
    }
};
BOTW_CHECK_SIZE(ForkNoWeaponAttackAllTimeMinSet, 0x64);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DynamicAttackPowerExplode : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x40]{};
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mMinDamage_s{};
    gptr<const be<s32>> mPlayerDamage_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DynamicAttackPowerExplode, mAttackPower_s, 0x50);
        BOTW_CHECK_OFFSET(DynamicAttackPowerExplode, mMinDamage_s, 0x54);
        BOTW_CHECK_OFFSET(DynamicAttackPowerExplode, mPlayerDamage_s, 0x58);
    }
};
BOTW_CHECK_SIZE(DynamicAttackPowerExplode, 0x5c);

} // namespace uking::action

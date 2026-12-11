// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkLynelDrawWeaponASPlay : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x14];
    u8 mWeaponParam[0x08];

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkLynelDrawWeaponASPlay, mWeaponParam, 0x24);
    }
};
BOTW_CHECK_SIZE(ForkLynelDrawWeaponASPlay, 0x2c);

} // namespace uking::action

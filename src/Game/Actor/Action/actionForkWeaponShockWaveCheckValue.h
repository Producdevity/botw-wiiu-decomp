// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkWeaponShockWaveCheckValue : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x18]{};
    sead::SafeString mAtEventValue_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkWeaponShockWaveCheckValue, mAtEventValue_s, 0x28);
    }
};
BOTW_CHECK_SIZE(ForkWeaponShockWaveCheckValue, 0x30);

} // namespace uking::action

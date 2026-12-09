// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerSetVisibleWeapon : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<be<bool>> mSetVisible_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerSetVisibleWeapon, mSetVisible_d, 0x14); }
};
BOTW_CHECK_SIZE(PlayerSetVisibleWeapon, 0x18);

} // namespace uking::action

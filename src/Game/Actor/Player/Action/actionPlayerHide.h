// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerHide : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<bool>> mHidden_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerHide, mHidden_s, 0x14); }
};
BOTW_CHECK_SIZE(PlayerHide, 0x18);

} // namespace uking::action

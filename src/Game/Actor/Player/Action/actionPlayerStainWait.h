// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerStainWait : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x08);
    u8 mSub18[0x2c]{};
    u8 mSub44[0x04]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerStainWait, mSub18, 0x18);
        BOTW_CHECK_OFFSET(PlayerStainWait, mSub44, 0x44);
    }
};
BOTW_CHECK_SIZE(PlayerStainWait, 0x48);

} // namespace uking::action

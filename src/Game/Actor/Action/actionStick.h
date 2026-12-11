// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Stick : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x14);
    u8 mDefaultHandle[0x5c]{};
    u8 mAltHandle[0x70]{};
    be<s32> mStickMode{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Stick, mDefaultHandle, 0x24);
        BOTW_CHECK_OFFSET(Stick, mAltHandle, 0x80);
        BOTW_CHECK_OFFSET(Stick, mStickMode, 0xf0);
    }
};
BOTW_CHECK_SIZE(Stick, 0xf4);

} // namespace uking::action

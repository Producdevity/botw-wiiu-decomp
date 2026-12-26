// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PlayerGrab : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mIsPutByButton{};
    u8 mIsPutForced{};
    u8 mPad22[0x2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerGrab, mIsPutByButton, 0x20);
        BOTW_CHECK_OFFSET(PlayerGrab, mIsPutForced, 0x21);
    }
};
BOTW_CHECK_SIZE(PlayerGrab, 0x24);

} // namespace uking::ai

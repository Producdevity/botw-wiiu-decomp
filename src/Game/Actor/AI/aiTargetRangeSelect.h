// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TargetRangeSelect : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0xc]{};
    gptr<const be<bool>> mIsXZOnly_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(TargetRangeSelect, mIsXZOnly_s, 0x2c); }
};
BOTW_CHECK_SIZE(TargetRangeSelect, 0x30);

} // namespace uking::ai

// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class InWaterKeepSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x10]{};
    gptr<be<bool>> mIsKeepInWater_a{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(InWaterKeepSelect, mIsKeepInWater_a, 0x30); }
};
BOTW_CHECK_SIZE(InWaterKeepSelect, 0x34);

} // namespace uking::ai

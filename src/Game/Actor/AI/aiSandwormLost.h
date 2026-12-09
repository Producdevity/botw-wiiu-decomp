// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SandwormLost : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<f32>> mDiveSandOffset_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SandwormLost, mDiveSandOffset_s, 0x34); }
};
BOTW_CHECK_SIZE(SandwormLost, 0x38);

} // namespace uking::ai

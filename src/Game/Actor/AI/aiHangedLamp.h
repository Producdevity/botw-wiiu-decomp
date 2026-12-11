// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HangedLamp : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<bool>> mDisableImpulseByArrow_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(HangedLamp, mDisableImpulseByArrow_s, 0x34); }
};
BOTW_CHECK_SIZE(HangedLamp, 0x38);

} // namespace uking::ai

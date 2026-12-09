// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GetItemBrightBow : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mGetRadius_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GetItemBrightBow, mGetRadius_s, 0x24); }
};
BOTW_CHECK_SIZE(GetItemBrightBow, 0x28);

} // namespace uking::ai

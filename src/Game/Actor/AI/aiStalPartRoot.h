// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class StalPartRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x28]{};
    gptr<const be<f32>> mInvincibleTime_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(StalPartRoot, mInvincibleTime_s, 0x48); }
};
BOTW_CHECK_SIZE(StalPartRoot, 0x4c);

} // namespace uking::ai

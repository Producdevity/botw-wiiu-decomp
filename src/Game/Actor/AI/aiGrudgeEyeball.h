// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GrudgeEyeball : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mEyeballFirstState_m{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GrudgeEyeball, mEyeballFirstState_m, 0x20); }
};
BOTW_CHECK_SIZE(GrudgeEyeball, 0x24);

} // namespace uking::ai

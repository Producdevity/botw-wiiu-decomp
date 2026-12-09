// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SandwormRRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x110]{};
    gptr<const be<f32>> mSandOffset_s{};
    gptr<const be<f32>> mWeakPointDamageRate_s{};
    gptr<const be<f32>> mWeakChimicalDamageRate_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormRRoot, mSandOffset_s, 0x130);
        BOTW_CHECK_OFFSET(SandwormRRoot, mWeakPointDamageRate_s, 0x134);
        BOTW_CHECK_OFFSET(SandwormRRoot, mWeakChimicalDamageRate_s, 0x138);
    }
};
BOTW_CHECK_SIZE(SandwormRRoot, 0x13c);

} // namespace uking::ai

// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SandwormRRoot : public ksys::act::ai::Ai {
  public:
    static SandwormRRoot* construct(SandwormRRoot* self, const InitArg* arg);
    void loadParams_();
    void calc_();
    bool handleMessage_(const ksys::Message& message);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x110]{};
    gptr<const be<f32>> mSandOffset_s{};
    gptr<const be<f32>> mWeakPointDamageRate_s{};
    gptr<const be<f32>> mWeakChimicalDamageRate_s{};
    BOTW_PAD(0x13c, 0x6c);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormRRoot, mSandOffset_s, 0x130);
        BOTW_CHECK_OFFSET(SandwormRRoot, mWeakPointDamageRate_s, 0x134);
        BOTW_CHECK_OFFSET(SandwormRRoot, mWeakChimicalDamageRate_s, 0x138);
    }
};
BOTW_CHECK_SIZE(SandwormRRoot, 0x1a8);

} // namespace uking::ai

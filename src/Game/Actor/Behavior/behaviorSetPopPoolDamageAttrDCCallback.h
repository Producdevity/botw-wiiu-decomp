// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetPopPoolDamageAttrDCCallback : public ksys::act::ai::Behavior {
  public:
    void enter();

  protected:
    BOTW_PAD(0x14, 0x04);
    gptr<const be<u32>> mAttrParamA;
    gptr<const be<u32>> mAttrParamB;
    BOTW_PAD(0x20, 0x14);
    be<u32> mResolvedAttrA;
    be<u32> mResolvedAttrB;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetPopPoolDamageAttrDCCallback, mAttrParamA, 0x18);
        BOTW_CHECK_OFFSET(SetPopPoolDamageAttrDCCallback, mAttrParamB, 0x1c);
        BOTW_CHECK_OFFSET(SetPopPoolDamageAttrDCCallback, mResolvedAttrA, 0x34);
        BOTW_CHECK_OFFSET(SetPopPoolDamageAttrDCCallback, mResolvedAttrB, 0x38);
    }
};
BOTW_CHECK_SIZE(SetPopPoolDamageAttrDCCallback, 0x3c);

} // namespace uking::behavior

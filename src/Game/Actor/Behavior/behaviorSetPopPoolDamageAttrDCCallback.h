// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetPopPoolDamageAttrDCCallback : public ksys::act::ai::Behavior {
  public:
    struct DamageCallback {
        BOTW_PAD(0x00, 0x08);
        gptr<void> mOwner;
        BOTW_PAD(0x0c, 0x04);
#if BOTW_GUEST_LAYOUT
        gptr<const void> mVtable;
#endif
    };
    BOTW_CHECK_SIZE(DamageCallback, 0x14);
    BOTW_CHECK_OFFSET(DamageCallback, mOwner, 0x08);
    BOTW_CHECK_OFFSET(DamageCallback, mVtable, 0x10);

    static void destroy(SetPopPoolDamageAttrDCCallback* self, u32 flags);
    void enter();
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x04);
    gptr<const be<u32>> mAttrParamA;
    gptr<const be<u32>> mAttrParamB;
    DamageCallback mCallback;
    be<u32> mResolvedAttrA;
    be<u32> mResolvedAttrB;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetPopPoolDamageAttrDCCallback, mAttrParamA, 0x18);
        BOTW_CHECK_OFFSET(SetPopPoolDamageAttrDCCallback, mAttrParamB, 0x1c);
        BOTW_CHECK_OFFSET(SetPopPoolDamageAttrDCCallback, mCallback, 0x20);
        BOTW_CHECK_OFFSET(SetPopPoolDamageAttrDCCallback, mResolvedAttrA, 0x34);
        BOTW_CHECK_OFFSET(SetPopPoolDamageAttrDCCallback, mResolvedAttrB, 0x38);
    }
};
BOTW_CHECK_SIZE(SetPopPoolDamageAttrDCCallback, 0x3c);

} // namespace uking::behavior

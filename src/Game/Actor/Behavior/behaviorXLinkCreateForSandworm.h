// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class XLinkCreateForSandworm : public ksys::act::ai::Behavior {
  public:
    static void destroy(XLinkCreateForSandworm* self, u32 flags);
    void enter();
    void calc();
    void leave();
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x28);
    gptr<const be<s32>> mPosType;
    sead::SafeString mBoneKey;
    be<s16> mStateA;
    be<s16> mStateB;
    be<u32> mBoneHandle;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(XLinkCreateForSandworm, mPosType, 0x3c);
        BOTW_CHECK_OFFSET(XLinkCreateForSandworm, mBoneKey, 0x40);
        BOTW_CHECK_OFFSET(XLinkCreateForSandworm, mStateA, 0x48);
        BOTW_CHECK_OFFSET(XLinkCreateForSandworm, mStateB, 0x4a);
        BOTW_CHECK_OFFSET(XLinkCreateForSandworm, mBoneHandle, 0x4c);
    }
};
BOTW_CHECK_SIZE(XLinkCreateForSandworm, 0x50);

} // namespace uking::behavior

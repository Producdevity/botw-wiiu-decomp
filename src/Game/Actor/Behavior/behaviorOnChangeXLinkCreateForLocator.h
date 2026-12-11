// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class OnChangeXLinkCreateForLocator : public ksys::act::ai::Behavior {
  public:
    static void destroy(OnChangeXLinkCreateForLocator* self, u32 flags);
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x0c);
    gptr<const be<s32>> mEmitSourceType;
    sead::SafeString mTargetLocaterName;
    gptr<void> mLocator2c;
    gptr<void> mLocator30;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OnChangeXLinkCreateForLocator, mEmitSourceType, 0x20);
        BOTW_CHECK_OFFSET(OnChangeXLinkCreateForLocator, mTargetLocaterName, 0x24);
        BOTW_CHECK_OFFSET(OnChangeXLinkCreateForLocator, mLocator2c, 0x2c);
        BOTW_CHECK_OFFSET(OnChangeXLinkCreateForLocator, mLocator30, 0x30);
    }
};
BOTW_CHECK_SIZE(OnChangeXLinkCreateForLocator, 0x34);

} // namespace uking::behavior

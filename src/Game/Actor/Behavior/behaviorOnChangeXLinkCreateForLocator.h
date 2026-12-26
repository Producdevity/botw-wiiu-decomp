// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "container/seadBuffer.h"
#include "prim/seadSafeString.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class OnChangeXLinkCreateForLocator : public ksys::act::ai::Behavior {
  public:
    static void destroy(OnChangeXLinkCreateForLocator* self, u32 flags);
    bool init_(sead::Heap* heap);
    void loadParams();

  protected:
    /// Place of a linked map object that emits the sound or effect.
    struct Locator {
        gptr<void> mFieldBodyGroup;
        be<f32> mMtx[3][4];
        be<s32> mObjectIndex;
    };
    BOTW_CHECK_SIZE(Locator, 0x38);

    void allocLocators_(s32 num, sead::Heap* heap);

    BOTW_PAD(0x14, 0x0c);
    gptr<const be<s32>> mEmitSourceType;
    sead::SafeString mTargetLocaterName;
    sead::Buffer<Locator> mLocators;
    be<bool> mHasTarget;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OnChangeXLinkCreateForLocator, mEmitSourceType, 0x20);
        BOTW_CHECK_OFFSET(OnChangeXLinkCreateForLocator, mTargetLocaterName, 0x24);
        BOTW_CHECK_OFFSET(OnChangeXLinkCreateForLocator, mLocators, 0x2c);
        BOTW_CHECK_OFFSET(OnChangeXLinkCreateForLocator, mHasTarget, 0x34);
    }
};
BOTW_CHECK_SIZE(OnChangeXLinkCreateForLocator, 0x38);

} // namespace uking::behavior

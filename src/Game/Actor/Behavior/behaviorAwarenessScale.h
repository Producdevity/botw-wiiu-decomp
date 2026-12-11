// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AwarenessScale : public ksys::act::ai::Behavior {
  public:
    static void destroy(AwarenessScale* self, u32 flags);
    void enter_(void* arg);
    void leave_();
    void loadParams_();
    void handlePendingChildChange_();
    void* getChild(u32 idx);
    void postLeave();
    bool checkDerivedRuntimeTypeInfo(const void* info) const;
    bool isChangeable();
    bool isFinished();
    bool isFailed();

  protected:
    be<u16> mChildIdx;
    BOTW_PAD(0x16, 2);
    be<u32> mChildCount;
    gptr<gptr<void>> mChildren;
    gptr<const be<f32>> mScale;
    be<f32> mSavedScales[4];

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AwarenessScale, mChildIdx, 0x14);
        BOTW_CHECK_OFFSET(AwarenessScale, mChildCount, 0x18);
        BOTW_CHECK_OFFSET(AwarenessScale, mChildren, 0x1c);
        BOTW_CHECK_OFFSET(AwarenessScale, mScale, 0x20);
        BOTW_CHECK_OFFSET(AwarenessScale, mSavedScales, 0x24);
    }
};
BOTW_CHECK_SIZE(AwarenessScale, 0x34);

class AwarenessScaleBehavior : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const be<f32>> mScaleParams[4];

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AwarenessScaleBehavior, mScaleParams, 0x14); }
};
BOTW_CHECK_SIZE(AwarenessScaleBehavior, 0x24);

} // namespace uking::behavior

// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCSuspend : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mWaitTime_s{};
    gptr<const be<s32>> mEndMoveTime_s{};
    gptr<const be<s32>> mRetryCount_s{};
    gptr<const be<f32>> mSearchRadius_s{};
    sead::SafeString mASName_d{};
    be<s32> mRetryCount{};
    be<f32> mWaitTimer{};
    be<f32> mWaitDuration{};
    be<f32> mSuspendTimer{};
    be<f32> mEndMoveTimer{};
    be<f32> mEndMoveDuration{};
    be<f32> mEndMoveSuspendTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCSuspend, mWaitTime_s, 0x20);
        BOTW_CHECK_OFFSET(NPCSuspend, mEndMoveTime_s, 0x24);
        BOTW_CHECK_OFFSET(NPCSuspend, mRetryCount_s, 0x28);
        BOTW_CHECK_OFFSET(NPCSuspend, mSearchRadius_s, 0x2c);
        BOTW_CHECK_OFFSET(NPCSuspend, mASName_d, 0x30);
        BOTW_CHECK_OFFSET(NPCSuspend, mRetryCount, 0x38);
        BOTW_CHECK_OFFSET(NPCSuspend, mWaitTimer, 0x3c);
        BOTW_CHECK_OFFSET(NPCSuspend, mWaitDuration, 0x40);
        BOTW_CHECK_OFFSET(NPCSuspend, mSuspendTimer, 0x44);
        BOTW_CHECK_OFFSET(NPCSuspend, mEndMoveTimer, 0x48);
        BOTW_CHECK_OFFSET(NPCSuspend, mEndMoveDuration, 0x4c);
        BOTW_CHECK_OFFSET(NPCSuspend, mEndMoveSuspendTimer, 0x50);
    }
};
BOTW_CHECK_SIZE(NPCSuspend, 0x54);

} // namespace uking::ai

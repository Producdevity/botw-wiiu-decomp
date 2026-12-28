// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GolemRoot : public ksys::act::ai::Ai {
  public:
    static GolemRoot* construct(GolemRoot* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

  protected:
    u8 mStatePad[0x1ac]{};
    gptr<const be<s32>> mClimbFinishTime_s{};
    gptr<const be<f32>> mStandContactHeight_s{};
    gptr<const be<bool>> mIsBreakContactTree_s{};
    sead::SafeString mGolemWeakPointLocation_m{};
    sead::SafeString mGolemSleepType_m{};
    sead::SafeString mGolemWeakPointActor_m{};
    gptr<be<f32>> mGolemClimbedTime_a{};
    u8 mSub1F4[0x4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GolemRoot, mClimbFinishTime_s, 0x1cc);
        BOTW_CHECK_OFFSET(GolemRoot, mStandContactHeight_s, 0x1d0);
        BOTW_CHECK_OFFSET(GolemRoot, mIsBreakContactTree_s, 0x1d4);
        BOTW_CHECK_OFFSET(GolemRoot, mGolemWeakPointLocation_m, 0x1d8);
        BOTW_CHECK_OFFSET(GolemRoot, mGolemSleepType_m, 0x1e0);
        BOTW_CHECK_OFFSET(GolemRoot, mGolemWeakPointActor_m, 0x1e8);
        BOTW_CHECK_OFFSET(GolemRoot, mGolemClimbedTime_a, 0x1f0);
        BOTW_CHECK_OFFSET(GolemRoot, mSub1F4, 0x1f4);
    }
};
BOTW_CHECK_SIZE(GolemRoot, 0x1f8);

} // namespace uking::ai

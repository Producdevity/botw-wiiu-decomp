// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LeadToTarget : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();

  protected:
    gptr<const be<f32>> mSuccessRadius_s{};
    gptr<const be<f32>> mWaitDistance_s{};
    gptr<const be<f32>> mResumeLeadDistance_s{};
    gptr<const be<f32>> mOkPathFailRange_s{};
    gptr<const be<f32>> mWaitFramesAfterArrive_s{};
    gptr<const be<bool>> mDontWaitIfLeaderIsAhead_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mLeaderActor_d{};
    be<f32> mWaitTimer{};
    BOTW_PAD(0x44, 0x08);
    be<f32> mSuccessRadiusSq{};
    be<f32> mWaitDistanceSq{};
    be<f32> mResumeLeadDistanceSq{};
    be<f32> mOkPathFailRangeSq{};
    u8 mArrived{};
    BOTW_PAD(0x5d, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LeadToTarget, mSuccessRadius_s, 0x20);
        BOTW_CHECK_OFFSET(LeadToTarget, mWaitDistance_s, 0x24);
        BOTW_CHECK_OFFSET(LeadToTarget, mResumeLeadDistance_s, 0x28);
        BOTW_CHECK_OFFSET(LeadToTarget, mOkPathFailRange_s, 0x2c);
        BOTW_CHECK_OFFSET(LeadToTarget, mWaitFramesAfterArrive_s, 0x30);
        BOTW_CHECK_OFFSET(LeadToTarget, mDontWaitIfLeaderIsAhead_s, 0x34);
        BOTW_CHECK_OFFSET(LeadToTarget, mTargetPos_d, 0x38);
        BOTW_CHECK_OFFSET(LeadToTarget, mLeaderActor_d, 0x3c);
        BOTW_CHECK_OFFSET(LeadToTarget, mWaitTimer, 0x40);
        BOTW_CHECK_OFFSET(LeadToTarget, mSuccessRadiusSq, 0x4c);
        BOTW_CHECK_OFFSET(LeadToTarget, mWaitDistanceSq, 0x50);
        BOTW_CHECK_OFFSET(LeadToTarget, mResumeLeadDistanceSq, 0x54);
        BOTW_CHECK_OFFSET(LeadToTarget, mOkPathFailRangeSq, 0x58);
        BOTW_CHECK_OFFSET(LeadToTarget, mArrived, 0x5c);
    }
};
BOTW_CHECK_SIZE(LeadToTarget, 0x60);

} // namespace uking::ai

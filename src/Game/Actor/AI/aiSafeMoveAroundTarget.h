// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SafeMoveAroundTarget : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mForceTurnTimeBase_s{};
    gptr<const be<s32>> mForceTurnTimeRand_s{};
    gptr<const be<s32>> mForceTurnStopTimeBase_s{};
    gptr<const be<s32>> mForceTurnStopTimeRand_s{};
    gptr<const be<s32>> mUpdateTargetPosTime_s{};
    gptr<const be<s32>> mUpdateNumCalc_s{};
    gptr<const be<f32>> mStartRange_s{};
    gptr<const be<f32>> mEndRange_s{};
    gptr<const be<f32>> mChangeRangeRate_s{};
    gptr<const be<f32>> mTargetOffsetDegree_s{};
    gptr<const be<f32>> mLOSFailOffsetDegree_s{};
    gptr<const be<f32>> mMinOffsetLength_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SafeMoveAroundTarget, mForceTurnTimeBase_s, 0x20);
        BOTW_CHECK_OFFSET(SafeMoveAroundTarget, mForceTurnTimeRand_s, 0x24);
        BOTW_CHECK_OFFSET(SafeMoveAroundTarget, mForceTurnStopTimeBase_s, 0x28);
        BOTW_CHECK_OFFSET(SafeMoveAroundTarget, mForceTurnStopTimeRand_s, 0x2c);
        BOTW_CHECK_OFFSET(SafeMoveAroundTarget, mUpdateTargetPosTime_s, 0x30);
        BOTW_CHECK_OFFSET(SafeMoveAroundTarget, mUpdateNumCalc_s, 0x34);
        BOTW_CHECK_OFFSET(SafeMoveAroundTarget, mStartRange_s, 0x38);
        BOTW_CHECK_OFFSET(SafeMoveAroundTarget, mEndRange_s, 0x3c);
        BOTW_CHECK_OFFSET(SafeMoveAroundTarget, mChangeRangeRate_s, 0x40);
        BOTW_CHECK_OFFSET(SafeMoveAroundTarget, mTargetOffsetDegree_s, 0x44);
        BOTW_CHECK_OFFSET(SafeMoveAroundTarget, mLOSFailOffsetDegree_s, 0x48);
        BOTW_CHECK_OFFSET(SafeMoveAroundTarget, mMinOffsetLength_s, 0x4c);
        BOTW_CHECK_OFFSET(SafeMoveAroundTarget, mTargetPos_d, 0x50);
    }
};
BOTW_CHECK_SIZE(SafeMoveAroundTarget, 0x54);

} // namespace uking::ai

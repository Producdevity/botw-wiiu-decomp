// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCRunaway : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mReleaseDistance_s{};
    gptr<const be<f32>> mCorneredDistance_s{};
    gptr<const be<f32>> mStandRateTime_s{};
    gptr<const be<f32>> mStandingTime_s{};
    gptr<be<s32>> mTerrorLevel_d{};
    gptr<be<s32>> mTerrorLayer_d{};
    gptr<be<bool>> mIsReturnFromDemo_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mTargetVel_d{};
    gptr<void> mNpcActor{};
    be<u32> mGParamValue{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCRunaway, mReleaseDistance_s, 0x20);
        BOTW_CHECK_OFFSET(NPCRunaway, mCorneredDistance_s, 0x24);
        BOTW_CHECK_OFFSET(NPCRunaway, mStandRateTime_s, 0x28);
        BOTW_CHECK_OFFSET(NPCRunaway, mStandingTime_s, 0x2c);
        BOTW_CHECK_OFFSET(NPCRunaway, mTerrorLevel_d, 0x30);
        BOTW_CHECK_OFFSET(NPCRunaway, mTerrorLayer_d, 0x34);
        BOTW_CHECK_OFFSET(NPCRunaway, mIsReturnFromDemo_d, 0x38);
        BOTW_CHECK_OFFSET(NPCRunaway, mTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(NPCRunaway, mTargetVel_d, 0x40);
        BOTW_CHECK_OFFSET(NPCRunaway, mNpcActor, 0x44);
        BOTW_CHECK_OFFSET(NPCRunaway, mGParamValue, 0x48);
    }
};
BOTW_CHECK_SIZE(NPCRunaway, 0x4c);

} // namespace uking::ai

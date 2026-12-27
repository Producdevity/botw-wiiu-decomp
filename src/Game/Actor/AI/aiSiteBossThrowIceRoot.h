// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SiteBossThrowIceRoot : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mIgnitionNum_s{};
    sead::SafeString mThrowActorName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    u8 mWaitState{};
    BOTW_PAD(0x35, 0x03);
    u8 mTurnCtrl[0x24]{};
    be<f32> mWaitTimer{};
    be<f32> mWaitTimerInit{};
    be<f32> mWaitTimerLimit{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossThrowIceRoot, mIgnitionNum_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossThrowIceRoot, mThrowActorName_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossThrowIceRoot, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossThrowIceRoot, mTargetActor_d, 0x30);
        BOTW_CHECK_OFFSET(SiteBossThrowIceRoot, mWaitState, 0x34);
        BOTW_CHECK_OFFSET(SiteBossThrowIceRoot, mTurnCtrl, 0x38);
        BOTW_CHECK_OFFSET(SiteBossThrowIceRoot, mWaitTimer, 0x5c);
        BOTW_CHECK_OFFSET(SiteBossThrowIceRoot, mWaitTimerInit, 0x60);
        BOTW_CHECK_OFFSET(SiteBossThrowIceRoot, mWaitTimerLimit, 0x64);
    }
};
BOTW_CHECK_SIZE(SiteBossThrowIceRoot, 0x68);

} // namespace uking::ai

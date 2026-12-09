// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossNormalWarp : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mOffsetLength_s{};
    gptr<const be<f32>> mOffsetY_s{};
    gptr<const be<f32>> mWarpTime_s{};
    gptr<const be<f32>> mCheckShapeRadius_s{};
    gptr<const be<bool>> mIsUseChangePos_s{};
    gptr<const be<bool>> mIsEscapeFromPlayer_s{};
    gptr<const be<bool>> mIsWarpAtGround_s{};
    gptr<const be<bool>> mIsChasePlayer_s{};
    gptr<const be<bool>> mDisableGroundHit_s{};
    gptr<const be<bool>> mDisableAirWallHit_s{};
    gptr<const sead::Vector3f> mChaseDist_s{};
    gptr<const sead::Vector3f> mChaseDistOffset_s{};
    gptr<const sead::Vector3f> mHomePosOffset_s{};
    gptr<be<bool>> mIsReturnHome_d{};
    gptr<be<bool>> mIsForceWarp_d{};
    gptr<be<bool>> mIsPartsActorTgOn_d{};
    gptr<be<bool>> mIsKeepDisableDraw_d{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mOffsetLength_s, 0x10);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mOffsetY_s, 0x14);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mWarpTime_s, 0x18);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mCheckShapeRadius_s, 0x1c);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mIsUseChangePos_s, 0x20);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mIsEscapeFromPlayer_s, 0x24);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mIsWarpAtGround_s, 0x28);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mIsChasePlayer_s, 0x2c);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mDisableGroundHit_s, 0x30);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mDisableAirWallHit_s, 0x34);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mChaseDist_s, 0x38);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mChaseDistOffset_s, 0x3c);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mHomePosOffset_s, 0x40);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mIsReturnHome_d, 0x44);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mIsForceWarp_d, 0x48);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mIsPartsActorTgOn_d, 0x4c);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mIsKeepDisableDraw_d, 0x50);
        BOTW_CHECK_OFFSET(LastBossNormalWarp, mTargetPos_d, 0x54);
    }
};
BOTW_CHECK_SIZE(LastBossNormalWarp, 0x58);

} // namespace uking::action

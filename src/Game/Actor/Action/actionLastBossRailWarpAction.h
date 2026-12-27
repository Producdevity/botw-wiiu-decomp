// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossRailWarpAction : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mWarpTime_s{};
    gptr<const be<f32>> mYOffset_s{};
    gptr<const be<bool>> mIsUpdateHomePos_s{};
    gptr<const be<bool>> mIsTurnToPlayer_s{};
    gptr<be<s32>> mRailIndex_d{};
    gptr<be<bool>> mIsPartsActorTgOn_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<f32> mTimer{};
    be<f32> mMaxTimer{};
    be<f32> mFloat34{};
    be<u32> mRotMtx[9]{};
    sead::Vector3f mTargetPos{};
    sead::Vector3f mTargetDir{};
    be<f32> mRate{};
    be<s32> mCurRailIdx{};
    be<bool> mIsWarping{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mWarpTime_s, 0x10);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mYOffset_s, 0x14);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mIsUpdateHomePos_s, 0x18);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mIsTurnToPlayer_s, 0x1c);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mRailIndex_d, 0x20);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mIsPartsActorTgOn_d, 0x24);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mTargetPos_d, 0x28);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mTimer, 0x2c);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mMaxTimer, 0x30);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mFloat34, 0x34);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mRotMtx, 0x38);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mTargetPos, 0x5c);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mTargetDir, 0x68);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mRate, 0x74);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mCurRailIdx, 0x78);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mIsWarping, 0x7c);
    }
};
BOTW_CHECK_SIZE(LastBossRailWarpAction, 0x80);

} // namespace uking::action

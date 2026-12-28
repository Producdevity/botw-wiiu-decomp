// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossPostNormalWarp : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mWaitTime_s{};
    gptr<const be<bool>> mNoCryAnime_s{};
    gptr<const be<bool>> mIsTurnToTarget_s{};
    gptr<const be<bool>> mIsCheckDistFromTarget_s{};
    sead::SafeString mASName_s{};
    gptr<be<bool>> mIsKeepDisableDraw_d{};
    gptr<be<bool>> mIsPartsActorTgOn_d{};
    gptr<be<bool>> mIsPartsWarpEffectSync_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<u8> mStartedWait{};
    BOTW_PAD(0x39, 0x3);
    be<f32> mSyncDuration{};
    be<f32> mWaitTimer{};
    be<f32> mWaitTimerReset{};
    be<f32> mWaitBlendFrame{};
    be<f32> mSyncTimer{};
    be<f32> mSyncTimerReset{};
    be<f32> mSyncBlendFrame{};
    u8 mRotCtrl[0x24]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mWaitTime_s, 0x10);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mNoCryAnime_s, 0x14);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mIsTurnToTarget_s, 0x18);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mIsCheckDistFromTarget_s, 0x1c);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mASName_s, 0x20);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mIsKeepDisableDraw_d, 0x28);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mIsPartsActorTgOn_d, 0x2c);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mIsPartsWarpEffectSync_d, 0x30);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mTargetPos_d, 0x34);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mStartedWait, 0x38);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mSyncDuration, 0x3c);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mWaitTimer, 0x40);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mWaitTimerReset, 0x44);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mWaitBlendFrame, 0x48);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mSyncTimer, 0x4c);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mSyncTimerReset, 0x50);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mSyncBlendFrame, 0x54);
        BOTW_CHECK_OFFSET(LastBossPostNormalWarp, mRotCtrl, 0x58);
    }
};
BOTW_CHECK_SIZE(LastBossPostNormalWarp, 0x7c);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossPhaseSecond : public ksys::act::ai::Ai {
  public:
    static PriestBossPhaseSecond* construct(PriestBossPhaseSecond* self, const InitArg* arg);
    static void destroy(PriestBossPhaseSecond* self, u32 flags);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    void calc_();
    bool handleMessage_(const ksys::Message* message);

  protected:
    u8 mStatePad[0x30]{};
    gptr<const be<s32>> mModeChangeLife_s{};
    gptr<const be<s32>> mSimAtkMax_s{};
    gptr<const be<s32>> mBowEquipMax_s{};
    gptr<const be<s32>> mSyncAtkMax_s{};
    gptr<const be<f32>> mModeChangeBlockTime_s{};
    gptr<const be<f32>> mRespawnSpan_s{};
    gptr<const be<f32>> mRespawnBaseSpace_s{};
    gptr<const be<f32>> mRespawnBaseMoveTime_s{};
    gptr<const be<f32>> mRespawnBaseInterval_s{};
    gptr<const be<f32>> mCircleFormRange_s{};
    gptr<const be<f32>> mCircleFormRushWait_s{};
    gptr<const be<f32>> mCircleFormRushInterval_s{};
    gptr<const be<f32>> mCircleFormShootWait_s{};
    gptr<const be<f32>> mCircleFormShootInterval_s{};
    gptr<const be<f32>> mLineFormDistFromPlayer_s{};
    gptr<const be<f32>> mLineFormSpace_s{};
    gptr<const be<f32>> mLineFormRushWait_s{};
    gptr<const be<f32>> mLineFormRushInterval_s{};
    gptr<const be<f32>> mLineFormFallWait_s{};
    gptr<const be<f32>> mLineFormFallInterval_s{};
    gptr<const be<s32>> mPriestBossStartPhase_m{};
    u8 mPadA4[0x42c]{};
    be<s32> mPoolCount{};
    be<s32> mPoolCapacity{};
    gptr<gptr<void>> mPoolArray{};
    gptr<void> mPoolFreeHead{};
    gptr<void> mPoolBuf{};
    u8 mPad4e4[0x4]{};
    gptr<void> mFormationUnit{};
    u8 mSub4ec[0x210]{};
    u8 mSub6fc[0x4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mFormationUnit, 0x4e8);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mModeChangeLife_s, 0x50);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mSimAtkMax_s, 0x54);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mBowEquipMax_s, 0x58);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mSyncAtkMax_s, 0x5c);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mModeChangeBlockTime_s, 0x60);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mRespawnSpan_s, 0x64);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mRespawnBaseSpace_s, 0x68);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mRespawnBaseMoveTime_s, 0x6c);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mRespawnBaseInterval_s, 0x70);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mCircleFormRange_s, 0x74);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mCircleFormRushWait_s, 0x78);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mCircleFormRushInterval_s, 0x7c);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mCircleFormShootWait_s, 0x80);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mCircleFormShootInterval_s, 0x84);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mLineFormDistFromPlayer_s, 0x88);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mLineFormSpace_s, 0x8c);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mLineFormRushWait_s, 0x90);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mLineFormRushInterval_s, 0x94);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mLineFormFallWait_s, 0x98);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mLineFormFallInterval_s, 0x9c);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mPriestBossStartPhase_m, 0xa0);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mPoolCount, 0x4d0);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mPoolCapacity, 0x4d4);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mPoolArray, 0x4d8);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mPoolFreeHead, 0x4dc);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mPoolBuf, 0x4e0);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mSub4ec, 0x4ec);
        BOTW_CHECK_OFFSET(PriestBossPhaseSecond, mSub6fc, 0x6fc);
    }
};
BOTW_CHECK_SIZE(PriestBossPhaseSecond, 0x700);

} // namespace uking::ai

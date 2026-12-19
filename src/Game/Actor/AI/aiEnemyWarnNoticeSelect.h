// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyWarnNoticeSelect : public ksys::act::ai::Ai {
  public:
    static EnemyWarnNoticeSelect* construct(EnemyWarnNoticeSelect* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<s32>> mWarnNoticeTime_s{};
    gptr<const be<s32>> mWarnNoticeTimeRnd_s{};
    gptr<const be<s32>> mWarnBlinkTime_s{};
    gptr<const be<s32>> mLostCounter_s{};
    gptr<const be<s32>> mPenaltyStair2Num_s{};
    gptr<const be<f32>> mMaxCountUp_s{};
    gptr<const be<f32>> mPenalty_s{};
    gptr<const be<s32>> mNoPenaltyNum_s{};
    gptr<const be<bool>> mIsSight_s{};
    gptr<const be<bool>> mIsWorry_s{};
    gptr<be<bool>> mForceNotice_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    gptr<be<bool>> mIsTrgChangeUnderWaterState_a{};
    BOTW_PAD(0x54, 0x4);
    be<s32> mLostCounterCur{};
    be<s32> mLostCounterMax{};
    BOTW_PAD(0x60, 0x4);
    be<s32> mVal64{};
    be<s32> mVal68{};
    BOTW_PAD(0x6c, 0x5c);
    be<u32> mValC8{};
    u8 mFlagCC{};
    u8 mFlagCD{};
    u8 mPadCE[2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mWarnNoticeTime_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mWarnNoticeTimeRnd_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mWarnBlinkTime_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mLostCounter_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mPenaltyStair2Num_s, 0x30);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mMaxCountUp_s, 0x34);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mPenalty_s, 0x38);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mNoPenaltyNum_s, 0x3c);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mIsSight_s, 0x40);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mIsWorry_s, 0x44);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mForceNotice_d, 0x48);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mTargetActor_d, 0x4c);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mIsTrgChangeUnderWaterState_a, 0x50);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mLostCounterCur, 0x58);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mLostCounterMax, 0x5c);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mVal64, 0x64);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mVal68, 0x68);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mValC8, 0xc8);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mFlagCC, 0xcc);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeSelect, mFlagCD, 0xcd);
    }
};
BOTW_CHECK_SIZE(EnemyWarnNoticeSelect, 0xd0);

} // namespace uking::ai

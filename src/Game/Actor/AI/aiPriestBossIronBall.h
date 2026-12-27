// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossIronBall : public ksys::act::ai::Ai {
  public:
    static PriestBossIronBall* construct(PriestBossIronBall* self, const InitArg* arg);

    void calc_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mIronBallWaitThunderTime_s{};
    gptr<const be<s32>> mChangeEndAnime_s{};
    gptr<const be<f32>> mIronBallOffsetY_s{};
    gptr<const be<f32>> mIronBallRadius_s{};
    gptr<const be<f32>> mIronBallAngle_s{};
    gptr<const be<f32>> mIronBallAngleOffset_s{};
    gptr<const be<bool>> mIsAfterAttack_s{};
    sead::SafeString mIronSummonLeftBoneName_s{};
    sead::SafeString mIronSummonRightBoneName_s{};
    gptr<void> mPriestBossMetaAIUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossIronBall, mIronBallWaitThunderTime_s, 0x20);
        BOTW_CHECK_OFFSET(PriestBossIronBall, mChangeEndAnime_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossIronBall, mIronBallOffsetY_s, 0x28);
        BOTW_CHECK_OFFSET(PriestBossIronBall, mIronBallRadius_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossIronBall, mIronBallAngle_s, 0x30);
        BOTW_CHECK_OFFSET(PriestBossIronBall, mIronBallAngleOffset_s, 0x34);
        BOTW_CHECK_OFFSET(PriestBossIronBall, mIsAfterAttack_s, 0x38);
        BOTW_CHECK_OFFSET(PriestBossIronBall, mIronSummonLeftBoneName_s, 0x3c);
        BOTW_CHECK_OFFSET(PriestBossIronBall, mIronSummonRightBoneName_s, 0x44);
        BOTW_CHECK_OFFSET(PriestBossIronBall, mPriestBossMetaAIUnit_a, 0x4c);
    }
};
BOTW_CHECK_SIZE(PriestBossIronBall, 0x50);

} // namespace uking::ai

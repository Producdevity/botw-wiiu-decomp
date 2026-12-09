// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossIronBallStageRotate : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x52c]{};
    gptr<const be<f32>> mIronBallSummonRadius_s{};
    gptr<const be<f32>> mIronBallSummonArchAngle_s{};
    gptr<const be<f32>> mIronBallSummonOffsetY_s{};
    gptr<be<bool>> mIsActive_a{};
    gptr<void> mPriestBossMetaAIUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossIronBallStageRotate, mIronBallSummonRadius_s, 0x54c);
        BOTW_CHECK_OFFSET(PriestBossIronBallStageRotate, mIronBallSummonArchAngle_s, 0x550);
        BOTW_CHECK_OFFSET(PriestBossIronBallStageRotate, mIronBallSummonOffsetY_s, 0x554);
        BOTW_CHECK_OFFSET(PriestBossIronBallStageRotate, mIsActive_a, 0x558);
        BOTW_CHECK_OFFSET(PriestBossIronBallStageRotate, mPriestBossMetaAIUnit_a, 0x55c);
    }
};
BOTW_CHECK_SIZE(PriestBossIronBallStageRotate, 0x560);

} // namespace uking::ai

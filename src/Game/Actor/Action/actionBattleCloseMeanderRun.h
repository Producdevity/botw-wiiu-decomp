// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BattleCloseMeanderRun : public ksys::act::ai::Action {
  public:
    static BattleCloseMeanderRun* construct(BattleCloseMeanderRun* self, const InitArg* arg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x68]{};
    gptr<const be<f32>> mMeanderWidth_s{};
    gptr<const be<f32>> mMeanderSpeed_s{};
    gptr<const be<f32>> mJumpUpSpeedReduceRatio_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BattleCloseMeanderRun, mMeanderWidth_s, 0x78);
        BOTW_CHECK_OFFSET(BattleCloseMeanderRun, mMeanderSpeed_s, 0x7c);
        BOTW_CHECK_OFFSET(BattleCloseMeanderRun, mJumpUpSpeedReduceRatio_s, 0x80);
    }
};
BOTW_CHECK_SIZE(BattleCloseMeanderRun, 0x84);

} // namespace uking::action

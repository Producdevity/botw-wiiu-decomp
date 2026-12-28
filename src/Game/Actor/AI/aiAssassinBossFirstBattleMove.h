// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinBossFirstBattleMove : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void leave_();
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<f32>> mDistXZ_s{};
    gptr<const be<f32>> mCheckTargetDist_s{};
    gptr<const be<f32>> mTooFarXZ_s{};
    sead::SafeString mAnchorName_s{};
    be<f32> mTimer{};
    be<s32> mTimerMin{};
    be<s32> mTimerMax{};
    sead::Vector3f mAnchorPos{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBossFirstBattleMove, mDistXZ_s, 0x20);
        BOTW_CHECK_OFFSET(AssassinBossFirstBattleMove, mCheckTargetDist_s, 0x24);
        BOTW_CHECK_OFFSET(AssassinBossFirstBattleMove, mTooFarXZ_s, 0x28);
        BOTW_CHECK_OFFSET(AssassinBossFirstBattleMove, mAnchorName_s, 0x2c);
        BOTW_CHECK_OFFSET(AssassinBossFirstBattleMove, mTimer, 0x34);
        BOTW_CHECK_OFFSET(AssassinBossFirstBattleMove, mTimerMin, 0x38);
        BOTW_CHECK_OFFSET(AssassinBossFirstBattleMove, mTimerMax, 0x3c);
        BOTW_CHECK_OFFSET(AssassinBossFirstBattleMove, mAnchorPos, 0x40);
    }
};
BOTW_CHECK_SIZE(AssassinBossFirstBattleMove, 0x4c);

} // namespace uking::ai

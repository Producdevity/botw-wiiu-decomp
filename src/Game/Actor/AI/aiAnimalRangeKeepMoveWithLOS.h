// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AnimalRangeKeepMoveWithLOS : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mFindPathBeginTimer_s{};
    gptr<const be<s32>> mNoPathTimer_s{};
    gptr<const be<f32>> mCloseStartDist_s{};
    gptr<const be<f32>> mCloseEndDist_s{};
    gptr<const be<f32>> mLeaveStartDist_s{};
    gptr<const be<f32>> mLeaveEndDist_s{};
    gptr<const be<f32>> mBattleEndDist_s{};
    gptr<const be<f32>> mDistFailOnUnreachablePath_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mFindPathBeginTimer_s, 0x20);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mNoPathTimer_s, 0x24);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mCloseStartDist_s, 0x28);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mCloseEndDist_s, 0x2c);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mLeaveStartDist_s, 0x30);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mLeaveEndDist_s, 0x34);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mBattleEndDist_s, 0x38);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mDistFailOnUnreachablePath_s, 0x3c);
    }
};
BOTW_CHECK_SIZE(AnimalRangeKeepMoveWithLOS, 0x40);

} // namespace uking::ai

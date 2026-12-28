// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AnimalRangeKeepMove : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    void calc_();

    bool isBeyondBattleEndDist() const;
    bool isWithinLeaveStartDist() const;

  protected:
    gptr<const be<s32>> mBattleEndTimerMin_s{};
    gptr<const be<s32>> mBattleEndTimerMax_s{};
    gptr<const be<f32>> mCloseStartDist_s{};
    gptr<const be<f32>> mCloseEndDist_s{};
    gptr<const be<f32>> mLeaveStartDist_s{};
    gptr<const be<f32>> mLeaveEndDist_s{};
    gptr<const be<f32>> mBattleEndDist_s{};
    be<f32> mBattleEndTimer{};
    be<s32> mTimerMin{};
    be<s32> mTimerMax{};
    sead::Vector3f mStartPos{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalRangeKeepMove, mBattleEndTimerMin_s, 0x20);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMove, mBattleEndTimerMax_s, 0x24);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMove, mCloseStartDist_s, 0x28);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMove, mCloseEndDist_s, 0x2c);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMove, mLeaveStartDist_s, 0x30);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMove, mLeaveEndDist_s, 0x34);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMove, mBattleEndDist_s, 0x38);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMove, mBattleEndTimer, 0x3c);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMove, mTimerMin, 0x40);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMove, mTimerMax, 0x44);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMove, mStartPos, 0x48);
    }
};
BOTW_CHECK_SIZE(AnimalRangeKeepMove, 0x54);

} // namespace uking::ai

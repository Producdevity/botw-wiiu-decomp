// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AnimalRoam : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x3c]{};
    gptr<const be<s32>> mFinishChangeCount_s{};
    gptr<const be<f32>> mLimitRadius_s{};
    gptr<const be<f32>> mChangeWaitRate_s{};
    gptr<const be<f32>> mFramesStuckOnTerrainAction_s{};
    gptr<const be<bool>> mIsSendGoalPos_s{};
    gptr<const be<bool>> mCheckValidStartPos_s{};
    gptr<const be<bool>> mCheckLOS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalRoam, mFinishChangeCount_s, 0x5c);
        BOTW_CHECK_OFFSET(AnimalRoam, mLimitRadius_s, 0x60);
        BOTW_CHECK_OFFSET(AnimalRoam, mChangeWaitRate_s, 0x64);
        BOTW_CHECK_OFFSET(AnimalRoam, mFramesStuckOnTerrainAction_s, 0x68);
        BOTW_CHECK_OFFSET(AnimalRoam, mIsSendGoalPos_s, 0x6c);
        BOTW_CHECK_OFFSET(AnimalRoam, mCheckValidStartPos_s, 0x70);
        BOTW_CHECK_OFFSET(AnimalRoam, mCheckLOS_s, 0x74);
    }
};
BOTW_CHECK_SIZE(AnimalRoam, 0x78);

} // namespace uking::ai

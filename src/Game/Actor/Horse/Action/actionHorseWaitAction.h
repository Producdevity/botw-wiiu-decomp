// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseWaitAction : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool isFinished();
    void loadParams_();

  protected:
    gptr<const be<s32>> mUseGearType_s{};
    gptr<const be<f32>> mSmoothStopFrames_s{};
    gptr<const be<f32>> mSmoothStopFramesGear3_s{};
    gptr<const be<f32>> mMinFramesGear1_s{};
    gptr<const be<bool>> mIsCourbetteEnabled_s{};
    gptr<const be<bool>> mIsLight_s{};
    be<f32> mSmoothStopFrames{};
    be<f32> mSmoothStopCounter{};
    be<bool> mIsSmoothStopDone{};
    BOTW_PAD(0x31, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseWaitAction, mUseGearType_s, 0x10);
        BOTW_CHECK_OFFSET(HorseWaitAction, mSmoothStopFrames_s, 0x14);
        BOTW_CHECK_OFFSET(HorseWaitAction, mSmoothStopFramesGear3_s, 0x18);
        BOTW_CHECK_OFFSET(HorseWaitAction, mMinFramesGear1_s, 0x1c);
        BOTW_CHECK_OFFSET(HorseWaitAction, mIsCourbetteEnabled_s, 0x20);
        BOTW_CHECK_OFFSET(HorseWaitAction, mIsLight_s, 0x24);
        BOTW_CHECK_OFFSET(HorseWaitAction, mSmoothStopFrames, 0x28);
        BOTW_CHECK_OFFSET(HorseWaitAction, mSmoothStopCounter, 0x2c);
        BOTW_CHECK_OFFSET(HorseWaitAction, mIsSmoothStopDone, 0x30);
    }
};
BOTW_CHECK_SIZE(HorseWaitAction, 0x34);

} // namespace uking::action

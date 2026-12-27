// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BeeDamaged : public ksys::act::ai::Action {
  public:
    void calc_();
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mTime_s{};
    gptr<const be<f32>> mSubActorSpeed_s{};
    gptr<const be<f32>> mAddYSpeed_s{};
    u8 mTurnCtrl[0x24]{};
    be<f32> mTimerCurrent{};
    be<f32> mTimerDuration{};
    be<f32> mTimerRate{};
    sead::Vector3f mHitPos{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BeeDamaged, mTime_s, 0x10);
        BOTW_CHECK_OFFSET(BeeDamaged, mSubActorSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(BeeDamaged, mAddYSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(BeeDamaged, mTurnCtrl, 0x1c);
        BOTW_CHECK_OFFSET(BeeDamaged, mTimerCurrent, 0x40);
        BOTW_CHECK_OFFSET(BeeDamaged, mTimerDuration, 0x44);
        BOTW_CHECK_OFFSET(BeeDamaged, mTimerRate, 0x48);
        BOTW_CHECK_OFFSET(BeeDamaged, mHitPos, 0x4c);
    }
};
BOTW_CHECK_SIZE(BeeDamaged, 0x58);

} // namespace uking::action

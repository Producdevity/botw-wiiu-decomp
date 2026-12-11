// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TimeredHorseRideViewWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x18);
    gptr<const be<s32>> mTime_s{};
    gptr<const be<s32>> mTimeRand_s{};
    be<f32> mTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TimeredHorseRideViewWait, mTime_s, 0x28);
        BOTW_CHECK_OFFSET(TimeredHorseRideViewWait, mTimeRand_s, 0x2c);
        BOTW_CHECK_OFFSET(TimeredHorseRideViewWait, mTimer, 0x30);
    }
};
BOTW_CHECK_SIZE(TimeredHorseRideViewWait, 0x34);

} // namespace uking::action

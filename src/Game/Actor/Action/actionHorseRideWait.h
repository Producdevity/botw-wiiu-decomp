// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseRideWait : public ksys::act::ai::Action {
  public:
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x8);
    gptr<const be<s32>> mTime_s{};
    gptr<const be<s32>> mTimeRand_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRideWait, mTime_s, 0x18);
        BOTW_CHECK_OFFSET(HorseRideWait, mTimeRand_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(HorseRideWait, 0x20);

} // namespace uking::action

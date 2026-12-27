// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiHorseFollow.h"

namespace uking::ai {

class HorseMoveToPlayer : public HorseFollow {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mDistanceSuccessEndIfInterrupted_s{};
    gptr<const be<f32>> mDistanceResetGearInput_s{};
    u8 mFlags84{};
    u8 mPad85[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseMoveToPlayer, mDistanceSuccessEndIfInterrupted_s, 0x7c);
        BOTW_CHECK_OFFSET(HorseMoveToPlayer, mDistanceResetGearInput_s, 0x80);
        BOTW_CHECK_OFFSET(HorseMoveToPlayer, mFlags84, 0x84);
    }
};
BOTW_CHECK_SIZE(HorseMoveToPlayer, 0x88);

} // namespace uking::ai

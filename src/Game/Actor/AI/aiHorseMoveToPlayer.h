// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseMoveToPlayer : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x5c]{};
    gptr<const be<f32>> mDistanceSuccessEndIfInterrupted_s{};
    gptr<const be<f32>> mDistanceResetGearInput_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseMoveToPlayer, mDistanceSuccessEndIfInterrupted_s, 0x7c);
        BOTW_CHECK_OFFSET(HorseMoveToPlayer, mDistanceResetGearInput_s, 0x80);
    }
};
BOTW_CHECK_SIZE(HorseMoveToPlayer, 0x84);

} // namespace uking::ai

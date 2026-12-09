// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseRideChaseCommand : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x44]{};
    gptr<const be<f32>> mChaseKeepDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRideChaseCommand, mChaseKeepDist_s, 0x54);
    }
};
BOTW_CHECK_SIZE(HorseRideChaseCommand, 0x58);

} // namespace uking::action

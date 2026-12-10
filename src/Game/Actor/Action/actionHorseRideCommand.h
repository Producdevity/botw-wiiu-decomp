// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseRideCommand : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x18]{};
    gptr<const be<s32>> mCommandTiming_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(HorseRideCommand, mCommandTiming_s, 0x28); }
};
BOTW_CHECK_SIZE(HorseRideCommand, 0x2c);

} // namespace uking::action

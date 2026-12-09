// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCTravel : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

    bool hasPreDeleteCb();

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<f32>> mWaitHorseReturnDist_s{};
    gptr<const be<f32>> mGiveUpWaitHorseTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTravel, mWaitHorseReturnDist_s, 0x4c);
        BOTW_CHECK_OFFSET(NPCTravel, mGiveUpWaitHorseTime_s, 0x50);
    }
};
BOTW_CHECK_SIZE(NPCTravel, 0x54);

} // namespace uking::ai

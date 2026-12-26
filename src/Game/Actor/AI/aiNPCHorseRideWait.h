// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class NPCHorseRideWait : public ksys::act::ai::Ai {
  public:
    void leave_();
    bool handleMessage_(const ksys::Message* message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0x90]{};
    u8 mIsArrived{};
    u8 mIsStopped{};
    u8 mPadb2[0x6]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCHorseRideWait, mIsArrived, 0xb0);
        BOTW_CHECK_OFFSET(NPCHorseRideWait, mIsStopped, 0xb1);
    }
};
BOTW_CHECK_SIZE(NPCHorseRideWait, 0xb8);

} // namespace uking::ai

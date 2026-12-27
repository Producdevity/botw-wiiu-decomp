// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class HorseRiddenAI : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mFlags{};
    u8 mStatePad[0x3]{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(HorseRiddenAI, mFlags, 0x20); }
};
BOTW_CHECK_SIZE(HorseRiddenAI, 0x24);

} // namespace uking::ai

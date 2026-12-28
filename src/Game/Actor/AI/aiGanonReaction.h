// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GanonReaction : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    u8 mStatePad[0x20]{};
};
BOTW_CHECK_SIZE(GanonReaction, 0x40);

} // namespace uking::ai

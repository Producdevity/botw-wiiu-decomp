// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ForestGiantRecognizeTarget : public ksys::act::ai::Ai {
  public:
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};
BOTW_CHECK_SIZE(ForestGiantRecognizeTarget, 0x20);

} // namespace uking::ai

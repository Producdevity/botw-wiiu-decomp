// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DgnObj_DLC_SliderBlock : public ksys::act::ai::Ai {
  public:
    bool handleMessage_(const ksys::Message* message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::ai

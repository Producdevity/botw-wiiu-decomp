// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SwitchRightAndWrong : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool handleMessage_(const ksys::Message& msg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::ai

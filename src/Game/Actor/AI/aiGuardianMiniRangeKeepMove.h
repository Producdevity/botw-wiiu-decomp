// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GuardianMiniRangeKeepMove : public ksys::act::ai::Ai {
  public:
    static void destroy(GuardianMiniRangeKeepMove* self, u32 flags);
    void loadParams_();
    void leave_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::ai

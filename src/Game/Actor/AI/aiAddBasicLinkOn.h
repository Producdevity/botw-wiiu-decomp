// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class AddBasicLinkOn : public ksys::act::ai::Ai {
  public:
    static AddBasicLinkOn* construct(AddBasicLinkOn* self, const InitArg* arg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;
};

} // namespace uking::ai

// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyWarnNoticeEndChase : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool isFinished() const;
    bool isFailed() const;
    bool init_(sead::Heap* heap);
    void leave_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::ai

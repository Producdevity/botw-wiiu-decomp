// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class RepeatByLargeDamage : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;
    void calc_();

  protected:
    be<bool> mIsFirstCalc{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(RepeatByLargeDamage, mIsFirstCalc, 0x20); }
};
BOTW_CHECK_SIZE(RepeatByLargeDamage, 0x24);

} // namespace uking::ai

// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class RemainsFireBattleStepSelector : public ksys::act::ai::Ai {
  public:
    bool reenter_(ksys::act::ai::ActionBase* other);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;

  protected:
    be<u32> mField20{};
    be<u32> mField24{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsFireBattleStepSelector, mField20, 0x20);
        BOTW_CHECK_OFFSET(RemainsFireBattleStepSelector, mField24, 0x24);
    }
};
BOTW_CHECK_SIZE(RemainsFireBattleStepSelector, 0x28);

} // namespace uking::ai

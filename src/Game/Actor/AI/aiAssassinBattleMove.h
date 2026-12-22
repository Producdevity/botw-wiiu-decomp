// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class AssassinBattleMove : public ksys::act::ai::Ai {
  public:
    static void destroy(AssassinBattleMove* self, u32 flags);

    bool init_(sead::Heap* heap);
    void leave_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::ai

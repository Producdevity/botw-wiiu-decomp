// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class IceEnemyFeintBattle : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool isChangeable() const;

    void loadParams_();

  protected:
    u8 mStatePad[0x30]{};
};
BOTW_CHECK_SIZE(IceEnemyFeintBattle, 0x50);

} // namespace uking::ai

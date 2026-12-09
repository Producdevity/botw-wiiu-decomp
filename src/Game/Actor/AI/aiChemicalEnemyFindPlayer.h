// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ChemicalEnemyFindPlayer : public ksys::act::ai::Ai {
  public:
    void leave_();

    void loadParams_();

  protected:
    u8 mStatePad[0x100]{};
};
BOTW_CHECK_SIZE(ChemicalEnemyFindPlayer, 0x120);

} // namespace uking::ai

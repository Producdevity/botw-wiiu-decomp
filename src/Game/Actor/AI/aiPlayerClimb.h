// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PlayerClimb : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool tryContextAction();
    bool tryGrabLadder();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
};
BOTW_CHECK_SIZE(PlayerClimb, 0x24);

} // namespace uking::ai

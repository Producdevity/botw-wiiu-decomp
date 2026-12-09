// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "prim/seadSafeString.h"

namespace ksys::act {

struct ActorLinkConstDataAccess {
    be<u8> mUnknown0;
    BOTW_PAD(0x01, 3);
    gptr<void> mProc;
    be<u8> mUnknown8;
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(ActorLinkConstDataAccess, 0x0c);

} // namespace ksys::act

namespace uking::aoc {

class HardModeManager {
  public:
    static bool
    shouldApplyMasterModeDamageMultiplier(const ksys::act::ActorLinkConstDataAccess& accessor);
};

} // namespace uking::aoc

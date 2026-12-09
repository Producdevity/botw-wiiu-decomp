// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianRoam.h"

namespace uking::ai {

void GuardianRoam::loadParams_() {
    botw::abi::call<void>(0x02674a8cu, this); // base::loadParams_
    getStaticParam(&mMoveTime_s, "MoveTime");
    getStaticParam(&mMoveRadius_s, "MoveRadius");
}

BOTW_EXPORT(0x026a1160, &GuardianRoam::loadParams_);

} // namespace uking::ai

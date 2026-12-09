// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideChaseCommand.h"

namespace uking::action {

void HorseRideChaseCommand::loadParams_() {
    botw::abi::call<void>(0x0229ae48u, this); // base::loadParams_
    getStaticParam(&mChaseKeepDist_s, "ChaseKeepDist");
}

BOTW_EXPORT(0x022977e8, &HorseRideChaseCommand::loadParams_);

} // namespace uking::action

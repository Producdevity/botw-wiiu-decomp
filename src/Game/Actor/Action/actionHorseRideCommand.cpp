// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideCommand.h"

namespace uking::action {

void HorseRideCommand::loadParams_() {
    botw::abi::call<void>(0x0229a324u, this); // base::loadParams_
    getStaticParam(&mCommandTiming_s, "CommandTiming");
}

BOTW_EXPORT(0x02297e04, &HorseRideCommand::loadParams_);

} // namespace uking::action

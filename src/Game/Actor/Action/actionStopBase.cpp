// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStopBase.h"

namespace uking::action {

void StopBase::leave_() {}

BOTW_EXPORT(0x023fec98, &StopBase::leave_);

} // namespace uking::action

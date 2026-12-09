// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysRotDownGr.h"

namespace uking::action {

void ForkAlwaysRotDownGr::loadParams_() { getStaticParam(&mGroundRotAngle_s, "GroundRotAngle"); }

BOTW_EXPORT(0x021e60ac, &ForkAlwaysRotDownGr::loadParams_);

} // namespace uking::action

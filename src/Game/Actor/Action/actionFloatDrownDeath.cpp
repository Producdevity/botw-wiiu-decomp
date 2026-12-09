// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFloatDrownDeath.h"

namespace uking::action {

void FloatDrownDeath::loadParams_() {
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatSpeed_s, "FloatSpeed");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x021d45b4, &FloatDrownDeath::loadParams_);

} // namespace uking::action

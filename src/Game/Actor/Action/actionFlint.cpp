// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlint.h"

namespace uking::action {

void Flint::loadParams_() {
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mLife_s, "Life");
    getStaticParam(&mSetDelete_s, "SetDelete");
}

BOTW_EXPORT(0x021d3ecc, &Flint::loadParams_);

} // namespace uking::action

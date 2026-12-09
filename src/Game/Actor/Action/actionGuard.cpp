// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuard.h"

namespace uking::action {

void Guard::loadParams_() {
    botw::abi::call<void>(0x022c4d7cu, this); // uking::action::KnockBackHitImpactForce::loadParams_
    getStaticParam(&mRotSubsAngRate_s, "RotSubsAngRate");
}

BOTW_EXPORT(0x0226b3cc, &Guard::loadParams_);

} // namespace uking::action

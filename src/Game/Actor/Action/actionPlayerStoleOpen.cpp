// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerStoleOpen.h"

namespace uking::action {

void PlayerStoleOpen::loadParams_() {
    botw::abi::call<void>(0x02118ee8u, this); // base::loadParams_
    getStaticParam(&mEnlargeSpd_s, "EnlargeSpd");
}

BOTW_EXPORT(0x0235e9b8, &PlayerStoleOpen::loadParams_);

} // namespace uking::action

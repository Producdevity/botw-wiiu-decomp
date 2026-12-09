// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossShootArrowRain.h"

namespace uking::action {

void SiteBossShootArrowRain::loadParams_() {
    botw::abi::call<void>(0x023d4dc4u,
                          this); // uking::action::SiteBossShootNormalArrow::loadParams_
    getStaticParam(&mArrowType_s, "ArrowType");
}

BOTW_EXPORT(0x023d26d4, &SiteBossShootArrowRain::loadParams_);

} // namespace uking::action

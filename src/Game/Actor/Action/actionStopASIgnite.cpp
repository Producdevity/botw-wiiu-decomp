// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStopASIgnite.h"

namespace uking::action {

void StopASIgnite::loadParams_() {
    botw::abi::call<void>(0x02344994u, this); // base::loadParams_
    getStaticParam(&mIgniteSpeed_s, "IgniteSpeed");
    getStaticParam(&mIgniteOffset_s, "IgniteOffset");
    getStaticParam(&mIgniteVelocityDir_s, "IgniteVelocityDir");
    getStaticParam(&mIgniteRotate_s, "IgniteRotate");
    getStaticParam(&mIgniteRotSpeed_s, "IgniteRotSpeed");
    getDynamicParam(&mIgniteHandle_d, "IgniteHandle");
    getAITreeVariable(&mGeneratedActorLink_a, "GeneratedActorLink");
}

BOTW_EXPORT(0x023fd988, &StopASIgnite::loadParams_);

} // namespace uking::action

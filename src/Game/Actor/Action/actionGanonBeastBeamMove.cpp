// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonBeastBeamMove.h"

namespace uking::action {

void GanonBeastBeamMove::loadParams_() {
    botw::abi::call<void>(0x023ba6f0u, this); // uking::action::SimpleLineBeam::loadParams_
    getStaticParam(&mRestDistTime_s, "RestDistTime");
    getStaticParam(&mRestDistTimeAdd_s, "RestDistTimeAdd");
    getStaticParam(&mRestNumMax_s, "RestNumMax");
    getStaticParam(&mRestDistLimit_s, "RestDistLimit");
    getStaticParam(&mRestDistMinLimit_s, "RestDistMinLimit");
    getStaticParam(&mRestDistInterval_s, "RestDistInterval");
    getStaticParam(&mRestActor_s, "RestActor");
}

BOTW_EXPORT(0x0223e184, &GanonBeastBeamMove::loadParams_);

} // namespace uking::action

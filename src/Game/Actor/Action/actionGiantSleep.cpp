// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantSleep.h"

namespace uking::action {

void GiantSleep::loadParams_() {
    botw::abi::call<void>(0x023e7dacu, this); // base::loadParams_
    getStaticParam(&mRidableRigidBodyName_s, "RidableRigidBodyName");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0225fcc4, &GiantSleep::loadParams_);

} // namespace uking::action

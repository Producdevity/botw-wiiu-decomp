// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHideShootArrow.h"

namespace uking::action {

void HideShootArrow::loadParams_() {
    botw::abi::call<void>(0x023af8bcu, this); // base::loadParams_
    getStaticParam(&mShootStartASName_s, "ShootStartASName");
    getStaticParam(&mShootASName_s, "ShootASName");
    getStaticParam(&mShootEndASName_s, "ShootEndASName");
    getStaticParam(&mLoopTime_s, "LoopTime");
}

BOTW_EXPORT(0x0227b85c, &HideShootArrow::loadParams_);

} // namespace uking::action

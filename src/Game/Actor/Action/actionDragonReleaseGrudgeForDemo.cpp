// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonReleaseGrudgeForDemo.h"

namespace uking::action {

void DragonReleaseGrudgeForDemo::loadParams_() {
    botw::abi::call<void>(0x0216ec64u, this); // base::loadParams_
    getStaticParam(&mReleaseTime_s, "ReleaseTime");
    getStaticParam(&mHeadTransSmoothStartFrame_s, "HeadTransSmoothStartFrame");
    getStaticParam(&mHeadTransSmoothEndFrame_s, "HeadTransSmoothEndFrame");
    getStaticParam(&mHeadTransSmoothRate_s, "HeadTransSmoothRate");
    getStaticParam(&mHeadTransSmoothSklRootRate_s, "HeadTransSmoothSklRootRate");
}

BOTW_EXPORT(0x0216f550, &DragonReleaseGrudgeForDemo::loadParams_);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWindControl.h"

namespace uking::action {

void WindControl::loadParams_() {
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mMaxRadSpeed_s, "MaxRadSpeed");
    getStaticParam(&mRadAccel_s, "RadAccel");
    getStaticParam(&mTemperature_s, "Temperature");
    getStaticParam(&mUseEnvTemperature_s, "UseEnvTemperature");
    getStaticParam(&mIsModelControlOnly_s, "IsModelControlOnly");
    getStaticParam(&mTargetNodeName_s, "TargetNodeName");
}

BOTW_EXPORT(0x0246893c, &WindControl::loadParams_);

} // namespace uking::action

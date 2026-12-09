// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGrabAndShoot.h"

namespace uking::action {

void GrabAndShoot::loadParams_() {
    getStaticParam(&mGrabIdx_s, "GrabIdx");
    getStaticParam(&mShootSpeed_s, "ShootSpeed");
    getStaticParam(&mShootAng_s, "ShootAng");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mBlurMax_s, "BlurMax");
}

BOTW_EXPORT(0x02267f4c, &GrabAndShoot::loadParams_);

} // namespace uking::action

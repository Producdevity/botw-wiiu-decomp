// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardBreak.h"

namespace uking::action {

void GuardBreak::loadParams_() {
    getStaticParam(&mKnockBackTime_s, "KnockBackTime");
    getStaticParam(&mDropIdx_s, "DropIdx");
    getStaticParam(&mHitImpactForce_s, "HitImpactForce");
    getStaticParam(&mVelReduce_s, "VelReduce");
    getStaticParam(&mWeaponVel_s, "WeaponVel");
    getStaticParam(&mWeaponVelY_s, "WeaponVelY");
}

BOTW_EXPORT(0x0226c240, &GuardBreak::loadParams_);

} // namespace uking::action

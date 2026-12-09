// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSetJustAvoid.h"

namespace uking::action {

void ForkSetJustAvoid::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mJustAvoidAngleL_s, "JustAvoidAngleL");
    getStaticParam(&mJustAvoidAngleR_s, "JustAvoidAngleR");
    getStaticParam(&mJustAvoidDistFar_s, "JustAvoidDistFar");
    getStaticParam(&mJustAvoidDistNear_s, "JustAvoidDistNear");
    getStaticParam(&mIsAddRangeToFar_s, "IsAddRangeToFar");
    getStaticParam(&mIsAddRangeToNear_s, "IsAddRangeToNear");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mSeqBank_s, "SeqBank");
}

BOTW_EXPORT(0x0221e060, &ForkSetJustAvoid::loadParams_);

} // namespace uking::action

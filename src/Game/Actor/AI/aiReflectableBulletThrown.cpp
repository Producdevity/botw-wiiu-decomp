// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiReflectableBulletThrown.h"

namespace uking::ai {

void ReflectableBulletThrown::loadParams_() {
    botw::abi::call<void>(0x02857f58u, this); // uking::ai::ReflectableThrown::loadParams_
    getDynamicParam(&mPower_d, "Power");
    getDynamicParam(&mIsShootByPlayer_d, "IsShootByPlayer");
    getDynamicParam(&mTargetDir_d, "TargetDir");
    getStaticParam(&mReclectSpd_s, "ReclectSpd");
}

BOTW_EXPORT(0x028550c0, &ReflectableBulletThrown::loadParams_);

} // namespace uking::ai

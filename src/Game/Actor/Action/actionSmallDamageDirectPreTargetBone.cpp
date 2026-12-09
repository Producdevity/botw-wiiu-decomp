// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSmallDamageDirectPreTargetBone.h"

namespace uking::action {

void SmallDamageDirectPreTargetBone::loadParams_() {
    botw::abi::call<void>(0x022c4d7cu, this); // uking::action::KnockBackHitImpactForce::loadParams_
    getStaticParam(&mPreTargetBone_s, "PreTargetBone");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mIsSetHitPosSelecter_s, "IsSetHitPosSelecter");
}

BOTW_EXPORT(0x023eca08, &SmallDamageDirectPreTargetBone::loadParams_);

} // namespace uking::action

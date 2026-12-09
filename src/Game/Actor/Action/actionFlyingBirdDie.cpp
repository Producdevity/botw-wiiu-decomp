// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingBirdDie.h"

namespace uking::action {

void FlyingBirdDie::loadParams_() {
    botw::abi::call<void>(0x021d5a2cu, this); // uking::action::FlyingActorDamageBase::loadParams_
    getStaticParam(&mEnableHitGroundCheckTimer_s, "EnableHitGroundCheckTimer");
    getStaticParam(&mIsChangeStateFallOnce_s, "IsChangeStateFallOnce");
}

BOTW_EXPORT(0x021d672c, &FlyingBirdDie::loadParams_);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArrowShootMoveForLargeObject.h"

namespace uking::action {

void ArrowShootMoveForLargeObject::loadParams_() {
    botw::abi::call<void>(0x020e29acu, this); // uking::action::ArrowShootMove::loadParams_
    getStaticParam(&mRayCastDist_s, "RayCastDist");
    getStaticParam(&mCallSEKeyAtStick_s, "CallSEKeyAtStick");
    getDynamicParam(&mIsReInitShoot_d, "IsReInitShoot");
}

BOTW_EXPORT(0x020e84e8, &ArrowShootMoveForLargeObject::loadParams_);

} // namespace uking::action

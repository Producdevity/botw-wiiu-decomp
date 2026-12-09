// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerRideJump.h"

namespace uking::action {

void PlayerRideJump::loadParams_() {
    getStaticParam(&mRideOffsetPosY_s, "RideOffsetPosY");
    getStaticParam(&mRideOffsetPosXZ_s, "RideOffsetPosXZ");
    getStaticParam(&mRideJumpTime_s, "RideJumpTime");
}

bool PlayerRideJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffecu, 0x1049108cu, 0x101d6d60u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d6d50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d6d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d6d20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d6d10u>>(type);
}

bool PlayerRideJump::isChangeable() const { return false; }

BOTW_EXPORT(0x02cc9a34, &PlayerRideJump::loadParams_);

BOTW_EXPORT(0x02cc9d8c, &PlayerRideJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cc9ecc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cc9f20, &PlayerRideJump::isChangeable);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShootingStarBrightTower.h"

namespace uking::action {

bool ShootingStarBrightTower::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a5e8u, 0x1048a5e4u, 0x1009dc80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009dc70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009dc60u>>(type);
}

bool ShootingStarBrightTower::init_(sead::Heap* heap) { return true; }

void ShootingStarBrightTower::loadParams_() {
    getStaticParam(&mDisappearDistance_s, "DisappearDistance");
    getDynamicParam(&mHitGroundAngle_d, "HitGroundAngle");
}

BOTW_EXPORT(0x023b1c68, &ShootingStarBrightTower::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b0f18, &ShootingStarBrightTower::init_);
BOTW_EXPORT(0x023b17fc, &ShootingStarBrightTower::loadParams_);

} // namespace uking::action

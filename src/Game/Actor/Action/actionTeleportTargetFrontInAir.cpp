// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTeleportTargetFrontInAir.h"

namespace uking::action {

bool TeleportTargetFrontInAir::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048abe0u, 0x1048abdcu, 0x100b0d04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b0cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b0ce4u>>(type);
}

bool TeleportTargetFrontInAir::init_(sead::Heap* heap) { return true; }

void TeleportTargetFrontInAir::loadParams_() {
    getStaticParam(&mDistMin_s, "DistMin");
    getStaticParam(&mDistMax_s, "DistMax");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getStaticParam(&mTerritoryArea_s, "TerritoryArea");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
}

BOTW_EXPORT(0x02423d8c, &TeleportTargetFrontInAir::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02422f74, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02422fc8, &TeleportTargetFrontInAir::init_);
BOTW_EXPORT(0x02423b84, &TeleportTargetFrontInAir::loadParams_);

} // namespace uking::action

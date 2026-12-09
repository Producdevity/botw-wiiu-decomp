// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackseatKorokLight.h"

namespace uking::action {

bool BackseatKorokLight::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104877fcu, 0x10487800u, 0x1001fac8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001fab8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001faa8u>>(type);
}

void BackseatKorokLight::leave_() {}

void BackseatKorokLight::loadParams_() {
    getStaticParam(&mAppearDist_s, "AppearDist");
    getStaticParam(&mDisappearDist_s, "DisappearDist");
    getStaticParam(&mGroundWaitASName_s, "GroundWaitASName");
    getStaticParam(&mGroundAppearASName_s, "GroundAppearASName");
    getStaticParam(&mGroundDisappearASName_s, "GroundDisappearASName");
    getStaticParam(&mFlyWaitASName_s, "FlyWaitASName");
    getStaticParam(&mFlyAppearASName_s, "FlyAppearASName");
    getStaticParam(&mFlyDisappearASName_s, "FlyDisappearASName");
    getMapUnitParam(&mPlacementType_m, "PlacementType");
}

BOTW_EXPORT(0x020f9a04, &BackseatKorokLight::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020f8b34, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020f97b8, &BackseatKorokLight::leave_);
BOTW_EXPORT(0x020f97bc, &BackseatKorokLight::loadParams_);

} // namespace uking::action

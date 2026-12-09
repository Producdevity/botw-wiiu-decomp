// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMetalObjectBuried.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool MetalObjectBuried::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc4cu, 0x1048cc48u, 0x101276e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101276d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101276c8u>>(type);
}

bool MetalObjectBuried::init_(sead::Heap*) {
    fieldAt<u8>(this, 0x3Eu) = 0;
    return true;
}

void MetalObjectBuried::leave_() {}

void MetalObjectBuried::loadParams_() {
    getStaticParam(&mPullOutSpeed_s, "PullOutSpeed");
    getStaticParam(&mCheckGroundRadiusScale_s, "CheckGroundRadiusScale");
    getStaticParam(&mIsIgnoreResistanceArea_s, "IsIgnoreResistanceArea");
    getStaticParam(&mIsCheckGrabYPosFix_s, "IsCheckGrabYPosFix");
    getStaticParam(&mIsCheckSelfY_s, "IsCheckSelfY");
    getMapUnitParam(&mIsInGround_m, "IsInGround");
    getMapUnitParam(&mEnableRevival_m, "EnableRevival");
}

BOTW_EXPORT(0x02763a00, &MetalObjectBuried::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02762748, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0276279c, &MetalObjectBuried::init_);
BOTW_EXPORT(0x0276373c, &MetalObjectBuried::leave_);
BOTW_EXPORT(0x02763740, &MetalObjectBuried::loadParams_);
} // namespace uking::ai

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkCatchWeapon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkCatchWeapon::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mIsNoGrabSuccess_s, "IsNoGrabSuccess");
}

bool ForkCatchWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889c0u, 0x104889c4u, 0x1004fa94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004fa84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004fa74u>>(type);
}

BOTW_EXPORT(0x021f8c5c, &constructAction<ForkCatchWeapon, 0x1004fb18u>);
BOTW_EXPORT(0x021f8ce8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021f8f1c, &ForkCatchWeapon::loadParams_);
BOTW_EXPORT(0x021f9544, &ForkCatchWeapon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

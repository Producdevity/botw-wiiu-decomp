// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkToggleWeaponXLinkSleep.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkToggleWeaponXLinkSleep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486fc0u, 0x10486fc4u, 0x1000e650u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000e640u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000e630u>>(type);
}

void ForkToggleWeaponXLinkSleep::loadParams_() { getStaticParam(&mToggle_s, "Toggle"); }

BOTW_EXPORT(0x0207e4b8, &ForkToggleWeaponXLinkSleep::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0207df50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0207e1a0, &ForkToggleWeaponXLinkSleep::loadParams_);

BOTW_EXPORT(0x0207dee4, &constructAction<ForkToggleWeaponXLinkSleep, 0x1000e6bcu>);

} // namespace uking::action

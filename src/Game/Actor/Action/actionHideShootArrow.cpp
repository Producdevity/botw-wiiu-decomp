// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHideShootArrow.h"

namespace uking::action {

void HideShootArrow::loadParams_() {
    botw::abi::call<void>(0x023af8bcu, this); // base::loadParams_
    getStaticParam(&mShootStartASName_s, "ShootStartASName");
    getStaticParam(&mShootASName_s, "ShootASName");
    getStaticParam(&mShootEndASName_s, "ShootEndASName");
    getStaticParam(&mLoopTime_s, "LoopTime");
}

void HideShootArrow::leave_() {}

bool HideShootArrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104893d0u, 0x104893d4u, 0x1006ae10u>,
        sead::RuntimeTypeInfo::TypeNode<0x104872b4u, 0x104872b8u, 0x1006ae00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006adf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006ade0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006add0u>>(type);
}

BOTW_EXPORT(0x0227b85c, &HideShootArrow::loadParams_);

BOTW_EXPORT(0x0227b858, &HideShootArrow::leave_);
BOTW_EXPORT(0x0227ba10, &HideShootArrow::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

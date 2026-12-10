// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDisappearNumTargets.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DisappearNumTargets::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f20u, 0x10487f24u, 0x10032bf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10032be8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10032bd8u>>(type);
}

bool DisappearNumTargets::oneShot_() {
    botw::abi::call<void>(0x0307757cu, this);
    return true;
}

BOTW_EXPORT(0x021634bc, &DisappearNumTargets::oneShot_);
BOTW_EXPORT(0x02163404, &constructAction<DisappearNumTargets, 0x10032c1cu>);
BOTW_EXPORT(0x02163468, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021637a4, &DisappearNumTargets::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

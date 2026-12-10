// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventRecoverPlayerLife.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventRecoverPlayerLife::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104884a4u, 0x104884a8u, 0x10041500u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100414f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100414e0u>>(type);
}

bool EventRecoverPlayerLife::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x10463f38u);
    if (gval_1 == nullptr) {
        return true;
    }
    botw::abi::call<void>(0x02d49d38u, gval_1);
    return true;
}

BOTW_EXPORT(0x021b7cc0, &EventRecoverPlayerLife::oneShot_);
BOTW_EXPORT(0x021b7c08, &constructAction<EventRecoverPlayerLife, 0x10041518u>);
BOTW_EXPORT(0x021b7c6c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b7de4, &EventRecoverPlayerLife::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

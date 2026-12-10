// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventRecoverPlayerEnergy.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventRecoverPlayerEnergy::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048849cu, 0x104884a0u, 0x100413c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100413b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100413a8u>>(type);
}

bool EventRecoverPlayerEnergy::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x10463f38u);
    if (gval_1 == nullptr) {
        return true;
    }
    botw::abi::call<void>(0x02d49ebcu, gval_1);
    return true;
}

BOTW_EXPORT(0x021b7a28, &EventRecoverPlayerEnergy::oneShot_);
BOTW_EXPORT(0x021b7970, &constructAction<EventRecoverPlayerEnergy, 0x100413e0u>);
BOTW_EXPORT(0x021b79d4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b7b4c, &EventRecoverPlayerEnergy::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHingeMagneFixedRigid.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HingeMagneFixedRigid::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486fccu, 0x10486fd0u, 0x1000e7fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486f44u, 0x10486f48u, 0x1000e7ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486f38u, 0x10486f3cu, 0x1000e7dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000e7ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000e7bcu>>(type);
}

BOTW_EXPORT(0x0207e5d8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0207aa20u>);
BOTW_EXPORT(0x0207ea58, &HingeMagneFixedRigid::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0207e574,
            &constructActionWithPad<HingeMagneFixedRigid, 0x1000e830u, 0x0207a9bcu, 0x2cu>);

} // namespace uking::action

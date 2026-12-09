// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventOpenGetWeaponDemo.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventOpenGetWeaponDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883f4u, 0x104883f8u, 0x1003f47cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104883ecu, 0x104883f0u, 0x1003f46cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003f45cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003f44cu>>(type);
}

BOTW_EXPORT(0x021ac4f4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021aba50u>);
BOTW_EXPORT(0x021ac8c0, &EventOpenGetWeaponDemo::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021ac490,
            &constructActionWithPad<EventOpenGetWeaponDemo, 0x1003f4d0u, 0x021ab9dcu, 0x8u>);

} // namespace uking::action

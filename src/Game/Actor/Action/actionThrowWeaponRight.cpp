// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionThrowWeaponRight.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ThrowWeaponRight::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ac8cu, 0x1048ac90u, 0x100b2498u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ac78u, 0x1048ac74u, 0x100b2488u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100b2478u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b2468u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b2458u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b2448u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b2438u>>(type);
}

BOTW_EXPORT(0x0242a258, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0242859cu>);
BOTW_EXPORT(0x0242a3b8, &ThrowWeaponRight::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0242a1f4, &constructActionWithPad<ThrowWeaponRight, 0x100b24b8u, 0x024284ecu, 0x34u>);

} // namespace uking::action

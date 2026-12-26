// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSmallDamageDirectPreTargetBack.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SmallDamageDirectPreTargetBack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a880u, 0x1048a884u, 0x100a7768u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a878u, 0x1048a87cu, 0x100a7758u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a868u, 0x1048a86cu, 0x100a7748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487528u, 0x1048752cu, 0x100a7738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x100a7728u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a7718u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a7708u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a76f8u>>(type);
}

bool SmallDamageDirectPreTargetBack::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x023ec6dc, &SmallDamageDirectPreTargetBack::isFinished);
BOTW_EXPORT(0x023ec520, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023ec9acu>);
BOTW_EXPORT(0x023ec6e8, &SmallDamageDirectPreTargetBack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x023ec4bc,
    &constructActionWithPad<SmallDamageDirectPreTargetBack, 0x100a7780u, 0x023ec8ecu, 0x5cu>);

} // namespace uking::action

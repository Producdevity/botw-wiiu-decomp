// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterFreeFallDie.h"

namespace uking::action {

bool FlyingCharacterFreeFallDie::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104886c4u, 0x104886c8u, 0x100482ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488680u, 0x1048867cu, 0x100482bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100482acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004829cu>>(type);
}

BOTW_EXPORT(0x021d8a94, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d81a8u>);
BOTW_EXPORT(0x021d8f7c, &FlyingCharacterFreeFallDie::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimTurn.h"

namespace uking::action {

bool SwimTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aaf4u, 0x1048aaf8u, 0x100add84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aaecu, 0x1048aaf0u, 0x100add74u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aad8u, 0x1048aad4u, 0x100add64u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100add54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100add44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100add34u>>(type);
}

BOTW_EXPORT(0x02413b1c, &SwimTurn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02413c9c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02413d78u>);

} // namespace uking::action

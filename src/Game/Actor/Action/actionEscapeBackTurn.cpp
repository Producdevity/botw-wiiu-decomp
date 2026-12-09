// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEscapeBackTurn.h"

namespace uking::action {

bool EscapeBackTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488298u, 0x10488294u, 0x1003b8f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1003b8e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003b8d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003b8c0u>>(type);
}

BOTW_EXPORT(0x02197098, &EscapeBackTurn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02197194, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

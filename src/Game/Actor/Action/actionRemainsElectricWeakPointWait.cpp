// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsElectricWeakPointWait.h"

namespace uking::action {

bool RemainsElectricWeakPointWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a238u, 0x1048a23cu, 0x10092c88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10092b70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10092b60u>>(type);
}

BOTW_EXPORT(0x0237774c, &RemainsElectricWeakPointWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

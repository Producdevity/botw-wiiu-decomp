// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkOctarockEnterReloadWig.h"

namespace uking::action {

bool ForkOctarockEnterReloadWig::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488cd0u, 0x10488cd4u, 0x10057798u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10057778u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10057768u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10057758u>>(type);
}

BOTW_EXPORT(0x02219374, &ForkOctarockEnterReloadWig::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

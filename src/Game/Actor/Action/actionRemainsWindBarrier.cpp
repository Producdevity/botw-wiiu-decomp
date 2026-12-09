// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWindBarrier.h"

namespace uking::action {

bool RemainsWindBarrier::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2b0u, 0x1048a2b4u, 0x10094588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10094578u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10094568u>>(type);
}

BOTW_EXPORT(0x0238375c, &RemainsWindBarrier::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

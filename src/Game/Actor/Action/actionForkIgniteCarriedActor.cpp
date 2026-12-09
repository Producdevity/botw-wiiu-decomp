// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkIgniteCarriedActor.h"

namespace uking::action {

bool ForkIgniteCarriedActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488bb0u, 0x10488bb4u, 0x10054c0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10054bfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10054becu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10054bdcu>>(type);
}

BOTW_EXPORT(0x0220eb6c, &ForkIgniteCarriedActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

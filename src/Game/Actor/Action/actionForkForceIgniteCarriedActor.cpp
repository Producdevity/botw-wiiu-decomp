// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkForceIgniteCarriedActor.h"

namespace uking::action {

bool ForkForceIgniteCarriedActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488accu, 0x10488ad0u, 0x10052ad0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10052ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10052ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10052aa0u>>(type);
}

BOTW_EXPORT(0x022063dc, &ForkForceIgniteCarriedActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

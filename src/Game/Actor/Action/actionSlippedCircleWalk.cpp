// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSlippedCircleWalk.h"

namespace uking::action {

bool SlippedCircleWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a850u, 0x1048a854u, 0x100a6f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a84cu, 0x1048a848u, 0x100a6f30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a6f20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a6f10u>>(type);
}

BOTW_EXPORT(0x023ea4ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023e9364u>);
BOTW_EXPORT(0x023ea660, &SlippedCircleWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSlippedWalk.h"

namespace uking::action {

bool SlippedWalk::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a860u, 0x1048a864u, 0x100a727cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a85cu, 0x1048a858u, 0x100a726cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a725cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a724cu>>(type);
}

BOTW_EXPORT(0x023eb9d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023ea85cu>);
BOTW_EXPORT(0x023ebb88, &SlippedWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStartHeartDemo.h"

namespace uking::action {

bool StartHeartDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a948u, 0x1048a94cu, 0x100a8e7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a8e6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a8e5cu>>(type);
}

BOTW_EXPORT(0x023f7ea0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f8268, &StartHeartDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

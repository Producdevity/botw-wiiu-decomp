// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFollowIgniteToSelfPos.h"

namespace uking::action {

bool FollowIgniteToSelfPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488714u, 0x10488718u, 0x100492c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486f4cu, 0x10486f50u, 0x100492b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100492a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10049298u>>(type);
}

BOTW_EXPORT(0x021dcaf0, &FollowIgniteToSelfPos::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

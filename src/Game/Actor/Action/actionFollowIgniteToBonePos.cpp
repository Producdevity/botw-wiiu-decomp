// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFollowIgniteToBonePos.h"

namespace uking::action {

bool FollowIgniteToBonePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f54u, 0x10486f58u, 0x1000dcfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486f4cu, 0x10486f50u, 0x1000dcecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000dcdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000dcccu>>(type);
}

BOTW_EXPORT(0x0207b7c8, &FollowIgniteToBonePos::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSubAnmSmallDamage.h"

namespace uking::action {

bool SubAnmSmallDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa00u, 0x1048aa04u, 0x100ab22cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a868u, 0x1048a86cu, 0x100ab21cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487528u, 0x1048752cu, 0x100ab20cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x100ab1fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100ab1ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ab1dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ab1ccu>>(type);
}

BOTW_EXPORT(0x02404b5c, &SubAnmSmallDamage::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

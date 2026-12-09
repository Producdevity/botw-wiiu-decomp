// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysHoverTurn.h"

namespace uking::action {

bool ForkAlwaysHoverTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048880cu, 0x10488810u, 0x1004b758u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488804u, 0x10488808u, 0x1004b748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e58u, 0x10487e5cu, 0x1004b738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004b728u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004b718u>>(type);
}

BOTW_EXPORT(0x021e5528, &ForkAlwaysHoverTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

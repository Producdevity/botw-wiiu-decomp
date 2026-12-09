// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseSaddleDefaultAction.h"

namespace uking::action {

bool HorseSaddleDefaultAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fde8u, 0x10492cfcu, 0x102a8de8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8db8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8da8u>>(type);
}

BOTW_EXPORT(0x032d0314, &HorseSaddleDefaultAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

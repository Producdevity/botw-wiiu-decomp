// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseReinsDefaultAction.h"

namespace uking::action {

bool HorseReinsDefaultAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fde0u, 0x10492cf4u, 0x102a89a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8960u>>(type);
}

BOTW_EXPORT(0x032ce548, &HorseReinsDefaultAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

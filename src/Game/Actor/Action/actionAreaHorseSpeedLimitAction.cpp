// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaHorseSpeedLimitAction.h"

namespace uking::action {

bool AreaHorseSpeedLimitAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fbc8u, 0x10492970u, 0x1029e9ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1029e9bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029e9acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029e99cu>>(type);
}

BOTW_EXPORT(0x0327f490, &AreaHorseSpeedLimitAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

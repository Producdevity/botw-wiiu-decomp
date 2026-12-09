// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArmorBindAction.h"

namespace uking::action {

bool ArmorBindAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fbc0u, 0x104928f8u, 0x10299690u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10299670u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10299660u>>(type);
}

BOTW_EXPORT(0x0325fe4c, &ArmorBindAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

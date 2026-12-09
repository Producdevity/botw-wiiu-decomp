// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseManeGrabbedAction.h"

namespace uking::action {

bool HorseManeGrabbedAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdd4u, 0x10492ce4u, 0x102a8034u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a7ff4u>>(type);
}

BOTW_EXPORT(0x032c9cd8, &HorseManeGrabbedAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

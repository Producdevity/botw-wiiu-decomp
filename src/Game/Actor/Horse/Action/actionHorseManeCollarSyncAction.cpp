// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseManeCollarSyncAction.h"

namespace uking::action {

bool HorseManeCollarSyncAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdd0u, 0x10492ce0u, 0x102a7ea4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a7e94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a7e84u>>(type);
}

BOTW_EXPORT(0x032c8ad4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032c9324, &HorseManeCollarSyncAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

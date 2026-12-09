// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNavMeshConnectAction.h"

namespace uking::action {

bool NavMeshConnectAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe30u, 0x10492928u, 0x1029b108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029b0f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029b0e8u>>(type);
}

BOTW_EXPORT(0x0326a7bc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0326ab30, &NavMeshConnectAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

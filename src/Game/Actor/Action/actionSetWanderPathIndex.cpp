// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetWanderPathIndex.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetWanderPathIndex::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a58cu, 0x1048a590u, 0x1009cd50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009cd40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009cd30u>>(type);
}

BOTW_EXPORT(0x023abb94, &constructAction<SetWanderPathIndex, 0x1009cd9cu>);
BOTW_EXPORT(0x023abbf8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023abe04, &SetWanderPathIndex::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

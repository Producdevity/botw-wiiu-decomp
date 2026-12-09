// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetRetryDataAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetRetryDataAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a55cu, 0x1048a560u, 0x1009c4f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009c4e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009c4d4u>>(type);
}

BOTW_EXPORT(0x023a95b0, &constructAction<SetRetryDataAction, 0x1009c528u>);
BOTW_EXPORT(0x023a9614, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a9a5c, &SetRetryDataAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

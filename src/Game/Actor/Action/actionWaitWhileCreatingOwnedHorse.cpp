// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitWhileCreatingOwnedHorse.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WaitWhileCreatingOwnedHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae6cu, 0x1048ae70u, 0x100b8510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b8500u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b84f0u>>(type);
}

BOTW_EXPORT(0x0244b974, &constructAction<WaitWhileCreatingOwnedHorse, 0x100b8528u>);
BOTW_EXPORT(0x0244b9d8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0244bba0, &WaitWhileCreatingOwnedHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

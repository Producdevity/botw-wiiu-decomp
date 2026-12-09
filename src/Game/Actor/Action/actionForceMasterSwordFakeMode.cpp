// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceMasterSwordFakeMode.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForceMasterSwordFakeMode::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488764u, 0x10488768u, 0x10049d58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10049d48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10049d38u>>(type);
}

BOTW_EXPORT(0x021dec78, &constructAction<ForceMasterSwordFakeMode, 0x10049d70u>);
BOTW_EXPORT(0x021decdc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021dee40, &ForceMasterSwordFakeMode::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

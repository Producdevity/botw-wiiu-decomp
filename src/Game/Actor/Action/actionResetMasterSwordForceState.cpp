// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionResetMasterSwordForceState.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ResetMasterSwordForceState::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a318u, 0x1048a31cu, 0x10095904u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100958f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100958e4u>>(type);
}

BOTW_EXPORT(0x02387fc4, &constructAction<ResetMasterSwordForceState, 0x1009591cu>);
BOTW_EXPORT(0x02388028, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0238818c, &ResetMasterSwordForceState::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

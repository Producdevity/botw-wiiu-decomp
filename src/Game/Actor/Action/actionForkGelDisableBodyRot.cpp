// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGelDisableBodyRot.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkGelDisableBodyRot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b58u, 0x10488b5cu, 0x10054030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10054020u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10054010u>>(type);
}

BOTW_EXPORT(0x0220c5c4, &constructAction<ForkGelDisableBodyRot, 0x100540a4u>);
BOTW_EXPORT(0x0220c628, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0220ca78, &ForkGelDisableBodyRot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

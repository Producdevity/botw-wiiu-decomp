// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDoorPushOpen.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerDoorPushOpen::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fee8u, 0x10490f8cu, 0x101cdb88u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cdb78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cdb68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cdb58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cdb48u>>(type);
}

BOTW_EXPORT(0x02c88a6c, &PlayerDoorPushOpen::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c88bac, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c871cc,
            &constructActionWithPad<PlayerDoorPushOpen, 0x101cdc48u, 0x02c6430cu, 0x4u>);

} // namespace uking::action

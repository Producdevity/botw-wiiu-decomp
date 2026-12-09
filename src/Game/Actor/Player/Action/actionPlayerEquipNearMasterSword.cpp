// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerEquipNearMasterSword.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerEquipNearMasterSword::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fefcu, 0x10490f9cu, 0x101ce4d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ce4c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ce4b8u>>(type);
}

BOTW_EXPORT(0x02c8b14c, &constructAction<PlayerEquipNearMasterSword, 0x101ce58cu>);
BOTW_EXPORT(0x02c8b1b0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c8b704, &PlayerEquipNearMasterSword::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

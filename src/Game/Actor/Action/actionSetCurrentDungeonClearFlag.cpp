// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetCurrentDungeonClearFlag.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetCurrentDungeonClearFlag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a494u, 0x1048a498u, 0x1009a2bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009a2acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009a29cu>>(type);
}

BOTW_EXPORT(0x023a0f8c, &constructAction<SetCurrentDungeonClearFlag, 0x1009a2d4u>);
BOTW_EXPORT(0x023a0ff0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a1148, &SetCurrentDungeonClearFlag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

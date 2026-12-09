// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetEnterDungeonFlag.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetEnterDungeonFlag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4b4u, 0x1048a4b8u, 0x1009a7e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009a7d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009a7c4u>>(type);
}

BOTW_EXPORT(0x023a2614, &constructAction<SetEnterDungeonFlag, 0x1009a804u>);
BOTW_EXPORT(0x023a2678, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a2810, &SetEnterDungeonFlag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

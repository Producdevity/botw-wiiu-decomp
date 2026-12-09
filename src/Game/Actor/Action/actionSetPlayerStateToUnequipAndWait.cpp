// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetPlayerStateToUnequipAndWait.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetPlayerStateToUnequipAndWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a53cu, 0x1048a540u, 0x1009c044u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009c034u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009c024u>>(type);
}

BOTW_EXPORT(0x023a8810, &constructAction<SetPlayerStateToUnequipAndWait, 0x1009c068u>);
BOTW_EXPORT(0x023a8874, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a8bf8, &SetPlayerStateToUnequipAndWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

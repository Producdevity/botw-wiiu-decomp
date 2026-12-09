// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSendCatchWeaponMsgToPlayer.h"

namespace uking::action {

bool EventSendCatchWeaponMsgToPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104884bcu, 0x104884c0u, 0x100418f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100418e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100418d8u>>(type);
}

BOTW_EXPORT(0x021b9718, &EventSendCatchWeaponMsgToPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

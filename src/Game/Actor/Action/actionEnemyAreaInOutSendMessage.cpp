// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyAreaInOutSendMessage.h"

namespace uking::action {

bool EnemyAreaInOutSendMessage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488158u, 0x1048815cu, 0x100389e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487654u, 0x10487658u, 0x100389d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x100389c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100389b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100389a8u>>(type);
}

BOTW_EXPORT(0x02183708, &EnemyAreaInOutSendMessage::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

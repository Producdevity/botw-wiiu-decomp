// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerTurnInner.h"

namespace uking::action {

bool PlayerTurnInner::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490090u, 0x10491134u, 0x101db7a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101db790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101db780u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101db770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101db760u>>(type);
}

BOTW_EXPORT(0x02cec348, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02ced420, &PlayerTurnInner::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

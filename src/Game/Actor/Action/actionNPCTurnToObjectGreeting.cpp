// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTurnToObjectGreeting.h"

namespace uking::action {

bool NPCTurnToObjectGreeting::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ebcu, 0x10489ec0u, 0x10087e1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489eb8u, 0x10489eb4u, 0x10087e0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10087d84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10087d74u>>(type);
}

BOTW_EXPORT(0x02337b38, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02334c20u>);
BOTW_EXPORT(0x02339580, &NPCTurnToObjectGreeting::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

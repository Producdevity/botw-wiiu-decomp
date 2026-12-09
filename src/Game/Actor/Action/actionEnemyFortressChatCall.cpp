// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyFortressChatCall.h"

namespace uking::action {

bool EnemyFortressChatCall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488170u, 0x10488174u, 0x10038dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488168u, 0x1048816cu, 0x10038decu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10038db4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10038da4u>>(type);
}

BOTW_EXPORT(0x02185044, &EnemyFortressChatCall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

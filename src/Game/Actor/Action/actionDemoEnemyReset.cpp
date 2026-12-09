// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoEnemyReset.h"

namespace uking::action {

bool DemoEnemyReset::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e20u, 0x10487e24u, 0x1002ffb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002ffa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002ff98u>>(type);
}

BOTW_EXPORT(0x02156e84, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021573a4, &DemoEnemyReset::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

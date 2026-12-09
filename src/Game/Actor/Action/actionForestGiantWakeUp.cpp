// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForestGiantWakeUp.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForestGiantWakeUp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887a4u, 0x104887a8u, 0x1004a878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487364u, 0x10487368u, 0x1004a868u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x1004a858u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004a848u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004a838u>>(type);
}

BOTW_EXPORT(0x021e1bf8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357290u>);
BOTW_EXPORT(0x021e1e6c, &ForestGiantWakeUp::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021e1b94,
            &constructActionWithPad<ForestGiantWakeUp, 0x1004a8b0u, 0x0235722cu, 0x24u>);

} // namespace uking::action

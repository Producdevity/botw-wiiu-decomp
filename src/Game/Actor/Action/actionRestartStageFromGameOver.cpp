// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRestartStageFromGameOver.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool RestartStageFromGameOver::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a330u, 0x1048a334u, 0x10095cc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10095cb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10095ca4u>>(type);
}

BOTW_EXPORT(0x02388b24, &constructAction<RestartStageFromGameOver, 0x10095ce8u>);
BOTW_EXPORT(0x02388b88, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02388fac, &RestartStageFromGameOver::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

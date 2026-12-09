// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossJustGuard.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool LastBossJustGuard::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898e4u, 0x104898e8u, 0x1007795cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007794cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007793cu>>(type);
}

BOTW_EXPORT(0x022d28cc, &constructAction<LastBossJustGuard, 0x10077990u>);
BOTW_EXPORT(0x022d2930, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022d2cec, &LastBossJustGuard::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

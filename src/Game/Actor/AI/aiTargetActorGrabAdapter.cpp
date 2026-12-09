#include "Game/Actor/AI/aiTargetActorGrabAdapter.h"

namespace uking::ai {

bool TargetActorGrabAdapter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b4d0u, 0x1048b4d4u, 0x101647d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101647c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101647b8u>>(type);
}

bool TargetActorGrabAdapter::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool TargetActorGrabAdapter::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0291887c, (&constructAiZero<TargetActorGrabAdapter, kAiCtor, 0x10164844u>));
BOTW_EXPORT(0x029188e8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02919624, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02919660, &aiPostLeave);
BOTW_EXPORT(0x0291966c, &TargetActorGrabAdapter::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02919728, &TargetActorGrabAdapter::isFinished);
BOTW_EXPORT(0x0291978c, &TargetActorGrabAdapter::isFailed);

} // namespace uking::ai

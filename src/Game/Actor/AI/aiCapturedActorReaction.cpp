#include "Game/Actor/AI/aiCapturedActorReaction.h"

namespace uking::ai {

bool CapturedActorReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b724u, 0x1048b728u, 0x100d7cf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d7ce8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d7cd8u>>(type);
}

BOTW_EXPORT(0x02532f58, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02533610, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0253364c, &aiPostLeave);
BOTW_EXPORT(0x02533658, &CapturedActorReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

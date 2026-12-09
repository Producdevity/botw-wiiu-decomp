#include "Game/Actor/AI/aiHorseLoopTargetAndWaitAI.h"

namespace uking::ai {

bool HorseLoopTargetAndWaitAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901c4u, 0x10492d2cu, 0x102aa110u>,
        sead::RuntimeTypeInfo::TypeNode<0x104901c0u, 0x10492d28u, 0x102aa100u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102aa0f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102aa0e0u>>(type);
}

BOTW_EXPORT(0x032d8154, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x032d8c4c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032d8c88, &aiPostLeave);
BOTW_EXPORT(0x032d8c94, &HorseLoopTargetAndWaitAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

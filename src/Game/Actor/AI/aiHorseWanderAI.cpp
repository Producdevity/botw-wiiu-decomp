#include "Game/Actor/AI/aiHorseWanderAI.h"

namespace uking::ai {

bool HorseWanderAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901d4u, 0x10492d8cu, 0x102aa960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102aa950u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102aa940u>>(type);
}

BOTW_EXPORT(0x032dc3a8, (&constructAiZero<HorseWanderAI, kAiCtor, 0x102aa9f4u>));
BOTW_EXPORT(0x032dc40c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x032dc8fc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032dc938, &aiPostLeave);
BOTW_EXPORT(0x032dc944, &HorseWanderAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

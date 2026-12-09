#include "Game/Actor/AI/aiHorseNatureSelectAI.h"

namespace uking::ai {

bool HorseNatureSelectAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901c8u, 0x10492d74u, 0x102aa2f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102aa2e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102aa2d8u>>(type);
}

BOTW_EXPORT(0x032d8d98, (&constructAiZero<HorseNatureSelectAI, kAiCtor, 0x102aa3c0u>));
BOTW_EXPORT(0x032d8dfc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x032d948c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032d94c8, &aiPostLeave);
BOTW_EXPORT(0x032d94d4, &HorseNatureSelectAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

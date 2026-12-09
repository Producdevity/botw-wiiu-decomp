#include "Game/Actor/AI/aiWildHorseDefWanderAI.h"

namespace uking::ai {

bool WildHorseDefWanderAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490258u, 0x10492d94u, 0x102aae54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102aae44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102aae34u>>(type);
}

BOTW_EXPORT(0x032dded4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x032de960, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032de99c, &aiPostLeave);
BOTW_EXPORT(0x032de9a8, &WildHorseDefWanderAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

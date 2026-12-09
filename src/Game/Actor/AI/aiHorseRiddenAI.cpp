#include "Game/Actor/AI/aiHorseRiddenAI.h"

namespace uking::ai {

bool HorseRiddenAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901ccu, 0x10492d78u, 0x102aa4f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102aa4e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102aa4d0u>>(type);
}

BOTW_EXPORT(0x032da434, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032da470, &aiPostLeave);
BOTW_EXPORT(0x032da47c, &HorseRiddenAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032da538, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai

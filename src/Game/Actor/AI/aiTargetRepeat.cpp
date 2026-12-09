#include "Game/Actor/AI/aiTargetRepeat.h"

namespace uking::ai {

bool TargetRepeat::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df90u, 0x1048df94u, 0x101693ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101693dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101693ccu>>(type);
}

BOTW_EXPORT(0x02930b70, (&constructAiZero<TargetRepeat, kAiCtor, 0x10169430u>));
BOTW_EXPORT(0x02930bdc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029315ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029315e8, &aiPostLeave);
BOTW_EXPORT(0x029315f4, &TargetRepeat::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

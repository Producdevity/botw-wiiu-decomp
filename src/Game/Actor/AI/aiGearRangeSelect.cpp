#include "Game/Actor/AI/aiGearRangeSelect.h"

namespace uking::ai {

bool GearRangeSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool GearRangeSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool GearRangeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c1a0u, 0x1048c1a4u, 0x100ff8ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ff8dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ff8ccu>>(type);
}

BOTW_EXPORT(0x0264c6fc, (&constructAiZero<GearRangeSelect, kAiCtor, 0x100ff960u>));
BOTW_EXPORT(0x0264c76c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0264ca6c, &GearRangeSelect::isFinished);
BOTW_EXPORT(0x0264caa8, &GearRangeSelect::isFailed);
BOTW_EXPORT(0x0264cb58, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0264cb94, &aiPostLeave);
BOTW_EXPORT(0x0264cba0, &GearRangeSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

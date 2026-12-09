#include "Game/Actor/AI/aiGolemClimbedTimeSelect.h"

namespace uking::ai {

bool GolemClimbedTimeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c250u, 0x1048c254u, 0x10101fa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10101f90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10101f80u>>(type);
}

bool GolemClimbedTimeSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool GolemClimbedTimeSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0265a1bc, (&constructAiZero<GolemClimbedTimeSelect, kAiCtor, 0x10102018u>));
BOTW_EXPORT(0x0265a22c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0265a4f4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0265a530, &aiPostLeave);
BOTW_EXPORT(0x0265a53c, &GolemClimbedTimeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0265a5f8, &GolemClimbedTimeSelect::isFinished);

BOTW_EXPORT(0x0265a634, &GolemClimbedTimeSelect::isFailed);

} // namespace uking::ai

#include "Game/Actor/AI/aiGolemSleepTypeSelect.h"

namespace uking::ai {

bool GolemSleepTypeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c2dcu, 0x1048c2e0u, 0x10103eb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10103ea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10103e98u>>(type);
}

bool GolemSleepTypeSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool GolemSleepTypeSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x026656e8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02665ae4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02665b20, &aiPostLeave);
BOTW_EXPORT(0x02665b2c, &GolemSleepTypeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02665be8, &GolemSleepTypeSelect::isFinished);

BOTW_EXPORT(0x02665c24, &GolemSleepTypeSelect::isFailed);

} // namespace uking::ai

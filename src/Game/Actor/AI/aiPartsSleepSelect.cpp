#include "Game/Actor/AI/aiPartsSleepSelect.h"

namespace uking::ai {

bool PartsSleepSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cfdcu, 0x1048cfe0u, 0x10136628u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10136618u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10136608u>>(type);
}

bool PartsSleepSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool PartsSleepSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x027e6600, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e6bf0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e6c2c, &aiPostLeave);
BOTW_EXPORT(0x027e6c38, &PartsSleepSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027e6cf4, &PartsSleepSelect::isFinished);
BOTW_EXPORT(0x027e6d30, &PartsSleepSelect::isFailed);

} // namespace uking::ai

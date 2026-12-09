#include "Game/Actor/AI/aiSleepSelect.h"

namespace uking::ai {

bool SleepSelect::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dbc8u, 0x1048dbccu, 0x1015bf84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015bf74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015bf64u>>(type);
}

bool SleepSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool SleepSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x028e8f14, (&constructAiZero<SleepSelect, kAiCtor, 0x1015c000u>));
BOTW_EXPORT(0x028e8f78, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028e9370, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028e93ac, &aiPostLeave);
BOTW_EXPORT(0x028e93b8, &SleepSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028e9474, &SleepSelect::isFinished);
BOTW_EXPORT(0x028e94b0, &SleepSelect::isFailed);

} // namespace uking::ai

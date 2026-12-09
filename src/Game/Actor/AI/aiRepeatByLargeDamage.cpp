#include "Game/Actor/AI/aiRepeatByLargeDamage.h"

namespace uking::ai {

bool RepeatByLargeDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7b8u, 0x1048d7bcu, 0x1014aaacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014aa9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014aa8cu>>(type);
}

bool RepeatByLargeDamage::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool RepeatByLargeDamage::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02872c9c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02872e24, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02872e60, &aiPostLeave);
BOTW_EXPORT(0x02872e6c, &RepeatByLargeDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02872f28, &RepeatByLargeDamage::isFinished);
BOTW_EXPORT(0x02872f64, &RepeatByLargeDamage::isFailed);

} // namespace uking::ai

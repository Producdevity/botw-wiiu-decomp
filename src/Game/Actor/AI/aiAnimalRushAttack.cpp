#include "Game/Actor/AI/aiAnimalRushAttack.h"

namespace uking::ai {

bool AnimalRushAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b300u, 0x1048b2fcu, 0x100cb2d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cb2c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cb2b8u>>(type);
}

bool AnimalRushAttack::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

bool AnimalRushAttack::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

BOTW_EXPORT(0x024dd848, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024de650, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024de68c, &aiPostLeave);
BOTW_EXPORT(0x024de698, &AnimalRushAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024de754, &AnimalRushAttack::isFailed);
BOTW_EXPORT(0x024de7b8, &AnimalRushAttack::isFinished);

} // namespace uking::ai

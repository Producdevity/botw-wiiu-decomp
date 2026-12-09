#include "Game/Actor/AI/aiBocoblinBackStepAttack.h"

namespace uking::ai {

bool BocoblinBackStepAttack::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool BocoblinBackStepAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b654u, 0x1048b658u, 0x100d5058u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d5048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d5038u>>(type);
}

bool BocoblinBackStepAttack::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

BOTW_EXPORT(0x025160b4, (&constructAiZero<BocoblinBackStepAttack, kAiCtor, 0x100d50d4u>));
BOTW_EXPORT(0x02516124, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02516178, &BocoblinBackStepAttack::isChangeable);
BOTW_EXPORT(0x02516e0c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02516e48, &aiPostLeave);
BOTW_EXPORT(0x02516e54, &BocoblinBackStepAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02516f10, &BocoblinBackStepAttack::isFinished);

} // namespace uking::ai

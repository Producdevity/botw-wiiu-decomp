#include "Game/Actor/AI/aiWillBallAttackLevelSelect.h"

namespace uking::ai {

bool WillBallAttackLevelSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e29cu, 0x1048e2a0u, 0x1017223cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1017222cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1017221cu>>(type);
}

bool WillBallAttackLevelSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool WillBallAttackLevelSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02974f50, (&constructAiZero<WillBallAttackLevelSelect, kAiCtor, 0x1017227cu>));
BOTW_EXPORT(0x02974fbc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029753f8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02975434, &aiPostLeave);
BOTW_EXPORT(0x02975440, &WillBallAttackLevelSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029754fc, &WillBallAttackLevelSelect::isFinished);
BOTW_EXPORT(0x02975538, &WillBallAttackLevelSelect::isFailed);

} // namespace uking::ai

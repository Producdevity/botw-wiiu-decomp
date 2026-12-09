#include "Game/Actor/AI/aiTrgTargetChangeToPlayerSelect.h"

namespace uking::ai {

bool TrgTargetChangeToPlayerSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0c8u, 0x1048e0ccu, 0x1016be1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016be0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016bdfcu>>(type);
}

bool TrgTargetChangeToPlayerSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TrgTargetChangeToPlayerSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0293f5a8, (&constructAiZero<TrgTargetChangeToPlayerSelect, kAiCtor, 0x1016be74u>));
BOTW_EXPORT(0x0293f614, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0293f754, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0293f790, &aiPostLeave);
BOTW_EXPORT(0x0293f79c, &TrgTargetChangeToPlayerSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0293f858, &TrgTargetChangeToPlayerSelect::isFinished);
BOTW_EXPORT(0x0293f894, &TrgTargetChangeToPlayerSelect::isFailed);

} // namespace uking::ai

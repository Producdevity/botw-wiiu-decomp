#include "Game/Actor/AI/aiEnterFromResetSelect.h"

namespace uking::ai {

bool EnterFromResetSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bee4u, 0x1048bee8u, 0x100f4ba4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f4b94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f4b84u>>(type);
}

bool EnterFromResetSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool EnterFromResetSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02604238, (&constructAiZero<EnterFromResetSelect, kAiCtor, 0x100f4bd4u>));
BOTW_EXPORT(0x0260429c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026043a4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026043e0, &aiPostLeave);
BOTW_EXPORT(0x026043ec, &EnterFromResetSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026044a8, &EnterFromResetSelect::isFinished);
BOTW_EXPORT(0x026044e4, &EnterFromResetSelect::isFailed);

} // namespace uking::ai

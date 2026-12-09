#include "Game/Actor/AI/aiDangerAvoidFlagSelect.h"

namespace uking::ai {

bool DangerAvoidFlagSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b928u, 0x1048b92cu, 0x100dec58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dec48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dec38u>>(type);
}

bool DangerAvoidFlagSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

BOTW_EXPORT(0x0255b1cc, (&constructAiZero<DangerAvoidFlagSelect, kAiCtor, 0x100decd0u>));
BOTW_EXPORT(0x0255b230, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0255b72c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0255b768, &aiPostLeave);
BOTW_EXPORT(0x0255b774, &DangerAvoidFlagSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0255b830, &DangerAvoidFlagSelect::isFinished);

} // namespace uking::ai

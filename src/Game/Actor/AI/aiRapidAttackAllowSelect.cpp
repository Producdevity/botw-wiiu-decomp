#include "Game/Actor/AI/aiRapidAttackAllowSelect.h"

namespace uking::ai {

bool RapidAttackAllowSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d698u, 0x1048d69cu, 0x101466b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101466a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10146698u>>(type);
}

bool RapidAttackAllowSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool RapidAttackAllowSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x028522e8, (&constructAiZero<RapidAttackAllowSelect, kAiCtor, 0x1014672cu>));
BOTW_EXPORT(0x02852358, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0285294c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02852988, &aiPostLeave);
BOTW_EXPORT(0x02852994, &RapidAttackAllowSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02852a50, &RapidAttackAllowSelect::isFinished);
BOTW_EXPORT(0x02852ab4, &RapidAttackAllowSelect::isFailed);

} // namespace uking::ai

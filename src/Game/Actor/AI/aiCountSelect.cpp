#include "Game/Actor/AI/aiCountSelect.h"

namespace uking::ai {

bool CountSelect::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b8e8u, 0x1048b8ecu, 0x100dded8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ddec8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ddeb8u>>(type);
}

bool CountSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool CountSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x025577bc, (&constructAiZero<CountSelect, kAiCtor, 0x100ddf08u>));
BOTW_EXPORT(0x0255782c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02557980, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025579bc, &aiPostLeave);
BOTW_EXPORT(0x025579c8, &CountSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02557a84, &CountSelect::isFinished);
BOTW_EXPORT(0x02557ac0, &CountSelect::isFailed);

} // namespace uking::ai

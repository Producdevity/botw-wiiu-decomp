#include "Game/Actor/AI/aiHasPreActorSelect.h"

namespace uking::ai {

bool HasPreActorSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c554u, 0x1048c558u, 0x1010d83cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010d82cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010d81cu>>(type);
}

bool HasPreActorSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool HasPreActorSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x026a6a20, (&constructAiZero<HasPreActorSelect, kAiCtor, 0x1010d874u>));
BOTW_EXPORT(0x026a6a84, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026a6b88, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026a6bc4, &aiPostLeave);
BOTW_EXPORT(0x026a6bd0, &HasPreActorSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026a6c8c, &HasPreActorSelect::isFinished);
BOTW_EXPORT(0x026a6cc8, &HasPreActorSelect::isFailed);

} // namespace uking::ai

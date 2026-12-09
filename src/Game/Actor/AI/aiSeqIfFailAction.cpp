#include "Game/Actor/AI/aiSeqIfFailAction.h"

namespace uking::ai {

bool SeqIfFailAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d948u, 0x1048d94cu, 0x1014fd94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014fd84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014fd74u>>(type);
}

bool SeqIfFailAction::isFinished() const { return forwardChildBool<0x2cu>(this); }

BOTW_EXPORT(0x028921b4, (&constructAiZero<SeqIfFailAction, kAiCtor, 0x1014fdf4u>));
BOTW_EXPORT(0x02892220, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028924d0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0289250c, &aiPostLeave);
BOTW_EXPORT(0x02892518, &SeqIfFailAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028925d4, &SeqIfFailAction::isFinished);

} // namespace uking::ai

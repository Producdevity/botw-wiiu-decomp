#include "Game/Actor/AI/aiSelfXRotSelector.h"

namespace uking::ai {

bool SelfXRotSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d8f0u, 0x1048d8f4u, 0x1014ec7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014ec6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014ec5cu>>(type);
}

bool SelfXRotSelector::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool SelfXRotSelector::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0288d1ec, (&constructAiZero<SelfXRotSelector, kAiCtor, 0x1014ecb4u>));
BOTW_EXPORT(0x0288d258, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0288d440, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0288d47c, &aiPostLeave);
BOTW_EXPORT(0x0288d488, &SelfXRotSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0288d544, &SelfXRotSelector::isFinished);
BOTW_EXPORT(0x0288d580, &SelfXRotSelector::isFailed);

} // namespace uking::ai

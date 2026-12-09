#include "Game/Actor/AI/aiHorseRideDamagedSelector.h"

namespace uking::ai {

bool HorseRideDamagedSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c614u, 0x1048c618u, 0x101112acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011129cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011128cu>>(type);
}

bool HorseRideDamagedSelector::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool HorseRideDamagedSelector::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x026c4180, (&constructAiZero<HorseRideDamagedSelector, kAiCtor, 0x101112fcu>));
BOTW_EXPORT(0x026c41e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026c43b8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026c43f4, &aiPostLeave);
BOTW_EXPORT(0x026c4400, &HorseRideDamagedSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026c44bc, &HorseRideDamagedSelector::isFinished);
BOTW_EXPORT(0x026c44f8, &HorseRideDamagedSelector::isFailed);

} // namespace uking::ai

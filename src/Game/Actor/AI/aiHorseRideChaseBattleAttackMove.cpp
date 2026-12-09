#include "Game/Actor/AI/aiHorseRideChaseBattleAttackMove.h"

namespace uking::ai {

bool HorseRideChaseBattleAttackMove::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026c3220u, this, heap);
}

void HorseRideChaseBattleAttackMove::leave_() { botw::abi::call<void>(0x026c3b98u, this); }

bool HorseRideChaseBattleAttackMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c604u, 0x1048c608u, 0x10110d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c5fcu, 0x1048c600u, 0x10110cecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10110cdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10110cccu>>(type);
}

void HorseRideChaseBattleAttackMove::loadParams_() { botw::abi::call<void>(0x026c3b9cu, this); }

BOTW_EXPORT(0x026c23fc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026c3198u>);
BOTW_EXPORT(0x026c2450, &HorseRideChaseBattleAttackMove::init_);
BOTW_EXPORT(0x026c2640, &HorseRideChaseBattleAttackMove::leave_);
BOTW_EXPORT(0x026c2894, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026c28d0, &aiPostLeave);
BOTW_EXPORT(0x026c28ec, &HorseRideChaseBattleAttackMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026c2644, &HorseRideChaseBattleAttackMove::loadParams_);

} // namespace uking::ai

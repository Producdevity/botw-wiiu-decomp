#include "Game/Actor/AI/aiHorseRideChaseBattleMove.h"

namespace uking::ai {

bool HorseRideChaseBattleMove::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026c3220u, this, heap);
}

void HorseRideChaseBattleMove::leave_() { botw::abi::call<void>(0x026c3b98u, this); }

bool HorseRideChaseBattleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c60cu, 0x1048c610u, 0x10110ef0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c5fcu, 0x1048c600u, 0x10110ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10110ed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10110ec0u>>(type);
}

void HorseRideChaseBattleMove::loadParams_() { botw::abi::call<void>(0x026c3b9cu, this); }

BOTW_EXPORT(0x026c2a54, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026c3198u>);
BOTW_EXPORT(0x026c2aa8, &HorseRideChaseBattleMove::init_);
BOTW_EXPORT(0x026c2c4c, &HorseRideChaseBattleMove::leave_);
BOTW_EXPORT(0x026c2f1c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026c2f58, &aiPostLeave);
BOTW_EXPORT(0x026c2f64, &HorseRideChaseBattleMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026c2c50, &HorseRideChaseBattleMove::loadParams_);

} // namespace uking::ai

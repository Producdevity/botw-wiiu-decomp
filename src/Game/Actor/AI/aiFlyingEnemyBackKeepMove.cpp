#include "Game/Actor/AI/aiFlyingEnemyBackKeepMove.h"

namespace uking::ai {

bool FlyingEnemyBackKeepMove::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02616870u, this, heap);
}

void FlyingEnemyBackKeepMove::leave_() { botw::abi::call<void>(0x0261818cu, this); }

bool FlyingEnemyBackKeepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bfb4u, 0x1048bfb8u, 0x100f74bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bfacu, 0x1048bfb0u, 0x100f74acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f749cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f748cu>>(type);
}

void FlyingEnemyBackKeepMove::loadParams_() { botw::abi::call<void>(0x02618190u, this); }

BOTW_EXPORT(0x02615f74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0261681cu>);
BOTW_EXPORT(0x02615fc8, &FlyingEnemyBackKeepMove::init_);
BOTW_EXPORT(0x02615fd4, &FlyingEnemyBackKeepMove::leave_);
BOTW_EXPORT(0x02616068, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026160a4, &aiPostLeave);
BOTW_EXPORT(0x026160b0, &FlyingEnemyBackKeepMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02615fd8, &FlyingEnemyBackKeepMove::loadParams_);

} // namespace uking::ai

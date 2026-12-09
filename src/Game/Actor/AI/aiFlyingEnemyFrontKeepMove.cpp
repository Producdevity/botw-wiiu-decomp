#include "Game/Actor/AI/aiFlyingEnemyFrontKeepMove.h"

namespace uking::ai {

bool FlyingEnemyFrontKeepMove::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02616870u, this, heap);
}

void FlyingEnemyFrontKeepMove::leave_() { botw::abi::call<void>(0x0261818cu, this); }

bool FlyingEnemyFrontKeepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bfccu, 0x1048bfd0u, 0x100f7c74u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bfacu, 0x1048bfb0u, 0x100f7c64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f7c54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f7c44u>>(type);
}

void FlyingEnemyFrontKeepMove::loadParams_() { botw::abi::call<void>(0x02618190u, this); }

BOTW_EXPORT(0x02619034, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0261681cu>);
BOTW_EXPORT(0x02619088, &FlyingEnemyFrontKeepMove::init_);
BOTW_EXPORT(0x02619094, &FlyingEnemyFrontKeepMove::leave_);
BOTW_EXPORT(0x02619128, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02619164, &aiPostLeave);
BOTW_EXPORT(0x02619170, &FlyingEnemyFrontKeepMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02619098, &FlyingEnemyFrontKeepMove::loadParams_);

} // namespace uking::ai

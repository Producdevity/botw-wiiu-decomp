#include "Game/Actor/AI/aiLynelArrowAttackSelect.h"

namespace uking::ai {

bool LynelArrowAttackSelect::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02739334u, this, heap);
}

void LynelArrowAttackSelect::leave_() { botw::abi::call<void>(0x02739440u, this); }

bool LynelArrowAttackSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca9cu, 0x1048caa0u, 0x10120b68u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ca94u, 0x1048ca98u, 0x10120b58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10120b48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10120b38u>>(type);
}

void LynelArrowAttackSelect::loadParams_() { botw::abi::call<void>(0x02739444u, this); }

BOTW_EXPORT(0x02738f2c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027392e0u>);
BOTW_EXPORT(0x02738f80, &LynelArrowAttackSelect::init_);
BOTW_EXPORT(0x0273909c, &LynelArrowAttackSelect::leave_);
BOTW_EXPORT(0x02739130, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0273916c, &aiPostLeave);
BOTW_EXPORT(0x02739178, &LynelArrowAttackSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027390a0, &LynelArrowAttackSelect::loadParams_);

} // namespace uking::ai

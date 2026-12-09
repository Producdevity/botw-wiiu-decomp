#include "Game/Actor/AI/aiLynelArrowAttackSelectOnce.h"

namespace uking::ai {

bool LynelArrowAttackSelectOnce::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02739334u, this, heap);
}

void LynelArrowAttackSelectOnce::leave_() { botw::abi::call<void>(0x02739440u, this); }

bool LynelArrowAttackSelectOnce::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048caa4u, 0x1048caa8u, 0x10120e48u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ca94u, 0x1048ca98u, 0x10120e38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10120e28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10120e18u>>(type);
}

bool LynelArrowAttackSelectOnce::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool LynelArrowAttackSelectOnce::isFailed() const { return forwardChildBool<0x24u>(this); }

void LynelArrowAttackSelectOnce::loadParams_() { botw::abi::call<void>(0x02739444u, this); }

BOTW_EXPORT(0x0273968c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027392e0u>);
BOTW_EXPORT(0x027396e0, &LynelArrowAttackSelectOnce::init_);
BOTW_EXPORT(0x027396ec, &LynelArrowAttackSelectOnce::leave_);
BOTW_EXPORT(0x02739768, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027397a4, &aiPostLeave);
BOTW_EXPORT(0x027397b0, &LynelArrowAttackSelectOnce::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027398ac, &LynelArrowAttackSelectOnce::isFinished);
BOTW_EXPORT(0x027398e8, &LynelArrowAttackSelectOnce::isFailed);

BOTW_EXPORT(0x027396f0, &LynelArrowAttackSelectOnce::loadParams_);

} // namespace uking::ai

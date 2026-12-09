#include "Game/Actor/AI/aiAddViewTargetPos.h"

namespace uking::ai {

bool AddViewTargetPos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024c2e08u, this, heap);
}

void AddViewTargetPos::leave_() { botw::abi::call<void>(0x024c2e68u, this); }

bool AddViewTargetPos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool AddViewTargetPos::isFailed() const { return forwardChildBool<0x24u>(this); }

bool AddViewTargetPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b19cu, 0x1048b1a0u, 0x100c7ad0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b194u, 0x1048b198u, 0x100c7ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c7ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c7aa0u>>(type);
}

void AddViewTargetPos::loadParams_() { botw::abi::call<void>(0x024c2e70u, this); }

BOTW_EXPORT(0x024c30e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024c2db4u>);
BOTW_EXPORT(0x024c3134, &AddViewTargetPos::init_);
BOTW_EXPORT(0x024c3140, &AddViewTargetPos::leave_);
BOTW_EXPORT(0x024c3218, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024c3254, &aiPostLeave);
BOTW_EXPORT(0x024c3260, &AddViewTargetPos::isFinished);
BOTW_EXPORT(0x024c329c, &AddViewTargetPos::isFailed);
BOTW_EXPORT(0x024c32d8, &AddViewTargetPos::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024c3144, &AddViewTargetPos::loadParams_);

} // namespace uking::ai

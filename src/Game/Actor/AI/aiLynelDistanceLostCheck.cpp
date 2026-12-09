#include "Game/Actor/AI/aiLynelDistanceLostCheck.h"

namespace uking::ai {

bool LynelDistanceLostCheck::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02565500u, this, heap);
}

void LynelDistanceLostCheck::leave_() { botw::abi::call<void>(0x02565ba8u, this); }

bool LynelDistanceLostCheck::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool LynelDistanceLostCheck::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool LynelDistanceLostCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cadcu, 0x1048cae0u, 0x10121fb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ba50u, 0x1048ba54u, 0x10121fa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10121f98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10121f88u>>(type);
}

bool LynelDistanceLostCheck::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02741f20, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025654acu>);
BOTW_EXPORT(0x02741f74, &LynelDistanceLostCheck::init_);
BOTW_EXPORT(0x02741f80, &LynelDistanceLostCheck::leave_);
BOTW_EXPORT(0x0274204c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02742088, &aiPostLeave);
BOTW_EXPORT(0x02742094, &LynelDistanceLostCheck::isChangeable);
BOTW_EXPORT(0x027420d0, &LynelDistanceLostCheck::isFinished);
BOTW_EXPORT(0x02742170, &LynelDistanceLostCheck::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0274210c, &LynelDistanceLostCheck::isFailed);

} // namespace uking::ai

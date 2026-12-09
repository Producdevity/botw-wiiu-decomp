#include "Game/Actor/AI/aiGuardianCloseBattle.h"

namespace uking::ai {

bool GuardianCloseBattle::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02674a78u, this, heap);
}

bool GuardianCloseBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool GuardianCloseBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c388u, 0x1048c38cu, 0x10107078u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c33cu, 0x1048c340u, 0x10107068u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10107058u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10107048u>>(type);
}

void GuardianCloseBattle::loadParams_() { botw::abi::call<void>(0x02674a8cu, this); }

BOTW_EXPORT(0x0267a57c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02674a24u>);
BOTW_EXPORT(0x0267a5d0, &GuardianCloseBattle::init_);
BOTW_EXPORT(0x0267a7b4, &GuardianCloseBattle::isChangeable);
BOTW_EXPORT(0x0267aa64, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0267aaa0, &aiPostLeave);
BOTW_EXPORT(0x0267aaac, &GuardianCloseBattle::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0267a7b0, &GuardianCloseBattle::loadParams_);

} // namespace uking::ai

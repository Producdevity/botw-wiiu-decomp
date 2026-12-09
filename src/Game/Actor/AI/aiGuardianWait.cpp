#include "Game/Actor/AI/aiGuardianWait.h"

namespace uking::ai {

bool GuardianWait::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02674a78u, this, heap);
}

void GuardianWait::leave_() { botw::abi::call<void>(0x02674a88u, this); }

bool GuardianWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c53cu, 0x1048c540u, 0x1010cf7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c33cu, 0x1048c340u, 0x1010cf6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010cf5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010cf4cu>>(type);
}

void GuardianWait::loadParams_() { botw::abi::call<void>(0x02674a8cu, this); }

BOTW_EXPORT(0x026a4260, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02674a24u>);
BOTW_EXPORT(0x026a42b4, &GuardianWait::init_);
BOTW_EXPORT(0x026a43b0, &GuardianWait::leave_);
BOTW_EXPORT(0x026a4738, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026a4774, &aiPostLeave);
BOTW_EXPORT(0x026a4780, &GuardianWait::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026a43b4, &GuardianWait::loadParams_);

} // namespace uking::ai

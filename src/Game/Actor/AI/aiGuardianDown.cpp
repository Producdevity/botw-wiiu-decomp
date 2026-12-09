#include "Game/Actor/AI/aiGuardianDown.h"

namespace uking::ai {

bool GuardianDown::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02674a78u, this, heap);
}

void GuardianDown::leave_() { botw::abi::call<void>(0x02674a88u, this); }

bool GuardianDown::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c390u, 0x1048c394u, 0x10107390u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c33cu, 0x1048c340u, 0x10107380u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10107370u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10107360u>>(type);
}

void GuardianDown::loadParams_() { botw::abi::call<void>(0x02674a8cu, this); }

BOTW_EXPORT(0x0267b1f0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02674a24u>);
BOTW_EXPORT(0x0267b244, &GuardianDown::init_);
BOTW_EXPORT(0x0267b250, &GuardianDown::leave_);
BOTW_EXPORT(0x0267b4cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0267b508, &aiPostLeave);
BOTW_EXPORT(0x0267b514, &GuardianDown::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0267b254, &GuardianDown::loadParams_);

} // namespace uking::ai

#include "Game/Actor/AI/aiGoronHeroSoulGiftRoot.h"

namespace uking::ai {

bool GoronHeroSoulGiftRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026a7f90u, this, heap);
}

void GoronHeroSoulGiftRoot::leave_() { botw::abi::call<void>(0x026a82acu, this); }

bool GoronHeroSoulGiftRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c304u, 0x1048c308u, 0x10105380u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c1b0u, 0x1048c1b4u, 0x10105370u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10105360u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10105350u>>(type);
}

void GoronHeroSoulGiftRoot::loadParams_() { botw::abi::call<void>(0x026a82ccu, this); }

BOTW_EXPORT(0x0266f94c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026a7f3cu>);
BOTW_EXPORT(0x0266f9a0, &GoronHeroSoulGiftRoot::init_);
BOTW_EXPORT(0x0266fa3c, &GoronHeroSoulGiftRoot::leave_);
BOTW_EXPORT(0x0266fd78, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0266fdb4, &aiPostLeave);
BOTW_EXPORT(0x0266fdc8, &GoronHeroSoulGiftRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0266fa40, &GoronHeroSoulGiftRoot::loadParams_);

} // namespace uking::ai

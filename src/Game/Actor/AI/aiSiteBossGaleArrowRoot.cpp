#include "Game/Actor/AI/aiSiteBossGaleArrowRoot.h"

namespace uking::ai {

bool SiteBossGaleArrowRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0297c698u, this, heap);
}

void SiteBossGaleArrowRoot::leave_() { botw::abi::call<void>(0x0297d4a0u, this); }

bool SiteBossGaleArrowRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048daf8u, 0x1048dafcu, 0x10155a60u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a784u, 0x1048b7c8u, 0x10155a50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10155a40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10155a30u>>(type);
}

void SiteBossGaleArrowRoot::loadParams_() { botw::abi::call<void>(0x0297d4a4u, this); }

BOTW_EXPORT(0x028b2974, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0297c644u>);
BOTW_EXPORT(0x028b29c8, &SiteBossGaleArrowRoot::init_);
BOTW_EXPORT(0x028b29d4, &SiteBossGaleArrowRoot::leave_);
BOTW_EXPORT(0x028b2cec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028b2d28, &aiPostLeave);
BOTW_EXPORT(0x028b2d54, &SiteBossGaleArrowRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028b29d8, &SiteBossGaleArrowRoot::loadParams_);

} // namespace uking::ai

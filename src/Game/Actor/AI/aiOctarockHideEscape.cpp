#include "Game/Actor/AI/aiOctarockHideEscape.h"

namespace uking::ai {

bool OctarockHideEscape::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027d9324u, this, heap);
}

void OctarockHideEscape::leave_() { botw::abi::call<void>(0x027d9c50u, this); }

bool OctarockHideEscape::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf2cu, 0x1048cf28u, 0x10133f6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf24u, 0x1048cf20u, 0x10133f5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10133f4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10133f3cu>>(type);
}

BOTW_EXPORT(0x027d8960, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027d92c8u>);
BOTW_EXPORT(0x027d89b4, &OctarockHideEscape::init_);
BOTW_EXPORT(0x027d89c0, &OctarockHideEscape::leave_);
BOTW_EXPORT(0x027d90c0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027d90fc, &aiPostLeave);
BOTW_EXPORT(0x027d9110, &OctarockHideEscape::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

#include "Game/Actor/AI/aiHiddenOctarockSearchTarget.h"

namespace uking::ai {

void HiddenOctarockSearchTarget::leave_() { botw::abi::call<void>(0x026aefb4u, this); }

bool HiddenOctarockSearchTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c584u, 0x1048c588u, 0x1010eb60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010eb50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010eb40u>>(type);
}

BOTW_EXPORT(0x026ae71c, (&constructAiZero<HiddenOctarockSearchTarget, kAiCtor, 0x1010ec40u>));
BOTW_EXPORT(0x026ae78c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026aefd4, &HiddenOctarockSearchTarget::leave_);
BOTW_EXPORT(0x026af3cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026af408, &aiPostLeave);
BOTW_EXPORT(0x026af48c, &HiddenOctarockSearchTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

#include "Game/Actor/AI/aiGuardianRoot.h"

namespace uking::ai {

bool GuardianRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02674a78u, this, heap);
}

void GuardianRoot::leave_() { botw::abi::call<void>(0x02674a88u, this); }

bool GuardianRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c51cu, 0x1048c520u, 0x1010c9bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c33cu, 0x1048c340u, 0x1010c96cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010c95cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010c94cu>>(type);
}

BOTW_EXPORT(0x026a1830, &GuardianRoot::init_);
BOTW_EXPORT(0x026a27e0, &GuardianRoot::leave_);
BOTW_EXPORT(0x026a2d68, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026a2da4, &aiPostLeave);
BOTW_EXPORT(0x026a2dc4, &GuardianRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

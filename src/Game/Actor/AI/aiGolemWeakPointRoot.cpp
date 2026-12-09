#include "Game/Actor/AI/aiGolemWeakPointRoot.h"

namespace uking::ai {

bool GolemWeakPointRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c2c4u, 0x1048c2c8u, 0x101040ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c2bcu, 0x1048c2c0u, 0x101040acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010409cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010408cu>>(type);
}

void GolemWeakPointRoot::loadParams_() { botw::abi::call<void>(0x0296edc0u, this); }

BOTW_EXPORT(0x02667104, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02667140, &aiPostLeave);
BOTW_EXPORT(0x02667150, &GolemWeakPointRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026669e4, &GolemWeakPointRoot::loadParams_);

} // namespace uking::ai

#include "Game/Actor/AI/aiRemainsWindBatteryAttack.h"

namespace uking::ai {

void RemainsWindBatteryAttack::leave_() { botw::abi::call<void>(0x0267ac70u, this); }

bool RemainsWindBatteryAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d79cu, 0x1048d798u, 0x10149f24u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c358u, 0x1048c354u, 0x10149f04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10149ef4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10149ee4u>>(type);
}

BOTW_EXPORT(0x0286d96c, &RemainsWindBatteryAttack::leave_);
BOTW_EXPORT(0x0286e0a8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0286e0e4, &aiPostLeave);
BOTW_EXPORT(0x0286e0f0, &RemainsWindBatteryAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

#include "Game/Actor/AI/aiGolemFireREnemyBattle.h"

namespace uking::ai {

void GolemFireREnemyBattle::leave_() { botw::abi::call<void>(0x02596e60u, this); }

bool GolemFireREnemyBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool GolemFireREnemyBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c260u, 0x1048c264u, 0x101023a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x10102398u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10102388u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10102378u>>(type);
}

BOTW_EXPORT(0x0265af6c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0265b050, &GolemFireREnemyBattle::leave_);
BOTW_EXPORT(0x0265b36c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0265b3a8, &aiPostLeave);
BOTW_EXPORT(0x0265b3b4, &GolemFireREnemyBattle::isChangeable);
BOTW_EXPORT(0x0265b3fc, &GolemFireREnemyBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

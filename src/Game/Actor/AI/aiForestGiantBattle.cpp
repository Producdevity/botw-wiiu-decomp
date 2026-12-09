#include "Game/Actor/AI/aiForestGiantBattle.h"

namespace uking::ai {

void ForestGiantBattle::leave_() { botw::abi::call<void>(0x02596e60u, this); }

bool ForestGiantBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool ForestGiantBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bfecu, 0x1048bff0u, 0x100f867cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100f865cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f864cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f863cu>>(type);
}

BOTW_EXPORT(0x0261d444, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0261d4a8, &ForestGiantBattle::leave_);
BOTW_EXPORT(0x0261d99c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0261d9d8, &aiPostLeave);
BOTW_EXPORT(0x0261d9e4, &ForestGiantBattle::isChangeable);
BOTW_EXPORT(0x0261da5c, &ForestGiantBattle::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0261d3d8, (&constructAiZero<ForestGiantBattle, 0x02596418u, 0x100f86f0u, 0x4u>));

} // namespace uking::ai

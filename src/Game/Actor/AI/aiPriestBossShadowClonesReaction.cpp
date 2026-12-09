#include "Game/Actor/AI/aiPriestBossShadowClonesReaction.h"

namespace uking::ai {

void PriestBossShadowClonesReaction::leave_() { botw::abi::call<void>(0x025a1dd8u, this); }

bool PriestBossShadowClonesReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d528u, 0x1048d52cu, 0x10142db0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x10142da0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10142d90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10142d80u>>(type);
}

BOTW_EXPORT(0x0283c774, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0283ca0c, &PriestBossShadowClonesReaction::leave_);
BOTW_EXPORT(0x0283cd30, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0283cd6c, &aiPostLeave);
BOTW_EXPORT(0x0283cd80, &PriestBossShadowClonesReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

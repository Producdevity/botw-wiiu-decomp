#include "Game/Actor/AI/aiSandwormReaction.h"

namespace uking::ai {

bool SandwormReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d868u, 0x1048d86cu, 0x1014da50u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x1014da40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014da30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014da20u>>(type);
}

void SandwormReaction::loadParams_() { botw::abi::call<void>(0x025a1c34u, this); }

BOTW_EXPORT(0x028879b8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02887b10, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02887b4c, &aiPostLeave);
BOTW_EXPORT(0x02887b60, &SandwormReaction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02887954, (&constructAiZero<SandwormReaction, 0x025a0360u, 0x1014da68u, 0x0u>));
BOTW_EXPORT(0x02887a80, &SandwormReaction::loadParams_);

} // namespace uking::ai

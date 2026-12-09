#include "Game/Actor/AI/aiMiniGolemReaction.h"

namespace uking::ai {

void MiniGolemReaction::leave_() { botw::abi::call<void>(0x025a1dd8u, this); }

bool MiniGolemReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc8cu, 0x1048cc90u, 0x10128810u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x10128800u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101287f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101287e0u>>(type);
}

BOTW_EXPORT(0x02768708, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0276876c, &MiniGolemReaction::leave_);
BOTW_EXPORT(0x02768a00, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02768a3c, &aiPostLeave);
BOTW_EXPORT(0x02768a50, &MiniGolemReaction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0276869c, (&constructAiZero<MiniGolemReaction, 0x025a0360u, 0x10128850u, 0x4u>));

} // namespace uking::ai

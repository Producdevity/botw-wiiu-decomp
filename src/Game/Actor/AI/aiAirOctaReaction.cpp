#include "Game/Actor/AI/aiAirOctaReaction.h"

namespace uking::ai {

void AirOctaReaction::leave_() { botw::abi::call<void>(0x025a1dd8u, this); }

bool AirOctaReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b1dcu, 0x1048b1e0u, 0x100c820cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x100c81fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c81ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c81dcu>>(type);
}

BOTW_EXPORT(0x024c5814, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024c58b8, &AirOctaReaction::leave_);
BOTW_EXPORT(0x024c5c1c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024c5c58, &aiPostLeave);
BOTW_EXPORT(0x024c5c6c, &AirOctaReaction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024c57a8, (&constructAiZero<AirOctaReaction, 0x025a0360u, 0x100c826cu, 0x4u>));

} // namespace uking::ai

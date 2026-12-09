// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWaterFallJump.h"

namespace uking::action {

void PlayerWaterFallJump::loadParams_() {
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpHeightWaterRemain_s, "JumpHeightWaterRemain");
    getStaticParam(&mJumpHeightWithZora_s, "JumpHeightWithZora");
}

bool PlayerWaterFallJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900d0u, 0x10491174u, 0x101dd820u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dd810u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dd800u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dd7f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dd7e0u>>(type);
}

bool PlayerWaterFallJump::isChangeable() const { return false; }

BOTW_EXPORT(0x02cf9fac, &PlayerWaterFallJump::loadParams_);

BOTW_EXPORT(0x02cfa324, &PlayerWaterFallJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cfa464, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cfa4b8, &PlayerWaterFallJump::isChangeable);

} // namespace uking::action

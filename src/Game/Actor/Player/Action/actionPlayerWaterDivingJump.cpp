// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWaterDivingJump.h"

namespace uking::action {

void PlayerWaterDivingJump::loadParams_() {
    getStaticParam(&mDiveSpeedF_s, "DiveSpeedF");
    getStaticParam(&mDiveHeight_s, "DiveHeight");
    getStaticParam(&mDiveSpeedDec_s, "DiveSpeedDec");
}

bool PlayerWaterDivingJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900c8u, 0x1049116cu, 0x101dd4c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dd4b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dd4a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dd490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dd480u>>(type);
}

bool PlayerWaterDivingJump::isChangeable() const { return true; }

BOTW_EXPORT(0x02cf8808, &PlayerWaterDivingJump::loadParams_);

BOTW_EXPORT(0x02cf8b54, &PlayerWaterDivingJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf8c94, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cf8ce8, &PlayerWaterDivingJump::isChangeable);

} // namespace uking::action

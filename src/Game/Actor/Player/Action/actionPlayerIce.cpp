// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerIce.h"

namespace uking::action {

void PlayerIce::loadParams_() {
    getStaticParam(&mEnergyIce_s, "EnergyIce");
    getStaticParam(&mCountRate_s, "CountRate");
    getStaticParam(&mInputInterval_s, "InputInterval");
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpSpeedFBlowOff_s, "JumpSpeedFBlowOff");
    getStaticParam(&mJumpHeightBlowOff_s, "JumpHeightBlowOff");
}

bool PlayerIce::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff5cu, 0x10490ffcu, 0x101d1514u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d1504u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d14e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d14d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d14c4u>>(type);
}

bool PlayerIce::isChangeable() const { return false; }

BOTW_EXPORT(0x02c9f2a0, &PlayerIce::loadParams_);

BOTW_EXPORT(0x02c9fe0c, &PlayerIce::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c9ff4c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c9ffa0, &PlayerIce::isChangeable);

} // namespace uking::action

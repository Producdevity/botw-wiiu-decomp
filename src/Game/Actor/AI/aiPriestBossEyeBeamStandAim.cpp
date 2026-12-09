// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossEyeBeamStandAim.h"

namespace uking::ai {

bool PriestBossEyeBeamStandAim::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d344u, 0x1048d340u, 0x1013d9c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013d9b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013d9a0u>>(type);
}

bool PriestBossEyeBeamStandAim::init_(sead::Heap* heap) { return true; }

void PriestBossEyeBeamStandAim::leave_() {}

void PriestBossEyeBeamStandAim::loadParams_() {
    getStaticParam(&mBorderDist_s, "BorderDist");
    getStaticParam(&mBorderHeight_s, "BorderHeight");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAimTargetPos_d, "AimTargetPos");
}

BOTW_EXPORT(0x02819e60, &PriestBossEyeBeamStandAim::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02818db0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02818e04, &PriestBossEyeBeamStandAim::init_);
BOTW_EXPORT(0x0281946c, &PriestBossEyeBeamStandAim::leave_);
BOTW_EXPORT(0x02819470, &PriestBossEyeBeamStandAim::loadParams_);

} // namespace uking::ai

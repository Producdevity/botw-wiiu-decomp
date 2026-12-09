// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossBeamMove.h"

namespace uking::action {

void PriestBossBeamMove::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mShieldDamage_s, "ShieldDamage");
    getStaticParam(&mContactWaitFrame_s, "ContactWaitFrame");
    getStaticParam(&mReflectDeccel_s, "ReflectDeccel");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
    getMapUnitParam(&mPosOffset_m, "PosOffset");
}

void PriestBossBeamMove::leave_() {}

bool PriestBossBeamMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104870f4u, 0x104870f0u, 0x10010d2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10010d0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10010cfcu>>(type);
}

BOTW_EXPORT(0x0208b620, &PriestBossBeamMove::loadParams_);

BOTW_EXPORT(0x0208a09c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0208b4f8, &PriestBossBeamMove::leave_);
BOTW_EXPORT(0x0208ba3c, &PriestBossBeamMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

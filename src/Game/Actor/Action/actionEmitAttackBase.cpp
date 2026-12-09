// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEmitAttackBase.h"

namespace uking::action {

void EmitAttackBase::loadParams_() {
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mAttackMinPower_s, "AttackMinPower");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
    getMapUnitParam(&mRange_m, "Range");
    getMapUnitParam(&mRigidBodyName_m, "RigidBodyName");
}

BOTW_EXPORT(0x02182104, &EmitAttackBase::loadParams_);

} // namespace uking::action

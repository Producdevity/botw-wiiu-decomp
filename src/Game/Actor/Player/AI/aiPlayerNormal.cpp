// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerNormal.h"

namespace uking::ai {

bool PlayerNormal::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490224u, 0x104911bcu, 0x101dfe3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101dfe2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dfdb4u>>(type);
}

bool PlayerNormal::init_(sead::Heap* heap) { return true; }

void PlayerNormal::loadParams_() {
    getStaticParam(&mEquipNoiseValue_s, "EquipNoiseValue");
    getStaticParam(&mAttackNoiseValue_s, "AttackNoiseValue");
    getStaticParam(&mArrowReadyNoiseValue_s, "ArrowReadyNoiseValue");
    getStaticParam(&mParashawlInvalidHeight_s, "ParashawlInvalidHeight");
    getStaticParam(&mParashawlInvalidHeightSurfing_s, "ParashawlInvalidHeightSurfing");
    getStaticParam(&mForceSlipSpeed_s, "ForceSlipSpeed");
    getStaticParam(&mDoForbidTime_s, "DoForbidTime");
    getStaticParam(&mNoRideJumpDiffY_s, "NoRideJumpDiffY");
    getStaticParam(&mDashUpEnableSpeed_s, "DashUpEnableSpeed");
    getStaticParam(&mEnergyPerChargeLv_s, "EnergyPerChargeLv");
    getStaticParam(&mEnergyChargeStart_s, "EnergyChargeStart");
    getStaticParam(&mWallSlipEnableSpeed_s, "WallSlipEnableSpeed");
    getStaticParam(&mCutAddSpeedRate_s, "CutAddSpeedRate");
    getStaticParam(&mCutAddSpeedMax_s, "CutAddSpeedMax");
    getStaticParam(&mCutAddSpeedDec_s, "CutAddSpeedDec");
    getStaticParam(&mHorseCallTime_s, "HorseCallTime");
    getStaticParam(&mSwordSearchAngle_s, "SwordSearchAngle");
    getStaticParam(&mDoClimbForbidTime_s, "DoClimbForbidTime");
    getStaticParam(&mDoClimbForbidAngVel_s, "DoClimbForbidAngVel");
    getStaticParam(&mInWaterTimeForRagdoll_s, "InWaterTimeForRagdoll");
    getStaticParam(&mToFallHeightForJustRush_s, "ToFallHeightForJustRush");
}

BOTW_EXPORT(0x02d21930, &PlayerNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d21b48, &PlayerNormal::init_);
BOTW_EXPORT(0x02d204ac, &PlayerNormal::loadParams_);

} // namespace uking::ai

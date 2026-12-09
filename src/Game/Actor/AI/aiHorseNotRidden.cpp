// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseNotRidden.h"

namespace uking::ai {

bool HorseNotRidden::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5acu, 0x1048c5c8u, 0x1010fce4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010fcd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010fcc4u>>(type);
}

void HorseNotRidden::loadParams_() {
    getStaticParam(&mEscapeCountThreshold_s, "EscapeCountThreshold");
    getStaticParam(&mNearHorseAssociationDistance_s, "NearHorseAssociationDistance");
    getStaticParam(&mEscapeDelayFramesMin_s, "EscapeDelayFramesMin");
    getStaticParam(&mEscapeDelayFramesMax_s, "EscapeDelayFramesMax");
    getStaticParam(&mCallDelayFrames_s, "CallDelayFrames");
    getStaticParam(&mAttackFrontDistance_s, "AttackFrontDistance");
    getStaticParam(&mAttackFrontAngleCos_s, "AttackFrontAngleCos");
    getStaticParam(&mAttackBackDistance_s, "AttackBackDistance");
    getStaticParam(&mAttackBackAngleCos_s, "AttackBackAngleCos");
    getStaticParam(&mAttackDefinitelyDistance_s, "AttackDefinitelyDistance");
    getStaticParam(&mAttackIntervalFrames_s, "AttackIntervalFrames");
    getStaticParam(&mMoveAttackCLOSDistanceByRadius_s, "MoveAttackCLOSDistanceByRadius");
    getStaticParam(&mCarriedItemCosThresholdForEat_s, "CarriedItemCosThresholdForEat");
    getStaticParam(&mStaggerVelocityThreshold_s, "StaggerVelocityThreshold");
    getStaticParam(&mCarriedItemPosRTYOffset_s, "CarriedItemPosRTYOffset");
    getStaticParam(&mCarriedItemPosRTYWidth_s, "CarriedItemPosRTYWidth");
    getDynamicParam(&mChildSelectAtFirst_d, "ChildSelectAtFirst");
}

BOTW_EXPORT(0x026bcd7c, &HorseNotRidden::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026bbde0, &HorseNotRidden::loadParams_);

} // namespace uking::ai

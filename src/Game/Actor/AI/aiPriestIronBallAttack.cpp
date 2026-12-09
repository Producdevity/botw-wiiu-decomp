// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestIronBallAttack.h"

namespace uking::ai {

bool PriestIronBallAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d5dcu, 0x1048d5d8u, 0x10143d9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10143d8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10143d7cu>>(type);
}

bool PriestIronBallAttack::init_(sead::Heap* heap) { return true; }

void PriestIronBallAttack::leave_() {}

void PriestIronBallAttack::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mShootPitchMin_s, "ShootPitchMin");
    getStaticParam(&mShootPitchMax_s, "ShootPitchMax");
    getStaticParam(&mNoise_s, "Noise");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x028447f4, &PriestIronBallAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02843c3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02843c90, &PriestIronBallAttack::init_);
BOTW_EXPORT(0x02844090, &PriestIronBallAttack::leave_);
BOTW_EXPORT(0x02844094, &PriestIronBallAttack::loadParams_);

} // namespace uking::ai

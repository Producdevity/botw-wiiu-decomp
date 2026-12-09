// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSwarmBattle.h"

namespace uking::ai {

bool SwarmBattle::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd38u, 0x1048dd34u, 0x101615d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101615c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101615b8u>>(type);
}

bool SwarmBattle::init_(sead::Heap* heap) { return true; }

void SwarmBattle::leave_() {}

void SwarmBattle::loadParams_() {
    getStaticParam(&mFailedRiseHeight_s, "FailedRiseHeight");
    getStaticParam(&mRiseFailedMoveDist_s, "RiseFailedMoveDist");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
}

BOTW_EXPORT(0x0290b974, &SwarmBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0290a744, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0290a798, &SwarmBattle::init_);
BOTW_EXPORT(0x0290b2c4, &SwarmBattle::leave_);
BOTW_EXPORT(0x0290b2c8, &SwarmBattle::loadParams_);

} // namespace uking::ai

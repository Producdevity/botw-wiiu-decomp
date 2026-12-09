// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAirOctaState.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AirOctaState::leave_() {
    botw::abi::call<void>(0x024c7c68u, this);
    botw::abi::call<void>(0x025e83d8u, this); // uking::ai::EnemyRoot::leave_
}

void AirOctaState::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mRopeGravityFactor_s, "RopeGravityFactor");
    getStaticParam(&mBalloonMassRatio_s, "BalloonMassRatio");
    getStaticParam(&mWindForceScale_s, "WindForceScale");
    getAITreeVariable(&mAirOctaDataMgr_a, "AirOctaDataMgr");
}

bool AirOctaState::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b208u, 0x1048b204u, 0x100c85fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100c85dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c85ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c85bcu>>(type);
}

BOTW_EXPORT(0x024c8880, &AirOctaState::leave_);
BOTW_EXPORT(0x024c88b4, &AirOctaState::loadParams_);

BOTW_EXPORT(0x024c9cfc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024c9e78, &AirOctaState::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

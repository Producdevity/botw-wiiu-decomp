// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChallengeChainRing.h"

namespace uking::action {

void ChallengeChainRing::loadParams_() {
    botw::abi::call<void>(0x020680acu, this); // uking::action::AppearFollowChallenge::loadParams_
    getMapUnitParam(&mChainRingOrbitSpeed_m, "ChainRingOrbitSpeed");
    getMapUnitParam(&mIsFirstNode_m, "IsFirstNode");
}

bool ChallengeChainRing::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e08u, 0x10486e04u, 0x1000b6ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d58u, 0x10486d54u, 0x1000b6bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000b6acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000b69cu>>(type);
}

void ChallengeChainRing::leave_() { botw::abi::tail_call<void>(0x020680a8u, this); }

BOTW_EXPORT(0x0206ee50, &ChallengeChainRing::leave_);
BOTW_EXPORT(0x0206ee54, &ChallengeChainRing::loadParams_);

BOTW_EXPORT(0x0206d63c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02067b38u>);
BOTW_EXPORT(0x0206f544, &ChallengeChainRing::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChaseSound.h"

namespace uking::ai {

bool ChaseSound::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b774u, 0x1048b770u, 0x100d8e30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d8e20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d8e10u>>(type);
}

void ChaseSound::loadParams_() {
    getStaticParam(&mTargetUpdateIntervalMin_s, "TargetUpdateIntervalMin");
    getStaticParam(&mTargetUpdateIntervalMax_s, "TargetUpdateIntervalMax");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mTurnDir_s, "TurnDir");
    getStaticParam(&mUseViewPointSimpleOffset_s, "UseViewPointSimpleOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0253aed0, &ChaseSound::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0253af8c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0253a748, &ChaseSound::loadParams_);

} // namespace uking::ai

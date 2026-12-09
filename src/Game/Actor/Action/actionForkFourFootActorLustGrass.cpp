// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkFourFootActorLustGrass.h"

namespace uking::action {

bool ForkFourFootActorLustGrass::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ad8u, 0x10488adcu, 0x10052c28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10052c18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10052c08u>>(type);
}

void ForkFourFootActorLustGrass::leave_() {}

void ForkFourFootActorLustGrass::loadParams_() {
    getStaticParam(&mMaxRadius_s, "MaxRadius");
    getStaticParam(&mMinRadius_s, "MinRadius");
    getStaticParam(&mNode1Name_s, "Node1Name");
    getStaticParam(&mNode2Name_s, "Node2Name");
    getStaticParam(&mNode3Name_s, "Node3Name");
    getStaticParam(&mNode4Name_s, "Node4Name");
    getStaticParam(&mWorldOffset_s, "WorldOffset");
    getStaticParam(&mRadSpd_s, "RadSpd");
    getAITreeVariable(&mGanonBeastGrudgeMarkMgr_a, "GanonBeastGrudgeMarkMgr");
}

bool ForkFourFootActorLustGrass::hasUpdateForPreDeleteCb() { return true; }

BOTW_EXPORT(0x02206c98, &ForkFourFootActorLustGrass::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0220696c, &ForkFourFootActorLustGrass::leave_);
BOTW_EXPORT(0x02206970, &ForkFourFootActorLustGrass::loadParams_);

BOTW_EXPORT(0x02206d7c, &ForkFourFootActorLustGrass::hasUpdateForPreDeleteCb);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiWolfLinkNormalRoot.h"

namespace uking::ai {

bool WolfLinkNormalRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e374u, 0x1048e370u, 0x10175f60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10175f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10175f40u>>(type);
}

bool WolfLinkNormalRoot::init_(sead::Heap* heap) {
    (void)heap;
    mField12c = 0u;
    mField12d = 0u;
    using WolfType = sead::RuntimeTypeInfo::TypeNode<0x10488100u, 0x10488104u, 0x10175fd0u>;
    auto* wolf = dynamicCast<WolfType>(rawPtr(mActor), 0xe8u);
    mWolfActor = wolf;
    if (!wolf)
        return false;
    auto* param_handler = rawPtr(actorView(wolf)->mParamHandler);
    if (!param_handler)
        return false;
    auto* gparam = rawPtr(param_handler->mGParamList);
    if (!gparam)
        return false;
    auto* obj = getGParamListObj(gparam, 73u);
    mWolfParamObj = obj;
    if (!obj)
        return false;
    auto* awareness = rawPtr(actorView(rawPtr(mActor))->mAwareness);
    mAwareness = awareness;
    return awareness != nullptr;
}

void WolfLinkNormalRoot::loadParams_() {
    getStaticParam(&mShiekSensorLeadDistance_s, "ShiekSensorLeadDistance");
    getStaticParam(&mShiekSensorGoalTolerance_s, "ShiekSensorGoalTolerance");
    getStaticParam(&mShiekSensorTargetFowardOffset_s, "ShiekSensorTargetFowardOffset");
    getStaticParam(&mBattleAggressionRange_s, "BattleAggressionRange");
    getStaticParam(&mHowlAtEnemyRange_s, "HowlAtEnemyRange");
    getStaticParam(&mUtilityWantsToHunt_s, "UtilityWantsToHunt");
    getStaticParam(&mWarpToPlayerDistance_s, "WarpToPlayerDistance");
}

BOTW_EXPORT(0x02994aa4, &WolfLinkNormalRoot::init_);
BOTW_EXPORT(0x0299a7ac, &WolfLinkNormalRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02999d94, &WolfLinkNormalRoot::loadParams_);

} // namespace uking::ai

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDragonItemRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void DragonItemRoot::loadParams_() {
    botw::abi::call<void>(0x026dc8d8u, this); // uking::ai::ItemRoot::loadParams_
    getStaticParam(&mFlyStartTime_s, "FlyStartTime");
    getStaticParam(&mClearFlagTimeAtRunel_s, "ClearFlagTimeAtRunel");
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mFlyStartHeightAtRunel_s, "FlyStartHeightAtRunel");
    getStaticParam(&mTailXLinkEventName_s, "TailXLinkEventName");
    getStaticParam(&mAuraXLinkEventName_s, "AuraXLinkEventName");
    getStaticParam(&mFlyPrepareXinkEventName_s, "FlyPrepareXinkEventName");
    getStaticParam(&mFlyStartXinkEventName_s, "FlyStartXinkEventName");
    getStaticParam(&mHitGroundXLinkEventName_s, "HitGroundXLinkEventName");
    getStaticParam(&mLightShaftXLinkEventName_s, "LightShaftXLinkEventName");
    getStaticParam(&mActivateXlinkEventName_s, "ActivateXlinkEventName");
    getStaticParam(&mDestroySwitchGameData_s, "DestroySwitchGameData");
    getStaticParam(&mClearFlagLabel_s, "ClearFlagLabel");
    getStaticParam(&mDropItemFlagLabel_s, "DropItemFlagLabel");
    getMapUnitParam(&mTargetPosition_m, "TargetPosition");
    getAITreeVariable(&mIsInitFromCarryBox_a, "IsInitFromCarryBox");
    getAITreeVariable(&mIsInsideObserverArea_a, "IsInsideObserverArea");
}

bool DragonItemRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026dc570u, this, heap);
}

void DragonItemRoot::leave_() { botw::abi::call<void>(0x026dc8d4u, this); }

bool DragonItemRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048baf0u, 0x1048baecu, 0x100e3810u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b214u, 0x1048b218u, 0x100e3800u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e37f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e37e0u>>(type);
}

BOTW_EXPORT(0x02576a08, &DragonItemRoot::loadParams_);

BOTW_EXPORT(0x0257566c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026dc51cu>);
BOTW_EXPORT(0x025756c0, &DragonItemRoot::init_);
BOTW_EXPORT(0x02576a04, &DragonItemRoot::leave_);
BOTW_EXPORT(0x02577058, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025770a0, &DragonItemRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

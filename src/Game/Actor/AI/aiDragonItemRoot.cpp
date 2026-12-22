// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDragonItemRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

DragonItemRoot* DragonItemRoot::construct(DragonItemRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<DragonItemRoot*>(kOperatorNew, 0xccu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026dc4a8u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x100e3aacu);

    for (u32 off = 0x2cu; off <= 0x38u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    for (u32 off = 0x3cu; off <= 0x84u; off += 8u) {
        fieldAt<be<u32>>(self, off) = 0x10263a00u;
        fieldAt<be<u32>>(self, off + 4u) = 0x10263910u;
    }
    for (u32 off = 0x8cu; off <= 0x98u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    const u32 val_3870 = static_cast<u32>(botw::global_at<be<u32>, 0x100e3870u>());
    fieldAt<be<u32>>(self, 0xb4u) = val_3870;
    fieldAt<u8>(self, 0xb8u) = 0u;
    fieldAt<be<u32>>(self, 0xbcu) = val_3870;
    fieldAt<be<u32>>(self, 0xc0u) = val_3870;
    fieldAt<be<u32>>(self, 0xc4u) = val_3870;
    fieldAt<be<u32>>(self, 0xc8u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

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

bool DragonItemRoot::handleMessage_(const ksys::Message& msg) {
    if (msgType(msg) == 0x03000009u) {
        *rawPtr(mIsInsideObserverArea_a) = true;
        return true;
    }
    return false;
}

bool DragonItemRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048baf0u, 0x1048baecu, 0x100e3810u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b214u, 0x1048b218u, 0x100e3800u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e37f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e37e0u>>(type);
}

BOTW_EXPORT(0x02575414, &DragonItemRoot::construct);
BOTW_EXPORT(0x02576a08, &DragonItemRoot::loadParams_);

BOTW_EXPORT(0x0257566c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026dc51cu>);
BOTW_EXPORT(0x025756c0, &DragonItemRoot::init_);
BOTW_EXPORT(0x02576a04, &DragonItemRoot::leave_);
BOTW_EXPORT(0x02576c64, &DragonItemRoot::handleMessage_);
BOTW_EXPORT(0x02577058, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025770a0, &DragonItemRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

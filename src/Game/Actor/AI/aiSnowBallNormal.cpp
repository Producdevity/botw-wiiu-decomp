// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSnowBallNormal.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SnowBallNormal::loadParams_() {
    botw::abi::call<void>(0x02614fc8u, this); // uking::ai::FixableLiftable::loadParams_
    getStaticParam(&mScaleRate_s, "ScaleRate");
    getStaticParam(&mScaleMax_s, "ScaleMax");
    getStaticParam(&mCarryScaleLimit_s, "CarryScaleLimit");
    getStaticParam(&mSendSignalLinearVelTh_s, "SendSignalLinearVelTh");
    getStaticParam(&mSendSignalScaleTh_s, "SendSignalScaleTh");
    getStaticParam(&mScaleMin_s, "ScaleMin");
    getStaticParam(&mDeleteUnderWaterDepth_s, "DeleteUnderWaterDepth");
    getStaticParam(&mMaxImpulseMassRate_s, "MaxImpulseMassRate");
    getStaticParam(&mAttReturnOnOffset_s, "AttReturnOnOffset");
    getStaticParam(&mScaleIncreaseDistance_s, "ScaleIncreaseDistance");
    getStaticParam(&mItemDropSetScaleOffset_s, "ItemDropSetScaleOffset");
    getStaticParam(&mItemDropDeleteScaleOffset_s, "ItemDropDeleteScaleOffset");
    getStaticParam(&mMinImpulseRatio_s, "MinImpulseRatio");
}

bool SnowBallNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02614d6cu, this, heap);
}

void SnowBallNormal::leave_() { botw::abi::call<void>(0x02614fc4u, this); }

bool SnowBallNormal::handleMessage_(const ksys::Message& message) {
    if (msgType(message) == 0x03000009u) {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1015c3d0u>(""));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 1u) {
            botw::abi::call<void>(0x028e9bd0u, this);
            return true;
        }
    }
    return botw::abi::call<bool>(0x0261503cu, this, &message);
}

BOTW_EXPORT(0x028ea174, &SnowBallNormal::loadParams_);

BOTW_EXPORT(0x028e9880, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02614c9cu>);
BOTW_EXPORT(0x028e98d4, &SnowBallNormal::init_);
BOTW_EXPORT(0x028ea170, &SnowBallNormal::leave_);
BOTW_EXPORT(0x028ea350, &SnowBallNormal::handleMessage_);
BOTW_EXPORT(0x028ea510, &aiHandlePendingChildChange);

} // namespace uking::ai

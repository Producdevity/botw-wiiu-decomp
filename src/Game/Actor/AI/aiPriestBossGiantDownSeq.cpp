// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossGiantDownSeq.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossGiantDownSeq::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this); // base::loadParams_
    getStaticParam(&mRecoverIfAlreadyDown_s, "RecoverIfAlreadyDown");
    getStaticParam(&mIsUseRecover_s, "IsUseRecover");
    getStaticParam(&mHitGroundASName_s, "HitGroundASName");
    getAITreeVariable(&mKeepDistFromGround_a, "KeepDistFromGround");
    getAITreeVariable(&mIsActive_a, "IsActive");
    getAITreeVariable(&mIsArrivedAtDestination_a, "IsArrivedAtDestination");
    getAITreeVariable(&mDestinationPos_a, "DestinationPos");
}

bool PriestBossGiantDownSeq::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

bool PriestBossGiantDownSeq::handleAck_(const ksys::MessageAck& ack) {
    if (botw::abi::call<u32>(0x02b38decu, mSub44, &ack) == 0u)
        return false;
    mAckFlagAd = 1u;
    return true;
}

bool PriestBossGiantDownSeq::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d368u, 0x1048d36cu, 0x1013e524u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013e4c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013e4b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013e4a4u>>(type);
}

BOTW_EXPORT(0x0281de88, &PriestBossGiantDownSeq::loadParams_);

BOTW_EXPORT(0x0281d890, &PriestBossGiantDownSeq::init_);
BOTW_EXPORT(0x0281dff4, &PriestBossGiantDownSeq::handleAck_);
BOTW_EXPORT(0x0281e0cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0281e120, &PriestBossGiantDownSeq::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

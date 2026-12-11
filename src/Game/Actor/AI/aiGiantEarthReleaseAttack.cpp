// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGiantEarthReleaseAttack.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GiantEarthReleaseAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    *rawPtr(mIsArrivedAtDestination_a) = false;
    *rawPtr(mKeepDistFromGround_a) = static_cast<f32>(*rawPtr(mStartHeight_s));
    aiChangeChildRaw(this, rodataStr<0x101009f0u>("準備"));
}

void GiantEarthReleaseAttack::loadParams_() {
    botw::abi::call<void>(0x0258d154u, this); // uking::ai::EarthReleaseAttack::loadParams_
    getStaticParam(&mStartHeight_s, "StartHeight");
    getStaticParam(&mStartDistFromTarget_s, "StartDistFromTarget");
    getAITreeVariable(&mKeepDistFromGround_a, "KeepDistFromGround");
    getAITreeVariable(&mIsArrivedAtDestination_a, "IsArrivedAtDestination");
    getAITreeVariable(&mDestinationPos_a, "DestinationPos");
}

bool GiantEarthReleaseAttack::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0258ceecu, this, heap);
}

bool GiantEarthReleaseAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c1f0u, 0x1048c1f4u, 0x101009e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bbf0u, 0x1048bbf4u, 0x101009d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101009c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101009b0u>>(type);
}

BOTW_EXPORT(0x02652bd8, &GiantEarthReleaseAttack::enter_);
BOTW_EXPORT(0x02652cc0, &GiantEarthReleaseAttack::loadParams_);

BOTW_EXPORT(0x02652b80, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0258ca78u>);
BOTW_EXPORT(0x02652bd4, &GiantEarthReleaseAttack::init_);
BOTW_EXPORT(0x02652e28, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02652e70, &GiantEarthReleaseAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

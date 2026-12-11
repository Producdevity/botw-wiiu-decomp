// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiMotorcycleRoot.h"

namespace uking::ai {

bool MotorcycleRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ccdcu, 0x1048cce0u, 0x10129a80u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c5ecu, 0x1048c5f0u, 0x10129a70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10129a60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10129a50u>>(type);
}

bool MotorcycleRoot::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x026c0b10u, this, heap);
}

void MotorcycleRoot::leave_() {
    struct MotoMgrView {
        BOTW_PAD(0x00, 0xfe);
        u8 mFieldFE{};
        BOTW_PAD(0xff, 0x1);
        u8 mField100{};
    };
    BOTW_CHECK_OFFSET(MotoMgrView, mFieldFE, 0xfe);
    BOTW_CHECK_OFFSET(MotoMgrView, mField100, 0x100);

    botw::abi::call<void>(0x026c0db4u, this);
    auto* mgr = rawPtr(botw::global_at<gptr<MotoMgrView>, 0x104637c0u>());
    if (mgr && botw::abi::call<bool>(0x02a33ebcu, mgr, rawPtr(mActor)))
        mgr->mField100 = 0u;
    mgr->mFieldFE = 1u;
}

void MotorcycleRoot::loadParams_() {
    botw::abi::call<void>(0x026c0db8u, this); // base::loadParams_
    getStaticParam(&mInWaterRateForDisappear_s, "InWaterRateForDisappear");
    getStaticParam(&mDistanceToPlayerForDisappear_s, "DistanceToPlayerForDisappear");
    getStaticParam(&mNoiseEnergyEmpty_s, "NoiseEnergyEmpty");
    getStaticParam(&mNoiseNotRidden_s, "NoiseNotRidden");
    getStaticParam(&mNoiseThrottleClose_s, "NoiseThrottleClose");
    getStaticParam(&mNoiseThrottleOpen_s, "NoiseThrottleOpen");
    getStaticParam(&mForestFogRatioForDisappear_s, "ForestFogRatioForDisappear");
}

BOTW_EXPORT(0x02772bb0, &MotorcycleRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0276f818, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026c0abcu>);
BOTW_EXPORT(0x0276f86c, &MotorcycleRoot::init_);
BOTW_EXPORT(0x02771b1c, &MotorcycleRoot::leave_);
BOTW_EXPORT(0x02771b84, &MotorcycleRoot::loadParams_);

} // namespace uking::ai

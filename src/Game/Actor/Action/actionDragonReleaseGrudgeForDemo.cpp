// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonReleaseGrudgeForDemo.h"

namespace uking::action {

void DragonReleaseGrudgeForDemo::loadParams_() {
    botw::abi::call<void>(0x0216ec64u, this); // base::loadParams_
    getStaticParam(&mReleaseTime_s, "ReleaseTime");
    getStaticParam(&mHeadTransSmoothStartFrame_s, "HeadTransSmoothStartFrame");
    getStaticParam(&mHeadTransSmoothEndFrame_s, "HeadTransSmoothEndFrame");
    getStaticParam(&mHeadTransSmoothRate_s, "HeadTransSmoothRate");
    getStaticParam(&mHeadTransSmoothSklRootRate_s, "HeadTransSmoothSklRootRate");
}

bool DragonReleaseGrudgeForDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487fdcu, 0x10487fe0u, 0x10034a78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fd4u, 0x10487fd8u, 0x10034a68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fccu, 0x10487fd0u, 0x10034a58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10034a48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10034a38u>>(type);
}

bool DragonReleaseGrudgeForDemo::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0216e7a8u, this, heap);
}

BOTW_EXPORT(0x0216f1a0, &DragonReleaseGrudgeForDemo::init_);
BOTW_EXPORT(0x0216f550, &DragonReleaseGrudgeForDemo::loadParams_);

BOTW_EXPORT(0x0216f14c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0216e754u>);
BOTW_EXPORT(0x0216f8fc, &DragonReleaseGrudgeForDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

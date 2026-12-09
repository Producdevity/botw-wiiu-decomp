// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDomesticNormal.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void DomesticNormal::loadParams_() {
    botw::abi::call<void>(0x027f606cu, this); // uking::ai::PreyNormal::loadParams_
    getStaticParam(&mWaitFramesAfterRunMax_s, "WaitFramesAfterRunMax");
    getStaticParam(&mNumFailPathHomeFadeout_s, "NumFailPathHomeFadeout");
    getStaticParam(&mDistUntilReturnToHomePos_s, "DistUntilReturnToHomePos");
    getStaticParam(&mWaitFramesAfterRunMin_s, "WaitFramesAfterRunMin");
    getStaticParam(&mStaggerVelocityThreshold_s, "StaggerVelocityThreshold");
    getStaticParam(&mDistHomePosFadeout_s, "DistHomePosFadeout");
    getAITreeVariable(&mDomesticAnimalRailName_a, "DomesticAnimalRailName");
}

bool DomesticNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027f0ce8u, this, heap);
}

void DomesticNormal::leave_() { botw::abi::call<void>(0x027f5fa0u, this); }

bool DomesticNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ba74u, 0x1048ba70u, 0x100e1b18u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1a4u, 0x1048b1a8u, 0x100e1af8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e1ae8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e1ad8u>>(type);
}

BOTW_EXPORT(0x02569f00, &DomesticNormal::loadParams_);

BOTW_EXPORT(0x025691c4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027f0bf0u>);
BOTW_EXPORT(0x02569218, &DomesticNormal::init_);
BOTW_EXPORT(0x02569efc, &DomesticNormal::leave_);
BOTW_EXPORT(0x0256a320, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0256a370, &DomesticNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

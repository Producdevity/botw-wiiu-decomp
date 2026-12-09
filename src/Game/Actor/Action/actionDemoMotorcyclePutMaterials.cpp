// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoMotorcyclePutMaterials.h"

namespace uking::action {

bool DemoMotorcyclePutMaterials::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e74u, 0x10486e70u, 0x1000c244u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000c234u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000c224u>>(type);
}

bool DemoMotorcyclePutMaterials::init_(sead::Heap* heap) { return true; }

void DemoMotorcyclePutMaterials::loadParams_() {
    getStaticParam(&mCloseSaddleFramesSincePut_s, "CloseSaddleFramesSincePut");
    getStaticParam(&mFinishCookFramesSincePut_s, "FinishCookFramesSincePut");
    getStaticParam(&mCloseSaddleFramesSincePutFairy_s, "CloseSaddleFramesSincePutFairy");
    getStaticParam(&mFinishCookFramesSincePutFairy_s, "FinishCookFramesSincePutFairy");
}

BOTW_EXPORT(0x020736f4, &DemoMotorcyclePutMaterials::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02072040, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02072094, &DemoMotorcyclePutMaterials::init_);
BOTW_EXPORT(0x02072fe4, &DemoMotorcyclePutMaterials::loadParams_);

} // namespace uking::action

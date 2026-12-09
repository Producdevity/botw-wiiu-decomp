// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMotorcycleAppear.h"

namespace uking::action {

bool MotorcycleAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048705cu, 0x10487060u, 0x1000f58cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000f57cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000f56cu>>(type);
}

bool MotorcycleAppear::init_(sead::Heap* heap) { return true; }

void MotorcycleAppear::loadParams_() {
    getStaticParam(&mHideFrames_s, "HideFrames");
    getStaticParam(&mModelWarpEffectFrames_s, "ModelWarpEffectFrames");
    getStaticParam(&mEndFrames_s, "EndFrames");
}

BOTW_EXPORT(0x0208316c, &MotorcycleAppear::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02082bc0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02082c14, &MotorcycleAppear::init_);
BOTW_EXPORT(0x02082fe4, &MotorcycleAppear::loadParams_);

} // namespace uking::action

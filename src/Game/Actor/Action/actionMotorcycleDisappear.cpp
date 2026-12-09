// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMotorcycleDisappear.h"

namespace uking::action {

void MotorcycleDisappear::loadParams_() {
    getStaticParam(&mModelWarpEffectFrames_s, "ModelWarpEffectFrames");
    getDynamicParam(&mDisappearEffectName_d, "DisappearEffectName");
}

bool MotorcycleDisappear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487064u, 0x10487068u, 0x1000f744u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000f734u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000f724u>>(type);
}

BOTW_EXPORT(0x020832d4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02083698, &MotorcycleDisappear::loadParams_);
BOTW_EXPORT(0x02083ac8, &MotorcycleDisappear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

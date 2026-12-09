// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceSetPlayerRestartPosAngle.h"

namespace uking::action {

void ForceSetPlayerRestartPosAngle::loadParams_() {
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mAnchorName_d, "AnchorName");
}

bool ForceSetPlayerRestartPosAngle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048879cu, 0x104887a0u, 0x1004a664u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004a654u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004a644u>>(type);
}

BOTW_EXPORT(0x021e0e4c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e11e8, &ForceSetPlayerRestartPosAngle::loadParams_);
BOTW_EXPORT(0x021e1ad8, &ForceSetPlayerRestartPosAngle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

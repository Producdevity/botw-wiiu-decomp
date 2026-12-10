// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoForceSetPlayerSavePosAngle.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void DemoForceSetPlayerSavePosAngle::loadParams_() {
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mAnchorName_d, "AnchorName");
}

bool DemoForceSetPlayerSavePosAngle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e30u, 0x10487e34u, 0x100302acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003029cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003028cu>>(type);
}

bool DemoForceSetPlayerSavePosAngle::oneShot_() {
    detail::vcallAt<void>(this, 0xc, 0x104);
    return true;
}

BOTW_EXPORT(0x02157948, &DemoForceSetPlayerSavePosAngle::oneShot_);
BOTW_EXPORT(0x021578f4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02157980, &DemoForceSetPlayerSavePosAngle::loadParams_);
BOTW_EXPORT(0x021582f8, &DemoForceSetPlayerSavePosAngle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

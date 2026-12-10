// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkDrownTimer.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkDrownTimer::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
}

bool ForkDrownTimer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a44u, 0x10488a48u, 0x10050de8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10050dd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10050dc8u>>(type);
}

void ForkDrownTimer::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x021fdbd8, &ForkDrownTimer::enter_);
BOTW_EXPORT(0x021fdaa8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021fdd98, &ForkDrownTimer::loadParams_);
BOTW_EXPORT(0x021fdf0c, &ForkDrownTimer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKorokTargetWait.h"

namespace uking::action {

bool KorokTargetWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489890u, 0x10489894u, 0x10076440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10076430u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10076420u>>(type);
}

void KorokTargetWait::loadParams_() {
    getStaticParam(&mSpeedDecreRate_s, "SpeedDecreRate");
    getDynamicParam(&mDynStopTime_d, "DynStopTime");
}

BOTW_EXPORT(0x022ca354, &KorokTargetWait::loadParams_);
BOTW_EXPORT(0x022ca254, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022ca974, &KorokTargetWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

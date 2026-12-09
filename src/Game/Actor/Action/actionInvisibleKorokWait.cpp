// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionInvisibleKorokWait.h"

namespace uking::action {

void InvisibleKorokWait::loadParams_() {
    getStaticParam(&mSpeedDecreRate_s, "SpeedDecreRate");
    getDynamicParam(&mDynStopTime_d, "DynStopTime");
}

bool InvisibleKorokWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104896c0u, 0x104896c4u, 0x10072760u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10072750u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10072740u>>(type);
}

BOTW_EXPORT(0x022ac864, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022ac964, &InvisibleKorokWait::loadParams_);
BOTW_EXPORT(0x022acd9c, &InvisibleKorokWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

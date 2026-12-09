// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventChangeShadowNearAndFar.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventChangeShadowNearAndFar::loadParams_() {
    getDynamicParam(&mManualNearValue_d, "ManualNearValue");
    getDynamicParam(&mManualFarValue_d, "ManualFarValue");
    getDynamicParam(&mIsNearSetManual_d, "IsNearSetManual");
    getDynamicParam(&mIsFarSetManual_d, "IsFarSetManual");
}

bool EventChangeShadowNearAndFar::init_(sead::Heap* heap) { return true; }

void EventChangeShadowNearAndFar::enter_(ksys::act::ai::InlineParamPack* params) {}

void EventChangeShadowNearAndFar::leave_() {}

bool EventChangeShadowNearAndFar::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f0cu, 0x10486f10u, 0x1000d6a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000d694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000d684u>>(type);
}

BOTW_EXPORT(0x0207871c, &EventChangeShadowNearAndFar::loadParams_);

BOTW_EXPORT(0x020785b8, &constructAction<EventChangeShadowNearAndFar, 0x1000d6fcu>);
BOTW_EXPORT(0x02078648, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0207869c, &EventChangeShadowNearAndFar::init_);
BOTW_EXPORT(0x020786a4, &EventChangeShadowNearAndFar::enter_);
BOTW_EXPORT(0x02078718, &EventChangeShadowNearAndFar::leave_);
BOTW_EXPORT(0x02079038, &EventChangeShadowNearAndFar::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

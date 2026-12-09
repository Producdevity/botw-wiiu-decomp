// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetYfogRatio.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventSetYfogRatio::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488588u, 0x1048858cu, 0x10043824u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10043814u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10043804u>>(type);
}

bool EventSetYfogRatio::init_(sead::Heap* heap) { return true; }

void EventSetYfogRatio::enter_(ksys::act::ai::InlineParamPack* params) {}

void EventSetYfogRatio::leave_() {}

void EventSetYfogRatio::loadParams_() { getDynamicParam(&mYfogRatio_d, "YfogRatio"); }

BOTW_EXPORT(0x021c3818, &EventSetYfogRatio::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021c32e8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021c333c, &EventSetYfogRatio::init_);
BOTW_EXPORT(0x021c3344, &EventSetYfogRatio::enter_);
BOTW_EXPORT(0x021c33f8, &EventSetYfogRatio::leave_);
BOTW_EXPORT(0x021c33fc, &EventSetYfogRatio::loadParams_);

BOTW_EXPORT(0x021c327c, &constructAction<EventSetYfogRatio, 0x10043848u>);

} // namespace uking::action

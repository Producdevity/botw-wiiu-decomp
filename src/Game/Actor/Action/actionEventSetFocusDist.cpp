// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetFocusDist.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventSetFocusDist::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488530u, 0x10488534u, 0x10042bbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10042bacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10042b9cu>>(type);
}

bool EventSetFocusDist::init_(sead::Heap* heap) { return true; }

void EventSetFocusDist::enter_(ksys::act::ai::InlineParamPack* params) {}

void EventSetFocusDist::leave_() {}

void EventSetFocusDist::loadParams_() { getDynamicParam(&mFocusDist_d, "FocusDist"); }

BOTW_EXPORT(0x021bead0, &EventSetFocusDist::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021be5c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021be618, &EventSetFocusDist::init_);
BOTW_EXPORT(0x021be620, &EventSetFocusDist::enter_);
BOTW_EXPORT(0x021be6b0, &EventSetFocusDist::leave_);
BOTW_EXPORT(0x021be6b4, &EventSetFocusDist::loadParams_);

BOTW_EXPORT(0x021be558, &constructAction<EventSetFocusDist, 0x10042be0u>);

} // namespace uking::action

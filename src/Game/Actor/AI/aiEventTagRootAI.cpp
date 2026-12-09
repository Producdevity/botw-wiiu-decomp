// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEventTagRootAI.h"

namespace uking::ai {

bool EventTagRootAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049019cu, 0x10492954u, 0x1029c9acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1029c99cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029c98cu>>(type);
}

bool EventTagRootAI::init_(sead::Heap* heap) { return true; }

void EventTagRootAI::leave_() {}

void EventTagRootAI::loadParams_() {
    getMapUnitParam(&mLaunchEventByOnSignal_m, "LaunchEventByOnSignal");
    getMapUnitParam(&mLaunchEventByOffSignal_m, "LaunchEventByOffSignal");
    getMapUnitParam(&mIsEndlessEvent_m, "IsEndlessEvent");
    getMapUnitParam(&mEventFlowName_m, "EventFlowName");
    getMapUnitParam(&mEventFlowEntryName_m, "EventFlowEntryName");
}

BOTW_EXPORT(0x03272cd4, &EventTagRootAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03271c2c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x03271c80, &EventTagRootAI::init_);
BOTW_EXPORT(0x03272450, &EventTagRootAI::leave_);
BOTW_EXPORT(0x03272454, &EventTagRootAI::loadParams_);

} // namespace uking::ai

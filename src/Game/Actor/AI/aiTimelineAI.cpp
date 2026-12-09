// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTimelineAI.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void TimelineAI::loadParams_() {
    getStaticParam(&mIntervalToCheckSchedule_s, "IntervalToCheckSchedule");
}

bool TimelineAI::init_(sead::Heap* heap) { return true; }

void TimelineAI::leave_() {}

bool TimelineAI::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b304u, 0x1048b308u, 0x1029d7f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1029d7e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029d7d8u>>(type);
}

BOTW_EXPORT(0x03277204, &TimelineAI::loadParams_);

BOTW_EXPORT(0x03276d5c, &TimelineAI::init_);
BOTW_EXPORT(0x03277200, &TimelineAI::leave_);
BOTW_EXPORT(0x0327744c, &TimelineAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03277508, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

BOTW_EXPORT(0x03276cf0, (&constructAiZero<TimelineAI, kAiCtor, 0x1029d844u>));

} // namespace uking::ai

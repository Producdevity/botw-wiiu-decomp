// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTimeControlTagRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool TimeControlTagRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e040u, 0x1048e044u, 0x1016a5e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016a5d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016a5c0u>>(type);
}

bool TimeControlTagRoot::init_(sead::Heap* heap) { return true; }

void TimeControlTagRoot::leave_() {}

void TimeControlTagRoot::loadParams_() {
    getMapUnitParam(&mStartTime_m, "StartTime");
    getMapUnitParam(&mEndTime_m, "EndTime");
    getMapUnitParam(&mStartTimeMinute_m, "StartTimeMinute");
    getMapUnitParam(&mEndTimeMinute_m, "EndTimeMinute");
    getMapUnitParam(&mIsDirectTime_m, "IsDirectTime");
    getMapUnitParam(&mIsMorningA_m, "IsMorningA");
    getMapUnitParam(&mIsMorningB_m, "IsMorningB");
    getMapUnitParam(&mIsNoonA_m, "IsNoonA");
    getMapUnitParam(&mIsNoonB_m, "IsNoonB");
    getMapUnitParam(&mIsEveningA_m, "IsEveningA");
    getMapUnitParam(&mIsEveningB_m, "IsEveningB");
    getMapUnitParam(&mIsNightA_m, "IsNightA");
    getMapUnitParam(&mIsNightB_m, "IsNightB");
}

BOTW_EXPORT(0x02935900, &TimeControlTagRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029350a4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029350f8, &TimeControlTagRoot::init_);
BOTW_EXPORT(0x02935654, &TimeControlTagRoot::leave_);
BOTW_EXPORT(0x02935658, &TimeControlTagRoot::loadParams_);

BOTW_EXPORT(0x02934ff0, (&constructAiZero<TimeControlTagRoot, kAiCtor, 0x1016a6c0u>));

} // namespace uking::ai

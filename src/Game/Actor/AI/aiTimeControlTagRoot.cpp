// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTimeControlTagRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include <cstring>

namespace uking::ai {

namespace {

struct TimeControlActorView {
    BOTW_PAD(0x00, 0x40c);
    u8 mMapUnitParam40C[0x10]{};
};
BOTW_CHECK_OFFSET(TimeControlActorView, mMapUnitParam40C, 0x40c);

u8 rawBoolByte(gptr<const be<bool>> ptr) {
    u8 v = 0u;
    std::memcpy(&v, rawPtr(ptr), 1);
    return v;
}

void readTagId(void* actor) {
    auto* view = reinterpret_cast<TimeControlActorView*>(actor);
    botw::GuestLocal<be<s32>> idOut;
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1016a60cu));
    botw::abi::call<void>(0x03420f1cu, view->mMapUnitParam40C, idOut.ptr(), key.ptr());
}

} // namespace

bool TimeControlTagRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e040u, 0x1048e044u, 0x1016a5e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016a5d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016a5c0u>>(type);
}

bool TimeControlTagRoot::init_(sead::Heap* heap) { return true; }

void TimeControlTagRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const u32 startTime = static_cast<u32>(static_cast<s32>(*mStartTime_m));
    const u32 endTime = static_cast<u32>(static_cast<s32>(*mEndTime_m));
    const bool isDirect = rawBoolByte(mIsDirectTime_m) != 0u;

    const auto anyPeriodEnabled = [&]() {
        const u8 combined = rawBoolByte(mIsMorningA_m) | rawBoolByte(mIsMorningB_m) |
                            rawBoolByte(mIsNoonA_m) | rawBoolByte(mIsNoonB_m) |
                            rawBoolByte(mIsEveningA_m) | rawBoolByte(mIsEveningB_m) |
                            rawBoolByte(mIsNightA_m) | rawBoolByte(mIsNightB_m);
        return combined != 0u;
    };

    if (isDirect) {
        if (startTime == endTime)
            readTagId(rawPtr(mActor));
        if (anyPeriodEnabled())
            readTagId(rawPtr(mActor));
    } else {
        if (startTime != endTime)
            readTagId(rawPtr(mActor));
        if (!anyPeriodEnabled())
            readTagId(rawPtr(mActor));
    }

    const bool isOn = botw::abi::call<s32>(0x02935100u, this) != 0;
    aiChangeChildRaw(this, isOn ? rodataStr<0x1016a60fu>("On") : rodataStr<0x1016a608u>("Off"),
                     nullptr);
}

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
BOTW_EXPORT(0x02935390, &TimeControlTagRoot::enter_);
BOTW_EXPORT(0x02935654, &TimeControlTagRoot::leave_);
BOTW_EXPORT(0x02935658, &TimeControlTagRoot::loadParams_);

BOTW_EXPORT(0x02934ff0, (&constructAiZero<TimeControlTagRoot, kAiCtor, 0x1016a6c0u>));

} // namespace uking::ai

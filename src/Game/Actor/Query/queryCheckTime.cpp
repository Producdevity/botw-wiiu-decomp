// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckTime.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/Action/worldMgrView.h"

namespace uking::query {

namespace detail = uking::action::detail;

namespace {

s32 getCurrentHour(const action::WorldMgrView& world_mgr) {
    return botw::abi::call<s32>(0x0365e214u, world_mgr.getSubMgr(0));
}

s32 getCurrentMinute(const action::WorldMgrView& world_mgr) {
    constexpr s32 kTimeOffset = 0x98;
    constexpr f32 kPrecision = 1000.0f;
    constexpr f32 kDegreesPerHour = 15.0f;
    constexpr f32 kMinutesPerHour = 60.0f;
    // The time of the day is an angle: 360 degrees are 24 hours.
    const f32 angle = detail::readField<f32>(world_mgr.getSubMgr(0), kTimeOffset);
    const s32 angle_in_hour =
        actor::toInt(angle * kPrecision) % static_cast<s32>(kDegreesPerHour * kPrecision);
    return actor::toInt(static_cast<f32>(angle_in_hour) / kPrecision / kDegreesPerHour *
                        kMinutesPerHour);
}

} // namespace

void CheckTime::loadParams() {
    getDynamicParam(&mHour, "Hour");
    getDynamicParam(&mMinute, "Minute");
    getDynamicParam(&mConditionType, "ConditionType");
}

void CheckTime::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Hour");
    loadInt(arg.param_accessor, "Minute");
    loadString(arg.param_accessor, "ConditionType");
}

s32 CheckTime::doQuery() {
    constexpr u32 kGreaterOrEqual = 0x10196558u;
    constexpr u32 kLessOrEqual = 0x1019655bu;
    const auto* world_mgr = action::getWorldMgr();
    if (world_mgr == nullptr)
        return 0;
    const s32 hour = *mHour;
    const s32 minute = *mMinute;

    botw::GuestLocal<sead::SafeString> greater_or_equal(
        sead::SafeString::fromGuestAddr(kGreaterOrEqual));
    if (mConditionType.isEqual(*greater_or_equal)) {
        if (getCurrentHour(*world_mgr) > hour)
            return 1;
        return getCurrentHour(*world_mgr) == hour && getCurrentMinute(*world_mgr) >= minute ? 1 : 0;
    }

    botw::GuestLocal<sead::SafeString> less_or_equal(sead::SafeString::fromGuestAddr(kLessOrEqual));
    if (mConditionType.isEqual(*less_or_equal)) {
        if (getCurrentHour(*world_mgr) < hour)
            return 1;
        return getCurrentHour(*world_mgr) == hour && getCurrentMinute(*world_mgr) <= minute ? 1 : 0;
    }
    return 0;
}

BOTW_EXPORT_OVERLOAD(0x02a7c2ec, void (CheckTime::*)(const evfl::QueryArg&),
                     &CheckTime::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a7c394, void (CheckTime::*)(), &CheckTime::loadParams);
BOTW_EXPORT(0x02a7bf34, &CheckTime::doQuery);

} // namespace uking::query

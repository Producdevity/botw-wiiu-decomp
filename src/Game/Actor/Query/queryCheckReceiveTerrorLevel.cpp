// Verified against Wii U v208.
#include "Game/Actor/Query/queryCheckReceiveTerrorLevel.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::query {

namespace detail = uking::action::detail;

namespace {

/// Strongest terror that the actor notices, or null.
const void* getReceivedTerror(void* awareness) {
    constexpr s32 kTerrorSensor = 0x1cc;
    auto* sensor = detail::readPtr(awareness, kTerrorSensor);
    if (detail::readField<s32>(sensor, 0) <= 0)
        return nullptr;
    return botw::abi::call<const void*>(0x03178318u, sensor, 0);
}

} // namespace

s32 CheckReceiveTerrorLevel::doQuery() {
    constexpr s32 kTerrorSensor = 0x1cc;
    constexpr s32 kLevel = 0x98;
    constexpr u32 kMaxLevel = 5;
    auto* awareness = detail::ptrOf(actor::actorView(mActor)->mAwareness);
    if (awareness == nullptr || detail::readPtr(awareness, kTerrorSensor) == nullptr)
        return 0;
    const auto* terror = getReceivedTerror(awareness);
    if (terror == nullptr)
        return 0;
    const s32 level = actor::toInt(detail::readField<f32>(terror, kLevel));
    return static_cast<u32>(level) <= kMaxLevel ? level : 0;
}

BOTW_EXPORT(0x02a75560, &CheckReceiveTerrorLevel::doQuery);

} // namespace uking::query

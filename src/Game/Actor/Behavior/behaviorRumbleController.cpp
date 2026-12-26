// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorRumbleController.h"

#include <algorithm>

#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

namespace {
constexpr f32 kLongestRepeatedPattern = 3.0f;

/// Value of an animation event together with its length in frames.
struct ASEventValue {
    sead::SafeString mName = sead::SafeString::fromGuestAddr(0x10263a00u);
    be<f32> mLength;
    BOTW_PAD(0x0c, 4);
};
BOTW_CHECK_SIZE(ASEventValue, 0x10);

bool isEventActive(void* as_list, u32 event_type, ASEventValue* value, u32 filter_function) {
    botw::GuestLocal<MemberFunction> filter(MemberFunction{filter_function});
    return botw::abi::call<u32>(0x0370f4fcu, as_list, event_type, value, filter.ptr(), 1u) != 0u;
}

void playRumble(s32 pattern, s32 count) {
    botw::GuestLocal<be<s32>> pattern_arg(pattern);
    botw::abi::call<void>(0x02daa580u, detail::readGlobalPtr(0x10463fe8u), pattern_arg.ptr(),
                          count);
}

s32 toFlooredInt(f32 value) {
    const auto truncated = toInt(value);
    return static_cast<f32>(truncated) != value && value < 0.0f ? truncated - 1 : truncated;
}
} // namespace

s32 RumbleController::getPattern_(const sead::SafeString& strength, bool continuous) const {
    botw::GuestLocal<sead::SafeString> large(sead::SafeString::fromGuestAddr(0x1017fbe0u));
    if (strength.isEqual(*large))
        return continuous ? 5 : 2;

    botw::GuestLocal<sead::SafeString> middle(sead::SafeString::fromGuestAddr(0x1017fbe8u));
    if (strength.isEqual(*middle))
        return continuous ? 4 : 1;

    return continuous ? 3 : 0;
}

void RumbleController::calc() {
    static constexpr u32 kContinuousEventType = 50u;
    static constexpr u32 kSingleEventType = 86u;

    auto* as_list = detail::ptrOf(actorView(mActor)->mASList);
    if (as_list == nullptr || getDeltaTime() < 1.0f)
        return;

    botw::GuestLocal<ASEventValue> continuous;
    if (isEventActive(as_list, kContinuousEventType, continuous.ptr(), 0x03716640u)) {
        botw::GuestLocal<be<s32>> pattern(getPattern_(continuous->mName, true));
        if (reducePatternByDistance_(pattern.ptr())) {
            botw::GuestLocal<be<s32>> pattern_arg(static_cast<s32>(*pattern));
            const f32 pattern_length = botw::abi::call<f32>(
                0x02dab7a8u, detail::readGlobalPtr(0x10463fe8u), pattern_arg.ptr());
            const auto frame_rate =
                static_cast<f32>(detail::readField<u32>(detail::readGlobalPtr(0x1047c258u), 0xe8));
            const f32 event_length = static_cast<f32>(continuous->mLength) / frame_rate;
            const s32 count = std::max(toFlooredInt(event_length / pattern_length), 1);
            if (pattern_length > kLongestRepeatedPattern || !(pattern_length > 0.0f)) {
                playRumble(*pattern, 1);
            } else {
                const auto max_count = toInt(kLongestRepeatedPattern / pattern_length);
                playRumble(*pattern, std::min(count, max_count));
            }
        }
        detail::vcallAt<void>(detail::ptrOf(mActor), ActorView::kVtableOffset, 0x35c);
    }

    botw::GuestLocal<ASEventValue> single;
    if (isEventActive(as_list, kSingleEventType, single.ptr(), 0x037165dcu)) {
        botw::GuestLocal<be<s32>> pattern(getPattern_(single->mName, false));
        if (reducePatternByDistance_(pattern.ptr()))
            playRumble(*pattern, 1);
    }
}

struct RumbleControllerExports : RumbleController {
    static constexpr auto kGetPattern = &RumbleControllerExports::getPattern_;
};

BOTW_EXPORT(0x029d0ab8, RumbleControllerExports::kGetPattern);
BOTW_EXPORT(0x029d0e88, &RumbleController::calc);

} // namespace uking::behavior

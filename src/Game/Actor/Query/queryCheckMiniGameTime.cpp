// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckMiniGameTime.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct FixedString128Local {
    gptr<char> mStringTop;
    gptr<const void> mVtable;
    be<s32> mBufferSize;
    char mBuffer[128];

    void init() {
        mStringTop = gptr<char>::from_raw(botw::host_to_guest(mBuffer));
        mVtable = gptr<const void>::from_raw(0x10263950u);
        mBufferSize = 128;
        botw::abi::call<void>(0x030b0fbcu, this);
        *mStringTop = '\0';
        mVtable = gptr<const void>::from_raw(0x10191c40u);
    }
};
BOTW_CHECK_SIZE(FixedString128Local, 0x8c);
#endif
} // namespace

s32 CheckMiniGameTime::doQuery() {
#if BOTW_GUEST_LAYOUT
    const s32 minute = static_cast<s32>(*mMinute) % 100;
    const s32 second = static_cast<s32>(*mSecond) % 60;
    const s32 target_ms = minute * 60000 + second * 1000;
    const u32 cond = static_cast<u32>(static_cast<s32>(*mConditionType));
    void* mgr = static_cast<void*>(*botw::guest_to_host<gptr<void>>(0x1046d6c8u));

    switch (cond) {
    case 0:
        return botw::abi::call<s32>(0x032bd7f4u, mgr) > target_ms ? 1 : 0;
    case 1:
        return botw::abi::call<s32>(0x032bd7f4u, mgr) >= target_ms ? 1 : 0;
    case 2:
        return botw::abi::call<s32>(0x032bd7f4u, mgr) < target_ms ? 1 : 0;
    case 3:
        return botw::abi::call<s32>(0x032bd7f4u, mgr) <= target_ms ? 1 : 0;
    case 4:
        return botw::abi::call<u32>(0x032bd7f4u, mgr) == static_cast<u32>(target_ms) ? 1 : 0;
    default: {
        botw::GuestLocal<FixedString128Local> s1;
        s1->init();
        botw::GuestLocal<FixedString128Local> s2;
        s2->init();
        botw::abi::call<void>(0x031f6aa0u, static_cast<void*>(mActor), s1.ptr(), s2.ptr());
        botw::GuestLocal<FixedString128Local> s3;
        s3->init();
        botw::abi::call<void>(0x031f6c6cu, static_cast<void*>(mActor), s3.ptr());
        return 0;
    }
    }
#else
    return 0;
#endif
}

void CheckMiniGameTime::loadParams() {
    getDynamicParam(&mMinute, "Minute");
    getDynamicParam(&mSecond, "Second");
    getDynamicParam(&mConditionType, "ConditionType");
}

void CheckMiniGameTime::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Minute");
    loadInt(arg.param_accessor, "Second");
    loadInt(arg.param_accessor, "ConditionType");
}

BOTW_EXPORT(0x02a6877c, &CheckMiniGameTime::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a6897c, void (CheckMiniGameTime::*)(const evfl::QueryArg&),
                     &CheckMiniGameTime::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a68a24, void (CheckMiniGameTime::*)(), &CheckMiniGameTime::loadParams);

} // namespace uking::query

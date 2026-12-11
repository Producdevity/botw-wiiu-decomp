// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckGetDemoTypeFromArg.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct LastTryItemView {
    BOTW_PAD(0x00, 0x15);
    u8 mValid;
    BOTW_PAD(0x16, 0x02);
    sead::SafeString mItemName;
};
BOTW_CHECK_OFFSET(LastTryItemView, mValid, 0x15);
BOTW_CHECK_OFFSET(LastTryItemView, mItemName, 0x18);
#endif
} // namespace

s32 CheckGetDemoTypeFromArg::doQuery() {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kHash2 = 0x7025851au;
    constexpr u32 kHash1 = 0x1c0c8d23u;
    if (*reinterpret_cast<const u8*>(static_cast<const void*>(mUseLastTryGetItemName)) != 0u) {
        auto* mgr = static_cast<void*>(*botw::guest_to_host<const gptr<void>>(0x10469978u));
        if (mgr != nullptr) {
            auto* item = botw::abi::call<LastTryItemView*>(0x02ebf658u, mgr);
            if (item->mValid != 0u) {
                if (botw::abi::call<s32>(0x033949bcu, &item->mItemName, kHash2) != 0)
                    return 2;
                if (botw::abi::call<s32>(0x033949bcu, &item->mItemName, kHash1) != 0)
                    return 1;
                return 0;
            }
        }
    }
    const auto target_str = *reinterpret_cast<const gptr<const u8>*>(&mCheckTargetActorName);
    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    if (*static_cast<const u8*>(target_str) == nul) {
        if (!mActor)
            return 0;
        if (botw::abi::call<s32>(0x03394870u, static_cast<void*>(mActor), kHash2) != 0)
            return 2;
        if (botw::abi::call<s32>(0x03394870u, static_cast<void*>(mActor), kHash1) != 0)
            return 1;
        return 0;
    }
    if (botw::abi::call<s32>(0x033949bcu, &mCheckTargetActorName, kHash2) != 0)
        return 2;
    if (botw::abi::call<s32>(0x033949bcu, &mCheckTargetActorName, kHash1) != 0)
        return 1;
    return 0;
#else
    return 0;
#endif
}

void CheckGetDemoTypeFromArg::loadParams() {
    getDynamicParam(&mUseLastTryGetItemName, "UseLastTryGetItemName");
    getDynamicParam(&mCheckTargetActorName, "CheckTargetActorName");
}

void CheckGetDemoTypeFromArg::loadParams(const evfl::QueryArg& arg) {
    loadBool(arg.param_accessor, "UseLastTryGetItemName");
    loadString(arg.param_accessor, "CheckTargetActorName");
}

BOTW_EXPORT(0x02a61aa0, &CheckGetDemoTypeFromArg::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a61c10, void (CheckGetDemoTypeFromArg::*)(const evfl::QueryArg&),
                     &CheckGetDemoTypeFromArg::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a61c98, void (CheckGetDemoTypeFromArg::*)(),
                     &CheckGetDemoTypeFromArg::loadParams);

} // namespace uking::query

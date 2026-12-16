// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckCookResultStatus.h"

#include "Game/Cooking/cookManager.h"

namespace uking::query {

s32 CheckCookResultStatus::doQuery() {
#if BOTW_GUEST_LAYOUT
    void* mgr = *botw::guest_to_host<gptr<void>>(0x10464048u);
    if (!mgr)
        return 0;

    botw::GuestLocal<CookItem> item;
    item->actor_name.mStringTop = item->actor_name.mBuffer;
    item->actor_name.mVtable = gptr<const void>::from_raw(0x10263950u);
    item->actor_name.mBufferSize = 64;
    botw::abi::call<void>(0x030b0fbcu, &item->actor_name);
    item->actor_name.mVtable = gptr<const void>::from_raw(0x1018bae8u);

    botw::GuestLocal<sead::SafeString> empty(gptr<const char>::from_raw(0x1018bad4u));
    const u32 fn1 = *botw::guest_to_host<be<u32>>(empty->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(fn1, empty.ptr());
    if (item->actor_name.mStringTop.raw() != empty->mStringTop.raw()) {
        const u32 fn2 = *botw::guest_to_host<be<u32>>(empty->mVtable.raw() + 0x1cu);
        botw::abi::call<void>(fn2, empty.ptr());
        const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
        const char* src = empty->cstr();
        s32 len = 0;
        while (static_cast<u8>(src[len]) != nul) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        }
        const s32 buf_sz = static_cast<s32>(item->actor_name.mBufferSize);
        if (len >= buf_sz)
            len = buf_sz - 1;
        botw::abi::call<void>(0x04004fd0u, item->actor_name.mBuffer, src, len, 0);
        item->actor_name.mBuffer[len] = static_cast<char>(nul);
    }

    item->actor_name.mVtable = gptr<const void>::from_raw(0x1018bb18u);
    botw::abi::call<void>(0x0420cbd8u, &item->ingredients[0], 5u, 0x4cu, 0x02a4e598u);
    item->life_recover = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1018bd3cu));
    item->effect_time = 0;
    item->sell_price = 0;
    botw::abi::call<void>(0x0420cbd8u, &item->effect_id, 1u, 8u, 0x02a4e7c0u);
    item->is_crit = false;

    botw::abi::call<void>(0x02dbb358u, mgr, item.ptr());

    s32 result = 0;
    const u32 check_type = static_cast<u32>(*mCheckType);
    if (check_type == 0u) {
        if (botw::abi::call<s32>(0x033949bcu, &item->actor_name, 0x79d08644u) == 0)
            result = 1;
    } else if (check_type == 1u) {
        if (static_cast<bool>(item->is_crit))
            result = 1;
    }

    botw::abi::call<void>(0x0420cd64u, &item->ingredients[0], 5u, 0x4cu, 0x02a4e4b0u, 0u, 0u);
    return result;
#else
    return 0;
#endif
}

void CheckCookResultStatus::loadParams() {
    getDynamicParam(&mCheckType, "CheckType");
    getAITreeVariable(&mCurrentCookResultHolder, "CurrentCookResultHolder");
}

void CheckCookResultStatus::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CheckType");
}

BOTW_EXPORT(0x02a4da80, &CheckCookResultStatus::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a4dcb8, void (CheckCookResultStatus::*)(const evfl::QueryArg&),
                     &CheckCookResultStatus::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a4dcfc, void (CheckCookResultStatus::*)(),
                     &CheckCookResultStatus::loadParams);

} // namespace uking::query

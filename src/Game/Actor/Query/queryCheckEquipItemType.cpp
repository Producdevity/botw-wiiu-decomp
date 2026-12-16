// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckEquipItemType.h"

namespace uking::query {

s32 CheckEquipItemType::doQuery() {
#if BOTW_GUEST_LAYOUT
    void* info = *botw::guest_to_host<gptr<void>>(0x1046ca84u);
    if (!info)
        return 4;

    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    if (static_cast<u8>(mCheckTargetActorName.cstr()[0]) == nul) {
        void* actor = static_cast<void*>(mActor);
        const auto* name = botw::abi::call<const sead::SafeString*>(0x03798bf0u, actor);
        const s32 res = botw::abi::call<s32>(0x02a58134u, this, name);
        if (res != 4)
            return res;

        botw::GuestLocal<sead::FixedSafeString<64>> buf;
        buf->mStringTop = buf->mBuffer;
        buf->mVtable = gptr<const void>::from_raw(0x10263950u);
        buf->mBufferSize = 64;
        botw::abi::call<void>(0x030b0fbcu, buf.ptr());
        buf->mBuffer[0] = static_cast<char>(nul);
        buf->mVtable = gptr<const void>::from_raw(0x1018e0e0u);

        if (botw::abi::call<s32>(0x0339c4b4u, buf.ptr(), actor) == 0)
            return 4;

        botw::GuestLocal<gptr<const char>> out_str{gptr<const char>::from_raw(0u)};
        const u32 assure = *botw::guest_to_host<be<u32>>(buf->mVtable.raw() + 0x1cu);
        botw::abi::call<void>(assure, buf.ptr());
        botw::abi::call<void>(0x0310f1a0u, info, out_str.ptr(), buf->cstr());
        if (!static_cast<const void*>(*out_str))
            return 4;

        botw::GuestLocal<sead::SafeString> str(*out_str);
        return botw::abi::call<s32>(0x02a58134u, this, str.ptr());
    }

    botw::GuestLocal<gptr<const char>> out_str{gptr<const char>::from_raw(0u)};
    const u32 assure_target =
        *botw::guest_to_host<be<u32>>(mCheckTargetActorName.mVtable.raw() + 0x1cu);
    botw::abi::call<void>(assure_target, &mCheckTargetActorName);
    botw::abi::call<void>(0x0310f1a0u, info, out_str.ptr(), mCheckTargetActorName.cstr());
    if (static_cast<const void*>(*out_str)) {
        botw::GuestLocal<sead::SafeString> str(*out_str);
        const s32 res = botw::abi::call<s32>(0x02a58134u, this, str.ptr());
        if (res != 4)
            return res;
    }

    botw::GuestLocal<sead::FixedSafeString<64>> buf;
    buf->mStringTop = buf->mBuffer;
    buf->mVtable = gptr<const void>::from_raw(0x10263950u);
    buf->mBufferSize = 64;
    botw::abi::call<void>(0x030b0fbcu, buf.ptr());
    buf->mBuffer[0] = static_cast<char>(nul);
    buf->mVtable = gptr<const void>::from_raw(0x1018e0e0u);

    if (botw::abi::call<s32>(0x0339c5c4u, buf.ptr(), &mCheckTargetActorName) == 0)
        return 4;

    *out_str = gptr<const char>::from_raw(0u);
    const u32 assure_buf = *botw::guest_to_host<be<u32>>(buf->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(assure_buf, buf.ptr());
    botw::abi::call<void>(0x0310f1a0u, info, out_str.ptr(), buf->cstr());
    if (!static_cast<const void*>(*out_str))
        return 4;

    botw::GuestLocal<sead::SafeString> str(*out_str);
    return botw::abi::call<s32>(0x02a58134u, this, str.ptr());
#else
    return 4;
#endif
}

void CheckEquipItemType::loadParams() {
    getDynamicParam(&mCheckTargetActorName, "CheckTargetActorName");
}

void CheckEquipItemType::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "CheckTargetActorName");
}

BOTW_EXPORT(0x02a5871c, &CheckEquipItemType::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a58938, void (CheckEquipItemType::*)(const evfl::QueryArg&),
                     &CheckEquipItemType::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5897c, void (CheckEquipItemType::*)(), &CheckEquipItemType::loadParams);

} // namespace uking::query

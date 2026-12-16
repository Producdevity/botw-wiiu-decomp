// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasSpecificArmorSeries.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct GameDataMgrView {
    BOTW_PAD(0x000, 0x710);
    gptr<gptr<void>> mFlagBuffer;
    u8 mFlagByte;
};
BOTW_CHECK_OFFSET(GameDataMgrView, mFlagBuffer, 0x710);
BOTW_CHECK_OFFSET(GameDataMgrView, mFlagByte, 0x714);

struct FlagNameBuffer {
    be<s32> mSize;
    gptr<gptr<const char>> mBuffer;
};
BOTW_CHECK_SIZE(FlagNameBuffer, 0x08);

constexpr u32 kGameDataMgrInstance = 0x1046d5b0u;
constexpr u32 kFlagBufferGetBool = 0x0320fa14u;

constexpr u32 kSeries0Getters[15] = {
    0x02e1ebb4u, 0x02e1ebccu, 0x02e1ebc0u, 0x02e1ec20u, 0x02e1ec38u,
    0x02e1ec2cu, 0x02e1ec44u, 0x02e1ec5cu, 0x02e1ec50u, 0x02e1ec68u,
    0x02e1ec80u, 0x02e1ec74u, 0x02e1ec8cu, 0x02e1eca4u, 0x02e1ec98u,
};
constexpr u32 kSeries1Getters[15] = {
    0x02e1ebfcu, 0x02e1ec14u, 0x02e1ec08u, 0x02e1ed40u, 0x02e1ed58u,
    0x02e1ed4cu, 0x02e1ed64u, 0x02e1ed7cu, 0x02e1ed70u, 0x02e1ed88u,
    0x02e1eda0u, 0x02e1ed94u, 0x02e1edacu, 0x02e1edc4u, 0x02e1edb8u,
};
constexpr u32 kSeries2Getters[15] = {
    0x02e1ebd8u, 0x02e1ebf0u, 0x02e1ebe4u, 0x02e1ecb0u, 0x02e1ecc8u,
    0x02e1ecbcu, 0x02e1ecd4u, 0x02e1ececu, 0x02e1ece0u, 0x02e1ecf8u,
    0x02e1ed10u, 0x02e1ed04u, 0x02e1ed1cu, 0x02e1ed34u, 0x02e1ed28u,
};

s32 checkArmorSeries(const GameDataMgrView* gdm, u32 arr_guard_addr, u32 arr_addr,
                     u32 buf_guard_addr, u32 buf_addr, const u32 (&getters)[15]) {
    auto* arr_guard = botw::guest_to_host<be<u32>>(arr_guard_addr);
    auto* arr = botw::guest_to_host<gptr<const char>>(arr_addr);
    if (static_cast<u32>(*arr_guard) == 0u) {
        *arr_guard = 1u;
        for (s32 i = 0; i < 15; ++i)
            arr[i] = gptr<const char>::from_raw(botw::abi::call<u32>(getters[i]));
    }

    auto* buf_guard = botw::guest_to_host<be<u32>>(buf_guard_addr);
    auto* buf = botw::guest_to_host<FlagNameBuffer>(buf_addr);
    if (static_cast<u32>(*buf_guard) == 0u) {
        *buf_guard = 1u;
        buf->mSize = 15;
        buf->mBuffer = gptr<gptr<const char>>::from_raw(arr_addr);
    }

    botw::GuestLocal<u8> val{0u};
    const s32 count = static_cast<s32>(buf->mSize);
    for (s32 i = 0; i < count; ++i) {
        const u32 idx =
            static_cast<u32>(i) < static_cast<u32>(buf->mSize) ? static_cast<u32>(i) : 0u;
        botw::GuestLocal<sead::SafeString> flag_name(static_cast<const char*>(buf->mBuffer[idx]));
        void* flags = static_cast<void*>(*gdm->mFlagBuffer);
        if (botw::abi::call<bool>(kFlagBufferGetBool, flags, val.ptr(), flag_name.ptr(),
                                  static_cast<u32>(gdm->mFlagByte), 1u) &&
            *val != 0u) {
            return 1;
        }
    }
    return 0;
}
#endif
} // namespace

s32 HasSpecificArmorSeries::doQuery() {
#if BOTW_GUEST_LAYOUT
    const GameDataMgrView* gdm = *botw::guest_to_host<gptr<GameDataMgrView>>(kGameDataMgrInstance);
    switch (static_cast<u32>(static_cast<s32>(*mSeriesType))) {
    case 0u:
        return checkArmorSeries(gdm, 0x1050791cu, 0x10507868u, 0x10507920u, 0x10507850u,
                                kSeries0Getters);
    case 1u:
        return checkArmorSeries(gdm, 0x10507924u, 0x105078a4u, 0x10507928u, 0x10507858u,
                                kSeries1Getters);
    case 2u:
        return checkArmorSeries(gdm, 0x1050792cu, 0x105078e0u, 0x10507930u, 0x10507860u,
                                kSeries2Getters);
    default:
        return 0;
    }
#else
    return 0;
#endif
}

void HasSpecificArmorSeries::loadParams() { getDynamicParam(&mSeriesType, "SeriesType"); }

void HasSpecificArmorSeries::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "SeriesType");
}

BOTW_EXPORT(0x02a90c4c, &HasSpecificArmorSeries::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a910f8, void (HasSpecificArmorSeries::*)(const evfl::QueryArg&),
                     &HasSpecificArmorSeries::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a9113c, void (HasSpecificArmorSeries::*)(),
                     &HasSpecificArmorSeries::loadParams);

} // namespace uking::query

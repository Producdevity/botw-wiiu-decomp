// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/GameData/gdtTriggerParam.h"

#include "KingSystem/GameData/gdtManager.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "math/seadVector.h"

namespace ksys::gdt {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kEmptyStringAddr = 0x10263a00u;
constexpr u32 kManagerInstanceAddr = 0x1046d5b0u;
constexpr u32 kWorldMgrInstanceAddr = 0x1046cd00u;
constexpr u32 kInfoDataInstanceAddr = 0x1046ca84u;
constexpr u32 kPlayReportMgrInstanceAddr = 0x1046fefcu;
constexpr u32 kKeyAreasAddr = 0x10298250u;
constexpr u32 kKeyDealerAddr = 0x10298258u;
constexpr u32 kKeyItemAddr = 0x10298260u;

constexpr u32 kOSBlockMove = 0x04004fd0u;
constexpr u32 kMemZero = 0x04211384u;

constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;
constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
constexpr u32 kStackTraceCtor = 0x030da474u;
constexpr u32 kStackTraceCapture = 0x030da4b4u;
constexpr u32 kInfoDataGetMaxNum = 0x0310d9d4u;
constexpr u32 kInfoDataHasTagByName = 0x0310e844u;
constexpr u32 kGetDealerPos = 0x03150ddcu;
constexpr u32 kFindShopInfo = 0x03204f74u;
constexpr u32 kShouldReportFlagChange = 0x032089c0u;
constexpr u32 kGetShopItemTypeIdx = 0x033960a8u;
constexpr u32 kGetShopItemTypeName = 0x0339c5c4u;
constexpr u32 kPlayReportAddFlag = 0x034de3d0u;

constexpr u32 kByamlIterCtorDefault = 0x0396bd98u;
constexpr u32 kByamlIterTryGetByKey = 0x0396c2bcu;
constexpr u32 kByamlIterTryGetStringByKey = 0x0396c384u;
constexpr u32 kByamlIterTryGetByIdx = 0x0396c904u;
constexpr u32 kByamlIterTryGetIntByIdx = 0x0396cbccu;
constexpr u32 kByamlIterGetSize = 0x0396ce3cu;

constexpr s32 kMaxStringLength = 0x80000;

struct StackTraceBuf {
    gptr<const void> mVtable;
    u8 mBuffer[200];
    be<u32> mCount;
};
BOTW_CHECK_SIZE(StackTraceBuf, 0xd0);

s32 getFlagTypeVirtual(const FlagBase* flag) {
    u32 fn = *botw::guest_to_host<be<u32>>(flag->mVtable.raw() + 0x24u);
    return botw::abi::call<s32>(fn, flag);
}

const sead::SafeString* getFlagNameVirtual(const FlagBase* flag) {
    u32 fn = *botw::guest_to_host<be<u32>>(flag->mVtable.raw() + 0x64u);
    return botw::abi::call<const sead::SafeString*>(fn, flag);
}

u32 getFlagBoolVirtual(const FlagBase* flag) {
    u32 fn = *botw::guest_to_host<be<u32>>(flag->mVtable.raw() + 0x8cu);
    return botw::abi::call<u32>(fn, flag);
}

s32 safeStrLen(const char* str, char empty_ch) {
    s32 len = 0;
    while (str[len] != empty_ch) {
        ++len;
        if (len > kMaxStringLength)
            return 0;
    }
    return len;
}

void appendSafeString(sead::BufferedSafeString* dst, const char* suffix_cstr, char empty_ch) {
    botw::GuestLocal<sead::SafeString> suffix(suffix_cstr);
    dst->callAssureTermination();
    const s32 dst_len = safeStrLen(dst->cstr(), empty_ch);
    const s32 append_pos = (dst_len < 0) ? 0 : dst_len;
    suffix->callAssureTermination();
    s32 suffix_len = safeStrLen(suffix->cstr(), empty_ch);
    const s32 remaining = static_cast<s32>(dst->mBufferSize) - append_pos;
    if (suffix_len >= remaining)
        suffix_len = remaining - 1;
    if (suffix_len > 0) {
        suffix->callAssureTermination();
        char* dst_buf = const_cast<char*>(dst->cstr());
        botw::abi::call<void>(kOSBlockMove, dst_buf + append_pos, suffix->cstr(),
                              static_cast<u32>(suffix_len), 0u);
        if (append_pos + suffix_len > dst_len)
            dst_buf[append_pos + suffix_len] = empty_ch;
    }
}
#endif

} // namespace

bool TriggerParam::shouldSkipRevivingShopItem(bool* is_shop_item, u32 name_hash, bool check_area,
                                              const sead::Buffer<be<s32>>& sold_out_counts,
                                              s32 min_x, s32 min_z, s32 max_x, s32 max_z) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<ByamlIterStorage> shop_info;
    botw::abi::call<void>(kByamlIterCtorDefault, shop_info.ptr());
    Manager* mgr = botw::global_at<gptr<Manager>, kManagerInstanceAddr>();
    if (!botw::abi::call<bool>(kFindShopInfo, name_hash, shop_info.ptr(), &mgr->mShopAreaInfoValues,
                               static_cast<const void*>(mgr->mShopAreaInfoHashes))) {
        return false;
    }

    *is_shop_item = true;
    if (check_area) {
        botw::GuestLocal<be<s32>> area_x(0);
        botw::GuestLocal<be<s32>> area_z(0);
        botw::GuestLocal<ByamlIterStorage> area_iter;
        botw::abi::call<void>(kByamlIterCtorDefault, area_iter.ptr());
        s32 num_areas = 1;
        botw::GuestLocal<ByamlIterStorage> areas_iter;
        botw::abi::call<void>(kByamlIterCtorDefault, areas_iter.ptr());
        s32 idx = 0;

        if (!botw::abi::call<bool>(kByamlIterTryGetByKey, shop_info.ptr(), areas_iter.ptr(),
                                   botw::guest_to_host<const char>(kKeyAreasAddr))) {
            botw::GuestLocal<gptr<const char>> dealer_name(nullptr);
            if (!botw::abi::call<bool>(kByamlIterTryGetStringByKey, shop_info.ptr(),
                                       dealer_name.ptr(),
                                       botw::guest_to_host<const char>(kKeyDealerAddr))) {
                return false;
            }
            botw::GuestLocal<sead::SafeString> dealer_str(static_cast<const char*>(*dealer_name));
            botw::GuestLocal<sead::Vector3f> dealer_pos;
            void* world_mgr = botw::global_at<gptr<void>, kWorldMgrInstanceAddr>();
            if (botw::abi::call<s32>(kGetDealerPos, world_mgr, dealer_str.ptr(),
                                     dealer_pos.ptr()) != 1) {
                return false;
            }

            s32 x = (static_cast<s32>(static_cast<f32>(dealer_pos->x)) + 5000) / 1000;
            if (x < 0)
                x = 0;
            else if (x > 9)
                x = 9;
            s32 z = (static_cast<s32>(static_cast<f32>(dealer_pos->z)) + 4000) / 1000;
            if (z < 0)
                z = 0;
            else if (z > 7)
                z = 7;

            *area_x = x;
            *area_z = z;
            if (x >= min_x && x <= max_x && z >= min_z && z <= max_z)
                return true;
        } else {
            num_areas = botw::abi::call<s32>(kByamlIterGetSize, areas_iter.ptr());
            bool valid =
                botw::abi::call<bool>(kByamlIterTryGetByIdx, areas_iter.ptr(), area_iter.ptr(), 0);
            for (;;) {
                if (valid) {
                    botw::abi::call<void>(kByamlIterTryGetIntByIdx, area_iter.ptr(), area_x.ptr(),
                                          0);
                    botw::abi::call<void>(kByamlIterTryGetIntByIdx, area_iter.ptr(), area_z.ptr(),
                                          1);
                }
                if (static_cast<s32>(*area_x) >= min_x && static_cast<s32>(*area_x) <= max_x &&
                    static_cast<s32>(*area_z) >= min_z && static_cast<s32>(*area_z) <= max_z) {
                    return true;
                }
                ++idx;
                if (idx >= num_areas)
                    break;
                valid = botw::abi::call<bool>(kByamlIterTryGetByIdx, areas_iter.ptr(),
                                              area_iter.ptr(), idx);
                if (!valid)
                    break;
            }
        }
    }

    botw::GuestLocal<gptr<const char>> item_name(nullptr);
    const bool has_item =
        botw::abi::call<bool>(kByamlIterTryGetStringByKey, shop_info.ptr(), item_name.ptr(),
                              botw::guest_to_host<const char>(kKeyItemAddr));
    void* info_data = botw::global_at<gptr<void>, kInfoDataInstanceAddr>();
    if (has_item && info_data != nullptr &&
        botw::abi::call<bool>(kInfoDataHasTagByName, info_data,
                              static_cast<const char*>(*item_name), 0x19f6c13au)) {
        botw::GuestLocal<sead::FixedSafeString<64>> shop_type(sead::SafeString::NoInitTag{});
        shop_type->mStringTop = shop_type->mBuffer;
        shop_type->mVtable = gptr<const void>::from_raw(0x10263950u);
        shop_type->mBufferSize = 64;
        botw::abi::call<void>(kBufferedSafeStringInit, shop_type.ptr());
        *const_cast<char*>(shop_type->cstr()) =
            static_cast<char>(*botw::guest_to_host<u8>(kEmptyStringAddr));
        shop_type->mVtable = gptr<const void>::from_raw(0x10297990u);

        botw::GuestLocal<sead::SafeString> item_str(static_cast<const char*>(*item_name));
        botw::abi::call<void>(kGetShopItemTypeName, shop_type.ptr(), item_str.ptr());
        const u32 type_idx = botw::abi::call<u32>(kGetShopItemTypeIdx, shop_type.ptr());
        if (type_idx != 0xffffffffu) {
            const s32 max_num = botw::abi::call<s32>(kInfoDataGetMaxNum, info_data,
                                                     static_cast<const char*>(*item_name));
            if (max_num > 0) {
                const s32 count = sold_out_counts[type_idx];
                if (count >= max_num)
                    return true;
            }
        }
    }
    return false;
#else
    (void)is_shop_item;
    (void)name_hash;
    (void)check_area;
    (void)sold_out_counts;
    (void)min_x;
    (void)min_z;
    (void)max_x;
    (void)max_z;
    return false;
#endif
}

void reportFlagChange(FlagChangeReporter* reporter, const FlagBase* flag, s32 sub_idx) {
#if BOTW_GUEST_LAYOUT
    const sead::SafeString* flag_name = getFlagNameVirtual(flag);
    const s32 flag_type = getFlagTypeVirtual(flag);
    void* play_report = botw::global_at<gptr<void>, kPlayReportMgrInstanceAddr>();
    if ((flag_type == 0 || flag_type == 9) && play_report != nullptr) {
        if (getFlagBoolVirtual(flag) != 0u) {
            botw::GuestLocal<sead::SafeString> key(botw::guest_rodata_cstr("FlagOn"));
            botw::abi::call<void>(kPlayReportAddFlag, play_report, key.ptr(), flag_name);
        } else {
            botw::GuestLocal<sead::SafeString> key(botw::guest_rodata_cstr("FlagOff"));
            botw::abi::call<void>(kPlayReportAddFlag, play_report, key.ptr(), flag_name);
        }
    }

    const char empty_ch = static_cast<char>(*botw::guest_to_host<u8>(kEmptyStringAddr));
    if (*reporter->filter.cstr() != empty_ch) {
        flag_name->callAssureTermination();
        const s32 name_len = safeStrLen(flag_name->cstr(), empty_ch);
        reporter->filter.callAssureTermination();
        const s32 filter_len = safeStrLen(reporter->filter.cstr(), empty_ch);
        const s32 max_pos = name_len - filter_len;
        s32 found_pos = -1;
        if (max_pos >= 0) {
            for (s32 pos = 0; pos <= max_pos; ++pos) {
                botw::GuestLocal<sead::SafeString> sub(flag_name->cstr() + pos);
                sub->callAssureTermination();
                sub->callAssureTermination();
                reporter->filter.callAssureTermination();
                const char* sub_cstr = sub->cstr();
                const char* filter_cstr = reporter->filter.cstr();
                bool matched = false;
                if (sub_cstr == filter_cstr || filter_len < 1) {
                    matched = true;
                } else {
                    matched = true;
                    for (s32 i = 0; i < filter_len; ++i) {
                        if (sub_cstr[i] != filter_cstr[i]) {
                            matched = false;
                            break;
                        }
                        if (sub_cstr[i] == empty_ch)
                            break;
                    }
                }
                if (matched) {
                    found_pos = pos;
                    break;
                }
            }
        }
        if (found_pos != -1 && (reporter->flags & 0x20u) != 0u) {
            botw::GuestLocal<StackTraceBuf> trace;
            botw::abi::call<void>(kStackTraceCtor, trace.ptr());
            trace->mVtable = gptr<const void>::from_raw(0x102978c0u);
            botw::abi::call<void>(kMemZero, trace->mBuffer, 200u);
            trace->mCount = 0u;
            botw::abi::call<void>(kStackTraceCapture, trace.ptr(), 0u);
        }
    }

    botw::GuestLocal<be<s32>> type_tmp(flag_type);
    if (!botw::abi::call<bool>(kShouldReportFlagChange, reporter, flag_name, type_tmp.ptr()))
        return;

    botw::GuestLocal<sead::FixedSafeString<128>> msg(sead::SafeString::NoInitTag{});
    msg->mStringTop = msg->mBuffer;
    msg->mVtable = gptr<const void>::from_raw(0x10263950u);
    msg->mBufferSize = 128;
    botw::abi::call<void>(kBufferedSafeStringInit, msg.ptr());
    *const_cast<char*>(msg->cstr()) = empty_ch;
    msg->mVtable = gptr<const void>::from_raw(0x10297a60u);

    const sead::SafeString* name_again = getFlagNameVirtual(flag);
    name_again->callAssureTermination();
    const char* name_cstr = name_again->cstr();
    const s32 type1 = getFlagTypeVirtual(flag);
    s32 type2 = 0;
    if (type1 == 9 && sub_idx >= 0) {
        botw::abi::call<void>(kBufferedSafeStringFormat, msg.ptr(),
                              botw::guest_rodata_cstr("%s [%3d]"), name_cstr, sub_idx);
        type2 = getFlagTypeVirtual(flag);
    } else {
        botw::abi::call<void>(kBufferedSafeStringFormat, msg.ptr(), botw::guest_rodata_cstr("%s"),
                              name_cstr);
        type2 = getFlagTypeVirtual(flag);
    }

    if (type2 == 0 || type2 == 9) {
        const u32 val = getFlagBoolVirtual(flag);
        const char* suffix_cstr =
            val != 0u ? botw::guest_rodata_cstr(" : true") : botw::guest_rodata_cstr(" : false");
        appendSafeString(msg.ptr(), suffix_cstr, empty_ch);
    }

    const s32 next_count = static_cast<s32>(reporter->count) + 1;
    reporter->count = (next_count > 32) ? 0 : next_count;
#else
    (void)reporter;
    (void)flag;
    (void)sub_idx;
#endif
}

BOTW_EXPORT(0x0322d294, &TriggerParam::shouldSkipRevivingShopItem);
BOTW_EXPORT(0x0323229c, &reportFlagChange);

} // namespace ksys::gdt

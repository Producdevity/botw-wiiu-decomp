// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionItemAmiiboCreateFromDropTable.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"
#include "random/seadRandom.h"

namespace uking::action {

namespace {

struct AmiiboInitDesc {
    u8 bytes[0xc0];
};
BOTW_CHECK_SIZE(AmiiboInitDesc, 0xc0);

struct AmiiboDropInfo {
    be<u32> words[0x39];
    sead::FixedSafeString<0x30> name;
};
BOTW_CHECK_SIZE(AmiiboDropInfo, 0x120);
BOTW_CHECK_OFFSET(AmiiboDropInfo, name, 0xe4);

struct AmiiboDebugColor {
    be<f32> r;
    be<f32> g;
    be<f32> b;
    be<f32> a;
};
BOTW_CHECK_SIZE(AmiiboDebugColor, 0x10);

struct AmiiboDebugParams {
    be<u32> words[4];
};
BOTW_CHECK_SIZE(AmiiboDebugParams, 0x10);

s32 calcBoundedLength(const char* str) {
    s32 len = 0;
    while (str[len] != '\0') {
        ++len;
        if (len > sead::SafeString::kMaxLength)
            return 0;
    }
    return len;
}

void assureBufferedTermination(sead::BufferedSafeString& str) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030b0fbcu, &str);
#else
    str.assureTerminationImpl_();
#endif
}

void initFixedString64(sead::FixedSafeString<0x40>& str, u32 vtable) {
    str.mStringTop = str.mBuffer;
    str.mBufferSize = 0x40;
#if BOTW_GUEST_LAYOUT
    str.mVtable = gptr<const void>::from_raw(vtable);
#else
    (void)vtable;
#endif
    assureBufferedTermination(str);
}

void initFixedString48(sead::FixedSafeString<0x30>& str, u32 vtable) {
    str.mStringTop = str.mBuffer;
    str.mBufferSize = 0x30;
#if BOTW_GUEST_LAYOUT
    str.mVtable = gptr<const void>::from_raw(vtable);
#else
    (void)vtable;
#endif
    assureBufferedTermination(str);
}

void setStringVtable(sead::SafeString& str, u32 vtable) {
#if BOTW_GUEST_LAYOUT
    str.mVtable = gptr<const void>::from_raw(vtable);
#else
    (void)str;
    (void)vtable;
#endif
}

void copySafeString(sead::BufferedSafeString& dst, const sead::SafeString& src) {
    src.callAssureTermination();
#if BOTW_GUEST_LAYOUT
    const u32 dst_raw = dst.mStringTop.raw();
    const u32 src_raw = src.mStringTop.raw();
    if (dst_raw == src_raw)
        return;
#else
    char* const dst_ptr = const_cast<char*>(static_cast<const char*>(dst.mStringTop));
    const char* const src_ptr = src.mStringTop;
    if (dst_ptr == src_ptr)
        return;
#endif
    src.callAssureTermination();
    s32 len = calcBoundedLength(src.mStringTop);
    const s32 buf_size = static_cast<s32>(dst.mBufferSize);
    if (len >= buf_size)
        len = static_cast<s32>(static_cast<u32>(buf_size) - 1u);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0200bfccu, dst_raw, src_raw, len, 0);
    *botw::guest_to_host<char>(dst_raw + static_cast<u32>(len)) = '\0';
#else
    if (len > 0)
        std::memmove(dst_ptr, src_ptr, static_cast<size_t>(len));
    dst_ptr[len] = '\0';
#endif
}

void appendGuestString(sead::BufferedSafeString& dst, u32 rodata_addr) {
    botw::GuestLocal<sead::SafeString> src(sead::SafeString::fromGuestAddr(rodata_addr));
    assureBufferedTermination(dst);
    const s32 dst_len = calcBoundedLength(dst.mStringTop);
    const s32 write_pos = dst_len < 0 ? 0 : dst_len;
    src->callAssureTermination();
    s32 src_len = calcBoundedLength(src->mStringTop);
    const s32 avail = static_cast<s32>(dst.mBufferSize) - write_pos;
    if (src_len >= avail)
        src_len = avail - 1;
    if (src_len <= 0)
        return;
    src->callAssureTermination();
#if BOTW_GUEST_LAYOUT
    const u32 dst_raw = dst.mStringTop.raw() + static_cast<u32>(write_pos);
    botw::abi::call<void>(0x0200bfccu, dst_raw, src->mStringTop.raw(), src_len, 0);
    if (write_pos + src_len > dst_len)
        *botw::guest_to_host<char>(dst.mStringTop.raw() + static_cast<u32>(write_pos + src_len)) =
            '\0';
#else
    char* const dst_buf = const_cast<char*>(dst.cstr());
    std::memmove(dst_buf + write_pos, src->cstr(), static_cast<size_t>(src_len));
    if (write_pos + src_len > dst_len)
        dst_buf[write_pos + src_len] = '\0';
#endif
}

f32 u8ToF32(u8 value, f64 bias) {
    const u64 bits = 0x4330000000000000ull | static_cast<u32>(value);
    return static_cast<f32>(detail::bitsToDouble(bits) - bias);
}

s32 readDropEntryCount(const void* self, u32 idx) {
    return detail::readField<s32>(self, 0x98 + static_cast<s32>(idx * 0x0cu) + 0x08);
}

void writeDropEntryCount(void* self, u32 idx, s32 count) {
    detail::writeField<s32>(self, 0x98 + static_cast<s32>(idx * 0x0cu) + 0x08, count);
}

u32 rollPercent() {
    void* const rng = detail::readGlobalPtr(0x1046c948u);
    const u32 raw = botw::abi::call<u32>(0x030c499cu, rng);
    return static_cast<u32>((static_cast<u64>(raw) * 100ull) >> 32);
}

s32 floatToIntTrunc(f32 value) {
    if (std::isnan(value))
        return static_cast<s32>(0x80000000u);
    if (value >= 2147483648.0f)
        return static_cast<s32>(0x7fffffffu);
    if (value <= -2147483648.0f)
        return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

void adjustMainDropCounts(void* self, u32 first_idx, u32 second_idx) {
    const u32 sum = static_cast<u32>(readDropEntryCount(self, first_idx)) +
                    static_cast<u32>(readDropEntryCount(self, second_idx));
    if (readDropEntryCount(self, 1u) == 0) {
        const u32 updated = static_cast<u32>(readDropEntryCount(self, 0u)) - sum;
        writeDropEntryCount(self, 0u, static_cast<s32>(updated));
        return;
    }
    const u32 half = sum >> 1;
    const u32 updated_0 = static_cast<u32>(readDropEntryCount(self, 0u)) + (half - sum);
    const u32 updated_1 = static_cast<u32>(readDropEntryCount(self, 1u)) - half;
    writeDropEntryCount(self, 0u, static_cast<s32>(updated_0));
    writeDropEntryCount(self, 1u, static_cast<s32>(updated_1));
}

u32 lookupRegionKey(u32 lang_idx) {
    if (detail::readGlobal<u32>(0x10486860u) == 0u) {
        detail::writeGlobal<u32>(0x104896e0u, 0u);
        detail::writeGlobal<u32>(0x104896e4u, 0u);
        detail::writeGlobal<u32>(0x10486860u, 1u);
        void* lock_ctx = botw::abi::call<void*>(0x030ac77cu);
        botw::abi::call<void>(0x030bb668u, lock_ctx);
        if (detail::readGlobal<u32>(0x104896e4u) == 0u) {
            if (detail::readGlobal<u32>(0x1048685cu) == 0u) {
                static constexpr u32 kTableValues[13] = {
                    0x00ffffffu, 0x00010000u, 0x00010001u, 0x00010100u, 0x00010101u,
                    0x00010201u, 0x00010300u, 0x00010500u, 0x00010800u, 0x00010700u,
                    0x00010600u, 0x00014000u, 0x00014100u,
                };
                for (u32 i = 0; i < 13u; ++i)
                    detail::writeGlobal<u32>(0x104896f8u + i * 4u, kTableValues[i]);
                detail::writeGlobal<u32>(0x1048685cu, 1u);
            }
            detail::writeGlobal<u32>(0x104896e0u, 13u);
            detail::writeGlobal<u32>(0x104896e4u, 0x104896f8u);
        }
        botw::abi::call<void>(0x030bb69cu, lock_ctx);
    }
    const u32 count = detail::readGlobal<u32>(0x104896e0u);
    const u32 table_addr = detail::readGlobal<u32>(0x104896e4u);
    return detail::readGlobal<u32>(table_addr + (lang_idx < count ? lang_idx * 4u : 0u));
}

} // namespace

ItemAmiiboCreateFromDropTable*
ItemAmiiboCreateFromDropTable::construct(ItemAmiiboCreateFromDropTable* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<ItemAmiiboCreateFromDropTable*>(detail::allocObject(0x8c0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100732c0u);

    for (s32 off = 0x10; off <= 0x50; off += 4)
        detail::writeField<u32>(self, off, 0u);
    for (s32 off = 0x54; off < 0x94; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    detail::writeField<u32>(self, 0x94, 0u);

    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x98), 8u, 0xcu, 0x022b542cu);
    for (s32 off = 0xf8; off < 0x110; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeField<u8>(self, 0x110, 0u);
    detail::writeField<u8>(self, 0x111, 0u);
    detail::writeField<u8>(self, 0x112, 0u);

    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x114), 3u, 0x98u, 0x022b549cu);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x2dc), 3u, 0xd8u, 0x022b5610u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x564), 2u, 0xd8u, 0x022b5610u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x714), 0x32u, 8u, 0x022b4a94u);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x8a8));

    detail::writeField<u8>(self, 0x8b0, 0u);
    detail::writeField<u8>(self, 0x8b1, 0u);
    detail::writeField<u32>(self, 0x8b4, 0u);
    detail::writeField<u32>(self, 0x8b8, detail::readGlobal<u32>(0x10072e20u));
    detail::writeField<u8>(self, 0x8bc, 0u);
    detail::writeField<u8>(self, 0x8bd, 0u);
    detail::writeField<u8>(self, 0x8be, 1u);

    const u32 g_db0 = detail::readGlobal<u32>(0x10549db0u);
    const u32 g_db4 = detail::readGlobal<u32>(0x10549db4u);
    for (s32 i = 0; i < 0x32; ++i) {
        detail::writeField<u32>(self, 0x714 + i * 8, g_db0);
        detail::writeField<u32>(self, 0x714 + i * 8 + 4, g_db4);
    }

    botw::abi::call<void>(0x022adc20u, self);
    return self;
}

bool ItemAmiiboCreateFromDropTable::init_(sead::Heap* heap) {
    botw::GuestLocal<AmiiboInitDesc> desc{};
    const u32 k_2e10 = detail::readGlobal<u32>(0x10072e10u);
    const u32 k_2e18 = detail::readGlobal<u32>(0x10072e18u);
    const u32 k_2e20 = detail::readGlobal<u32>(0x10072e20u);
    const u32 k_2e24 = detail::readGlobal<u32>(0x10072e24u);
    const u32 k_2e28 = detail::readGlobal<u32>(0x10072e28u);
    const u32 k_2e2c = detail::readGlobal<u32>(0x10072e2cu);

    const u32 g_dd0 = detail::readGlobal<u32>(0x10549dd0u);
    const u32 g_dd4 = detail::readGlobal<u32>(0x10549dd4u);
    const u32 g_dd8 = detail::readGlobal<u32>(0x10549dd8u);
    const u32 g_e00 = detail::readGlobal<u32>(0x10549e00u);
    const u32 g_e04 = detail::readGlobal<u32>(0x10549e04u);
    const u32 g_e08 = detail::readGlobal<u32>(0x10549e08u);

    detail::writeGuestPtr(desc.ptr(), 0x00, 0x10072c08u);
    detail::writeField<u32>(desc.ptr(), 0x04, 2u);
    detail::writeField<u32>(desc.ptr(), 0x08, 0u);
    detail::writeField<u32>(desc.ptr(), 0x0c, k_2e10);
    detail::writeField<u32>(desc.ptr(), 0x10, g_e00);
    detail::writeField<u32>(desc.ptr(), 0x14, g_e04);
    detail::writeField<u32>(desc.ptr(), 0x18, g_e08);
    detail::writeField<u32>(desc.ptr(), 0x1c, g_dd0);
    detail::writeField<u32>(desc.ptr(), 0x20, g_dd4);
    detail::writeField<u32>(desc.ptr(), 0x24, g_dd8);
    detail::writeField<u32>(desc.ptr(), 0x28, k_2e20);
    detail::writeField<u32>(desc.ptr(), 0x2c, k_2e24);
    detail::writeField<u32>(desc.ptr(), 0x30, k_2e10);
    detail::writeField<u32>(desc.ptr(), 0x34, k_2e10);
    detail::writeField<u32>(desc.ptr(), 0x38, k_2e28);
    detail::writeField<u32>(desc.ptr(), 0x3c, k_2e28);
    detail::writeField<u32>(desc.ptr(), 0x40, k_2e18);
    detail::writeField<u32>(desc.ptr(), 0x44, k_2e10);
    detail::writeField<u32>(desc.ptr(), 0x48, k_2e10);
    detail::writeField<u32>(desc.ptr(), 0x4c, k_2e10);
    detail::writeField<u32>(desc.ptr(), 0x50, k_2e10);
    detail::writeField<u32>(desc.ptr(), 0x54, k_2e10);
    detail::writeField<u32>(desc.ptr(), 0x58, k_2e10);
    detail::writeField<u8>(desc.ptr(), 0x5c, 1u);
    detail::writeField<u8>(desc.ptr(), 0x5d, 0u);
    detail::writeField<u8>(desc.ptr(), 0x5e, 0u);
    detail::writeField<u32>(desc.ptr(), 0x60, 0u);
    detail::writeField<u32>(desc.ptr(), 0x64, 0u);
    detail::writeField<u32>(desc.ptr(), 0x68, 15u);
    detail::writeField<u32>(desc.ptr(), 0x6c, 0u);
    detail::writeField<u32>(desc.ptr(), 0x70, 0u);
    detail::writeField<u32>(desc.ptr(), 0x74, 0x80000000u);
    detail::writeField<u8>(desc.ptr(), 0x78, 0u);
    detail::writeField<u8>(desc.ptr(), 0x79, 0u);
    detail::writeField<u8>(desc.ptr(), 0x7a, 0u);
    detail::writeField<u8>(desc.ptr(), 0x7b, 0u);
    detail::writeField<u8>(desc.ptr(), 0x7c, 0u);
    detail::writeGuestPtr(desc.ptr(), 0x80, 0x10072d30u);
    detail::writeField<u32>(desc.ptr(), 0x84, k_2e2c);
    detail::writeField<u32>(desc.ptr(), 0x88, k_2e2c);
    detail::writeField<u32>(desc.ptr(), 0x8c, k_2e2c);
    detail::writeField<u32>(desc.ptr(), 0x90, g_dd0);
    detail::writeField<u32>(desc.ptr(), 0x94, g_dd4);
    detail::writeField<u32>(desc.ptr(), 0x98, g_dd8);
    detail::writeField<u32>(desc.ptr(), 0x9c, g_dd0);
    detail::writeField<u32>(desc.ptr(), 0xa0, g_dd4);
    detail::writeField<u32>(desc.ptr(), 0xa4, g_dd8);
    detail::writeField<u32>(desc.ptr(), 0xa8, k_2e24);
    detail::writeField<u32>(desc.ptr(), 0xac, 0u);

    constexpr u32 kGlobalStrAddr = 0x10549fecu;
    detail::vcallAt<void>(detail::globalPtr(kGlobalStrAddr), 0x04, 0x1c);

    detail::writeField<u32>(desc.ptr(), 0x90, k_2e20);
    detail::writeField<u32>(desc.ptr(), 0x94, detail::readGlobal<u32>(0x10072e30u));
    detail::writeField<u32>(desc.ptr(), 0x98, k_2e20);
    detail::writeField<u8>(desc.ptr(), 0xbc, 0u);
    detail::writeField<u32>(desc.ptr(), 0xb0, detail::readGlobal<u32>(kGlobalStrAddr));
    detail::writeField<u32>(desc.ptr(), 0x08, 1u);
    detail::writeField<u32>(desc.ptr(), 0x0c, detail::readGlobal<u32>(0x10072e38u));
    detail::writeField<u32>(desc.ptr(), 0xac, 0x21u);
    detail::writeField<u8>(desc.ptr(), 0x79, 1u);
    detail::writeField<u32>(desc.ptr(), 0x84, detail::readGlobal<u32>(0x10072e34u));
    detail::writeField<u32>(desc.ptr(), 0xb8, 0u);
    detail::writeField<u32>(desc.ptr(), 0x64, 8u);
    detail::writeGuestPtr(desc.ptr(), 0x80, 0x10072d58u);
    detail::writeField<u32>(desc.ptr(), 0x8c, detail::readGlobal<u32>(0x10072e34u));
    detail::writeField<u32>(desc.ptr(), 0x68, 15u);
    detail::writeField<u8>(desc.ptr(), 0x5d, 1u);
    detail::writeField<u32>(desc.ptr(), 0x88, k_2e10);
    detail::writeField<u32>(desc.ptr(), 0xb4, 0u);
    detail::writeField<u32>(desc.ptr(), 0x1c, k_2e20);
    detail::writeField<u32>(desc.ptr(), 0x20, k_2e20);
    detail::writeField<u32>(desc.ptr(), 0x24, k_2e20);

    const u32 handle = botw::abi::call<u32>(0x03490d7cu, desc.ptr(), heap);
    detail::writeField<u32>(this, 0x8b4, handle);
    return handle != 0u;
}

void ItemAmiiboCreateFromDropTable::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u32>(this, 0x100, 0u);
    detail::writeField<u8>(this, 0x8b0, 0u);
    detail::writeField<u8>(this, 0x8b1, 0u);

    botw::GuestLocal<AmiiboDropInfo> info{};
    for (auto& word : info->words)
        word = 0u;
    initFixedString48(info->name, 0x10263950u);
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    info->name.mBuffer[0] = static_cast<char>(nul);
    setStringVtable(info->name, 0x10072da0u);

    void* const amiibo_mgr = detail::readGlobalPtr(0x104634acu);
    detail::copyWords(info->words, detail::addOffset(amiibo_mgr, 0xe0), 0x39u);
    copySafeString(info->name, *detail::fieldPtr<const sead::SafeString>(amiibo_mgr, 0x1c4));

    const u32 history_count =
        botw::abi::call<u32>(0x029e92f4u, detail::readGlobalPtr(0x104634acu), info.ptr(), 0u);
    detail::writeField<u32>(this, 0x104, history_count);

    const u32 total_count =
        botw::abi::call<u32>(0x029e9390u, detail::readGlobalPtr(0x104634acu), info.ptr(), 0u);
    detail::writeField<u32>(this, 0x108, total_count);

    detail::writeField<u32>(this, 0x10c, 0u);
    if (botw::abi::call<u32>(0x02e193f4u, 0u) != 0u)
        detail::writeField<u32>(this, 0x10c, 1u);
    if (botw::abi::call<u32>(0x02e18d74u, 0u) != 0u)
        detail::writeField<u32>(this, 0x10c, 2u);

    const f32 k_zero = detail::readGlobal<f32>(0x10072e20u);
    const f32 k_one = detail::readGlobal<f32>(0x10072e10u);
    const f32 k_hundred = detail::readGlobal<f32>(0x10072e50u);

    const u32 adjust_start = detail::readField<u32>(detail::readPtr(this, 0x18), 0);
    const u32 adjust_end = detail::readField<u32>(detail::readPtr(this, 0x1c), 0);
    s32 span_i = static_cast<s32>(adjust_end - adjust_start);
    f32 span_f = static_cast<f32>(span_i);
    if (span_f == k_zero) {
        span_i = 1;
        span_f = static_cast<f32>(span_i);
    }
    const u32 cur_total = detail::readField<u32>(this, 0x108);
    const s32 numer_i = static_cast<s32>(static_cast<u32>(span_i) + cur_total - adjust_end);
    const f32 rate_t = std::clamp(static_cast<f32>(numer_i) / span_f, k_zero, k_one);

    const u32 hist_for_big = detail::readField<u32>(this, 0x104);
    f32 big_rate = k_zero;
    if (hist_for_big < 2u) {
        big_rate = detail::readField<f32>(detail::readPtr(this, 0x30), 0);
        if (big_rate > k_zero)
            big_rate = std::fmaf(k_hundred - big_rate, rate_t, big_rate);
    } else if (hist_for_big == 2u) {
        big_rate = detail::readField<f32>(detail::readPtr(this, 0x34), 0);
        if (big_rate > k_zero)
            big_rate = std::fmaf(k_hundred - big_rate, rate_t, big_rate);
    } else if (hist_for_big == 3u) {
        big_rate = detail::readField<f32>(detail::readPtr(this, 0x38), 0);
        if (big_rate > k_zero)
            big_rate = std::fmaf(k_hundred - big_rate, rate_t, big_rate);
    }

    u8 big_hit = 1u;
    if (!(static_cast<f32>(static_cast<s32>(rollPercent())) < big_rate)) {
        if (botw::abi::call<u32>(0x029ef010u, detail::readGlobalPtr(0x104634acu)) == 0u)
            big_hit = 0u;
    }
    detail::writeField<u8>(this, 0x112, big_hit);
    if (big_hit != 0u) {
        botw::GuestLocal<sead::SafeString> flag_name(sead::SafeString::fromGuestAddr(0x10072e54u));
        botw::abi::call<void>(0x029ea630u, detail::readGlobalPtr(0x104634acu), info.ptr(),
                              flag_name.ptr(), 0u);
    }

    if (detail::readField<u8>(this, 0x112) == 0u) {
        const u32 hist_for_great = detail::readField<u32>(this, 0x104);
        const f32 great_rate = hist_for_great < 4u ? std::fmaf(k_zero, rate_t, k_hundred) : k_zero;
        u8 great_hit = 1u;
        if (!(static_cast<f32>(static_cast<s32>(rollPercent())) < great_rate)) {
            if (botw::abi::call<u32>(0x029ef008u, detail::readGlobalPtr(0x104634acu)) == 0u)
                great_hit = 0u;
        }
        detail::writeField<u8>(this, 0x111, great_hit);
    }

    const u32 hist_for_small = detail::readField<u32>(this, 0x104);
    f32 small_rate = k_zero;
    if (hist_for_small < 2u)
        small_rate = detail::readField<f32>(detail::readPtr(this, 0x48), 0);
    else if (hist_for_small == 2u)
        small_rate = detail::readField<f32>(detail::readPtr(this, 0x4c), 0);
    else if (hist_for_small == 3u)
        small_rate = detail::readField<f32>(detail::readPtr(this, 0x50), 0);

    const u8 small_hit = static_cast<f32>(static_cast<s32>(rollPercent())) < small_rate ? 1u : 0u;
    detail::writeField<u8>(this, 0x110, small_hit);

    void* const table_mgr = detail::readPtr(detail::readPtr(detail::ptrOf(mActor), 0x39c), 0xac);
    const u32 hist_for_drop = detail::readField<u32>(this, 0x104);
    f32 drop_rate = k_zero;
    if (hist_for_drop < 2u)
        drop_rate = detail::readField<f32>(detail::readPtr(this, 0x3c), 0);
    else if (hist_for_drop == 2u)
        drop_rate = detail::readField<f32>(detail::readPtr(this, 0x40), 0);
    else if (hist_for_drop == 3u)
        drop_rate = detail::readField<f32>(detail::readPtr(this, 0x44), 0);

    for (u32 i = 0; i < 8u; ++i) {
        auto* const entry_str =
            detail::fieldPtr<sead::SafeString>(this, 0x98 + static_cast<s32>(i * 0x0cu));
        const void* const global_str = detail::globalPtr(0x104b3840u + i * 8u);
        botw::abi::call<void>(0x030b0cb8u, entry_str, global_str);

        botw::GuestLocal<sead::FixedSafeString<0x40>> table_name(
            sead::FixedSafeString<0x40>::NoInitTag{});
        initFixedString64(*table_name, 0x10263950u);
        setStringVtable(*table_name, 0x10072c40u);
        copySafeString(*table_name, *entry_str);
        setStringVtable(*table_name, 0x10072c70u);

        if (i >= 4u) {
            const u32 mode = detail::readField<u32>(this, 0x10c);
            if (mode == 0u)
                appendGuestString(*table_name, 0x10072e6cu);
            else if (mode == 1u)
                appendGuestString(*table_name, 0x10072e78u);
            else if (mode == 2u)
                appendGuestString(*table_name, 0x10072e84u);
        }

        const s32 table_idx = botw::abi::call<s32>(0x035e777cu, table_mgr, table_name.ptr());
        if (table_idx < 0) {
            writeDropEntryCount(this, i, 0);
        } else {
            const s32 raw_count = botw::abi::call<s32>(0x035e7744u, table_mgr, table_name.ptr());
            s32 scaled = floatToIntTrunc((static_cast<f32>(raw_count) * drop_rate) / k_hundred);
            if (scaled < 1)
                scaled = 1;
            writeDropEntryCount(this, i, scaled);
        }
    }

    if (detail::readField<u8>(this, 0x112) != 0u) {
        writeDropEntryCount(this, 4u, 0);
        writeDropEntryCount(this, 5u, 0);
        adjustMainDropCounts(this, 6u, 7u);
    } else if (detail::readField<u8>(this, 0x111) != 0u) {
        writeDropEntryCount(this, 6u, 0);
        writeDropEntryCount(this, 7u, 0);
        adjustMainDropCounts(this, 4u, 5u);
    } else {
        writeDropEntryCount(this, 6u, 0);
        writeDropEntryCount(this, 7u, 0);
        writeDropEntryCount(this, 4u, 0);
        writeDropEntryCount(this, 5u, 0);
    }

    if (detail::readField<u8>(this, 0x110) == 0u) {
        writeDropEntryCount(this, 2u, 0);
        writeDropEntryCount(this, 3u, 0);
    }

    for (u32 i = 0; i < 8u; ++i) {
        if (readDropEntryCount(this, i) < 0)
            writeDropEntryCount(this, i, 0);
    }

    detail::writeField<f32>(this, 0x8b8, k_zero);
    detail::writeField<u8>(this, 0x8bc, 0u);
    detail::writeField<u8>(this, 0x8bd, 0u);
    detail::writeField<u8>(this, 0x8be, 1u);
    detail::writeField<u32>(this, 0x0f8, 0u);
    detail::writeField<u32>(this, 0x0fc, 0u);

    botw::GuestLocal<sead::Vector3f> spawn_offset{};
    detail::copyWords(spawn_offset.ptr(), detail::globalPtr(0x10549dd0u), 3u);
    botw::abi::call<void>(0x022ae534u, this, spawn_offset.ptr());

    const void* const actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> spawn_pos{};
    spawn_pos->x = detail::readField<f32>(actor, 0x204) + static_cast<f32>(spawn_offset->x);
    spawn_pos->y = detail::readField<f32>(actor, 0x214) + static_cast<f32>(spawn_offset->y);
    spawn_pos->z = detail::readField<f32>(actor, 0x224) + static_cast<f32>(spawn_offset->z);
    botw::abi::call<void>(0x022ae80cu, this, spawn_pos.ptr());
}

void ItemAmiiboCreateFromDropTable::calc_() {
    const f32 k_one = detail::readGlobal<f32>(0x10072e10u);
    if (detail::readGlobal<u8>(0x10463088u) != 0u) {
        const f64 bias = detail::readGlobal<f64>(0x10073048u);
        const f32 scale = detail::readGlobal<f32>(0x10073040u);
        botw::GuestLocal<AmiiboDebugColor> color{};
        color->r = u8ToF32(detail::readGlobal<u8>(0x1054a598u), bias) / scale;
        color->g = u8ToF32(detail::readGlobal<u8>(0x1054a599u), bias) / scale;
        color->b = u8ToF32(detail::readGlobal<u8>(0x1054a59au), bias) / scale;
        color->a = u8ToF32(detail::readGlobal<u8>(0x1054a59bu), bias) / scale;

        botw::GuestLocal<AmiiboDebugParams> dbg_params{};
        dbg_params->words[0] = detail::readGlobal<u32>(0x10072e10u);
        dbg_params->words[1] = detail::readGlobal<u32>(0x10072e20u);
        dbg_params->words[2] = detail::readGlobal<u32>(0x10072e20u);
        dbg_params->words[3] = detail::readGlobal<u32>(0x10073050u);
        botw::abi::call<void>(0x03490c8cu, detail::readField<u32>(this, 0x8b4), color.ptr(),
                              dbg_params.ptr(), 1u);
    }

    void* const timer = detail::fieldPtr(this, 0x8a8);
    if (botw::abi::call<u32>(0x0378c788u, timer) != 0u &&
        detail::readField<u8>(this, 0x8b0) != 0u && detail::readField<u8>(this, 0x8b1) == 0u) {
        botw::GuestLocal<sead::SafeString> msg(sead::SafeString::fromGuestAddr(0x1007305cu));
        botw::abi::call<void>(0x0359bd24u, msg.ptr(), 0u);
        detail::writeField<u8>(this, 0x8b1, 1u);
    }

    const bool done = detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
                      detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u;
    if (done) {
        if (detail::readField<u8>(this, 0x8be) == 0u)
            return;

        bool ready_to_release = false;
        if (botw::abi::call<u32>(0x0378c788u, timer) != 0u &&
            (detail::readField<u32>(this, 0x8a8) != 0u ||
             detail::readField<u8>(this, 0x8ac) != 0u)) {
            botw::abi::call<void>(0x0378c980u, timer);
            detail::writeField<u8>(this, 0x8bc, 1u);
            botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x8b8), k_one);
            ready_to_release =
                detail::readField<f32>(this, 0x8b8) > detail::readGlobal<f32>(0x10073054u);
        } else if (detail::readField<u8>(this, 0x8bc) != 0u) {
            botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x8b8), k_one);
            ready_to_release =
                detail::readField<f32>(this, 0x8b8) > detail::readGlobal<f32>(0x10073054u);
        }

        if (ready_to_release) {
            if (botw::abi::call<u32>(0x0348ec20u, detail::readField<u32>(this, 0x8b4)) == 0u) {
                detail::writeField<u8>(this, 0x8bd, 1u);
                return;
            }
            detail::writeField<u8>(this, 0x8bd, 1u);
            botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);
            detail::writeField<u8>(this, 0x8be, 0u);
        }
        return;
    }

    const u32 table_mgr =
        detail::readField<u32>(detail::readPtr(detail::ptrOf(mActor), 0x39c), 0xac);
    const void* const interval_ptr = detail::readPtr(this, 0x10);
#if BOTW_GUEST_LAYOUT
    const u32 interval_raw = *static_cast<const volatile u32*>(interval_ptr);
    const u32 interval =
        (std::endian::native == std::endian::little)
            ? (((interval_raw & 0x000000ffu) << 24) | ((interval_raw & 0x0000ff00u) << 8) |
               ((interval_raw & 0x00ff0000u) >> 8) | (interval_raw >> 24))
            : interval_raw;
#else
    const u32 interval = detail::readField<u32>(interval_ptr, 0);
#endif
    const u32 table_idx = detail::readField<u32>(this, 0x0f8);
    const u32 item_idx = detail::readField<u32>(this, 0x0fc);
    const u32 entry_idx = table_idx < 8u ? table_idx : 0u;
    const u32 entry_count = static_cast<u32>(readDropEntryCount(this, entry_idx));
    if (item_idx >= entry_count) {
        detail::writeField<u32>(this, 0x0fc, 0u);
        detail::writeField<u32>(this, 0x100, 0u);
        const u32 next_table = table_idx + 1u;
        detail::writeField<u32>(this, 0x0f8, next_table);
        if (next_table >= 8u) {
            setFinished();
            detail::writeField<u8>(this, 0x0b,
                                   static_cast<u8>(detail::readField<u8>(this, 0x0b) | 4u));
        }
        return;
    }

    if ((detail::readField<u32>(this, 0x8a8) != 0u || detail::readField<u8>(this, 0x8ac) != 0u) &&
        botw::abi::call<u32>(0x0378c788u, timer) == 0u) {
        return;
    }

    const u32 frame = detail::readField<u32>(this, 0x100);
    detail::writeField<u32>(this, 0x100, frame + 1u);
    if (interval == 0u) {
        if (frame != 0u)
            return;
    } else if (frame != (frame / interval) * interval) {
        return;
    }

    if (detail::readField<u32>(this, 0x8a8) != 0u || detail::readField<u8>(this, 0x8ac) != 0u)
        botw::abi::call<void>(0x0378c980u, timer);

    const auto* const entry_str =
        detail::fieldPtr<const sead::SafeString>(this, 0x98 + static_cast<s32>(entry_idx * 0x0cu));
    botw::GuestLocal<sead::FixedSafeString<0x40>> table_name(
        sead::FixedSafeString<0x40>::NoInitTag{});
    initFixedString64(*table_name, 0x10263950u);
    setStringVtable(*table_name, 0x10072c40u);
    copySafeString(*table_name, *entry_str);
    setStringVtable(*table_name, 0x10072c70u);

    if (table_idx >= 4u) {
        const u32 mode = detail::readField<u32>(this, 0x10c);
        if (mode == 0u)
            appendGuestString(*table_name, 0x10073068u);
        else if (mode == 1u)
            appendGuestString(*table_name, 0x10073074u);
        else if (mode == 2u)
            appendGuestString(*table_name, 0x10073080u);
    }

    if (detail::readField<u32>(this, 0x10c) == 2u && detail::readField<u8>(this, 0x112) != 0u &&
        detail::readField<u32>(this, 0x0f8) == 6u && detail::readField<u32>(this, 0x0fc) == 0u) {
        botw::GuestLocal<sead::SafeString> special_name(
            sead::SafeString::fromGuestAddr(0x10073058u));
        const u32 lang_idx = detail::readField<u32>(detail::readGlobalPtr(0x104634acu), 0xe0);
        const u32 region_key = lookupRegionKey(lang_idx);
        if (region_key == 0x00010500u) {
            botw::GuestLocal<sead::SafeString> s(sead::SafeString::fromGuestAddr(0x100730acu));
            botw::abi::call<void>(0x030b0cb8u, special_name.ptr(), s.ptr());
        } else if (region_key == 0x00010600u) {
            botw::GuestLocal<sead::SafeString> s(sead::SafeString::fromGuestAddr(0x100730bcu));
            botw::abi::call<void>(0x030b0cb8u, special_name.ptr(), s.ptr());
        } else if (region_key == 0x00010700u) {
            botw::GuestLocal<sead::SafeString> s(sead::SafeString::fromGuestAddr(0x1007308cu));
            botw::abi::call<void>(0x030b0cb8u, special_name.ptr(), s.ptr());
        } else if (region_key == 0x00010800u) {
            botw::GuestLocal<sead::SafeString> s(sead::SafeString::fromGuestAddr(0x1007309cu));
            botw::abi::call<void>(0x030b0cb8u, special_name.ptr(), s.ptr());
        }

        if (special_name->cstr()[0] != '\0') {
            botw::GuestLocal<be<u8>> flag{};
            *flag.ptr() = 1u;
            special_name->callAssureTermination();
            botw::GuestLocal<sead::FixedSafeString<0x40>> fmt_str(
                sead::FixedSafeString<0x40>::NoInitTag{});
            botw::abi::call<void>(0x022b4b28u, fmt_str.ptr(), detail::globalPtr(0x100730ccu),
                                  special_name->cstr());
            void* const mgr = detail::readGlobalPtr(0x1046d5b0u);
            void* const mgr_obj = detail::readPtr(detail::readPtr(mgr, 0x710), 0);
            const u8 mgr_flag = detail::readField<u8>(mgr, 0x714);
            const u32 ok =
                botw::abi::call<u32>(0x0320fa14u, mgr_obj, flag.ptr(), fmt_str.ptr(), mgr_flag, 1u);
            if (ok != 0u && static_cast<u8>(*flag.ptr()) == 0u) {
                botw::abi::call<void>(0x022b1278u, this, special_name.ptr(), timer,
                                      detail::globalPtr(0x10549dd0u));
                detail::writeField<u32>(this, 0x0fc, detail::readField<u32>(this, 0x0fc) + 1u);
                return;
            }
        }
    }

    const auto* const item_name =
        botw::abi::call<const sead::SafeString*>(0x022afca4u, this, table_mgr, table_name.ptr());
    botw::abi::call<void>(0x022b1278u, this, item_name, timer, detail::globalPtr(0x10549dd0u));

    const f32 k_scale = detail::readGlobal<f32>(0x10072e34u);
    const auto* const g_vec = detail::globalPtr<const sead::Vector3f>(0x10549ddcu);
    for (u32 i = 0; i < 3u; ++i) {
        const s32 entry_off = 0x114 + static_cast<s32>(i * 0x98u);
        const auto* const first_str = detail::fieldPtr<const sead::SafeString>(this, entry_off);
        if (item_name->isEqual(*first_str)) {
            botw::GuestLocal<sead::Vector3f> scaled{};
            scaled->x = static_cast<f32>(g_vec->x) * k_scale;
            scaled->y = static_cast<f32>(g_vec->y) * k_scale;
            scaled->z = static_cast<f32>(g_vec->z) * k_scale;
            botw::abi::call<void>(0x022b1278u, this, detail::fieldPtr(this, entry_off + 0x4c),
                                  nullptr, scaled.ptr());
            break;
        }
        const auto* const second_str =
            detail::fieldPtr<const sead::SafeString>(this, entry_off + 0x4c);
        if (item_name->isEqual(*second_str)) {
            botw::GuestLocal<sead::Vector3f> scaled{};
            scaled->x = static_cast<f32>(g_vec->x) * k_scale;
            scaled->y = static_cast<f32>(g_vec->y) * k_scale;
            scaled->z = static_cast<f32>(g_vec->z) * k_scale;
            botw::abi::call<void>(0x022b1278u, this, detail::fieldPtr(this, entry_off), nullptr,
                                  scaled.ptr());
            break;
        }
    }

    detail::writeField<u32>(this, 0x0fc, detail::readField<u32>(this, 0x0fc) + 1u);
}

bool ItemAmiiboCreateFromDropTable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104896ecu, 0x104896e8u, 0x10072d10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10072c30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10072c20u>>(type);
}

void ItemAmiiboCreateFromDropTable::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x8bd);
    if (val_1 != 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(this, 0x8b4);
    botw::abi::tail_call<void>(0x0348ec20u, val_2);
}

BOTW_EXPORT(0x022adf20, &ItemAmiiboCreateFromDropTable::construct);
BOTW_EXPORT(0x022ae2c8, &ItemAmiiboCreateFromDropTable::init_);
BOTW_EXPORT(0x022ae9e0, &ItemAmiiboCreateFromDropTable::enter_);
BOTW_EXPORT(0x022b2744, &ItemAmiiboCreateFromDropTable::calc_);
BOTW_EXPORT(0x022b3704, &ItemAmiiboCreateFromDropTable::leave_);
BOTW_EXPORT(0x022b5370, &ItemAmiiboCreateFromDropTable::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

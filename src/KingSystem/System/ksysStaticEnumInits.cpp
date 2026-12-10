// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

#include <cstring>

namespace ksys {

namespace {

[[maybe_unused]] constexpr u32 kVecNewAddr = 0x0420cbd8u;
[[maybe_unused]] constexpr u32 kParseEnumEntriesAddr = 0x03c6d9acu;

struct GuestSpan {
    be<u32> begin;
    be<u32> end;
};
BOTW_CHECK_SIZE(GuestSpan, 0x08);

struct GuestStringView {
    be<u32> data;
    be<u32> length;
};
BOTW_CHECK_SIZE(GuestStringView, 0x08);

struct StaticHeaderSpec {
    u32 base = 0;
    u32 w0 = 0;
    u32 w1 = 0;
    u32 w2 = 0;
    u32 w3 = 0;
};

struct EnumTableSpec {
    u32 outer_guard;
    u32 table_dst;
    u32 inner_guard;
    u32 entries_buf;
    u32 entry_count;
    u32 elem_ctor;
    u32 values_str;
    u32 type_name;
    u32 val_guard = 0;
    u32 val_arr = 0;
    u32 val_count = 0;
    u32 v0 = 0, v1 = 0, v2 = 0, v3 = 0, v4 = 0, v5 = 0, v6 = 0, v7 = 0;
};

[[maybe_unused]] inline void writeHeader(const StaticHeaderSpec& hdr) {
#if BOTW_GUEST_LAYOUT
    if (hdr.base == 0u)
        return;
    auto* dst = botw::guest_to_host<be<u32>>(hdr.base);
    dst[0] = hdr.w0;
    dst[1] = hdr.w1;
    dst[2] = hdr.w2;
    dst[3] = hdr.w3;
#else
    (void)hdr;
#endif
}

[[maybe_unused]] inline void initEnumTable(const EnumTableSpec& s) {
#if BOTW_GUEST_LAYOUT
    auto* outer = botw::guest_to_host<be<u32>>(s.outer_guard);
    if (static_cast<u32>(*outer) != 0u)
        return;
    *outer = 1u;
    auto* dst = botw::guest_to_host<be<u32>>(s.table_dst);
    dst[0] = 0u;
    dst[1] = 0u;
    dst[2] = 0u;
    dst[3] = 0u;
    if (s.val_guard != 0u) {
        dst[4] = 0u;
        dst[5] = 0u;
        auto* vg = botw::guest_to_host<be<u32>>(s.val_guard);
        if (static_cast<u32>(*vg) == 0u) {
            *vg = 1u;
            auto* va = botw::guest_to_host<be<u32>>(s.val_arr);
            const u32 vals[8] = {s.v0, s.v1, s.v2, s.v3, s.v4, s.v5, s.v6, s.v7};
            for (u32 k = 0; k < s.val_count; ++k)
                va[k] = vals[k];
        }
    }
    auto* inner = botw::guest_to_host<be<u32>>(s.inner_guard);
    if (static_cast<u32>(*inner) == 0u) {
        *inner = 1u;
        botw::abi::call<void>(kVecNewAddr, botw::guest_to_host<void>(s.entries_buf), s.entry_count,
                              8u, s.elem_ctor);
    }
    const u32 entries_end = s.entries_buf + s.entry_count * 8u;
    botw::GuestLocal<GuestSpan> range;
    range->begin = s.entries_buf;
    range->end = entries_end;
    const u32 values_len =
        static_cast<u32>(std::strlen(botw::guest_to_host<const char>(s.values_str)));
    botw::GuestLocal<GuestStringView> values_sv;
    values_sv->data = s.values_str;
    values_sv->length = values_len;
    botw::abi::call<void>(kParseEnumEntriesAddr, range.ptr(), values_sv.ptr());
    const u32 type_len =
        static_cast<u32>(std::strlen(botw::guest_to_host<const char>(s.type_name)));
    dst[0] = s.type_name;
    dst[1] = type_len;
    dst[2] = s.entries_buf;
    dst[3] = entries_end;
    if (s.val_guard != 0u) {
        dst[4] = s.val_arr;
        dst[5] = s.val_arr + s.val_count * 4u;
    }
#else
    (void)s;
#endif
}

template <StaticHeaderSpec Hdr, EnumTableSpec... Specs>
[[maybe_unused]] void initStaticEnumGroup() {
    writeHeader(Hdr);
    (initEnumTable(Specs), ...);
}

} // namespace

BOTW_EXPORT(0x031806f0, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1054b818u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03181d90, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1054b844u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03184978, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1054b868u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03184ec8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1054b878u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0318fa44, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1054ba5cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03191948, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1054ba6cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x031a318c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1054ba9cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x031ab2e4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1054bbe8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x031b027c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1054bc88u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x031b0884, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1054bc98u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x031d1b04, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1054c0b0u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x031f5b34, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1054c308u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x031f6858, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1054c318u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03464620, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10554ed0u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x034db378, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10555390u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x034eb5f4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10555628u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x034fd500, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10555854u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0354fca4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10556174u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x035582ec, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x105562a4u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0355c3ac, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10556368u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0355fac4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10556398u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03564f78, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x105563b8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03570778, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10556444u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0357325c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x105564b0u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03581eb4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10557aa0u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0358588c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10557ab0u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03596aec, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10557e58u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03596c98, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10557e68u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x035c99ec, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10558168u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x035de330, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x105581f0u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x035e1700, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10558218u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0360fa88, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1055854cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0361a6e8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10558634u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0361c524, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10558644u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0361dfbc, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10558654u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03626be4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10558944u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0365df6c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10558ad8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0366d4d8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10558b28u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03670690, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10558b38u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03716e3c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x105594f4u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0371796c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10559504u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0378991c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10559798u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x037948ac, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1057f3fcu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x037b7ae8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1058029cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x037b8fc8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x105802acu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03824e0c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580850u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0383f77c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580c80u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0383fce4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580c90u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0384b6a4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580ce0u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0384bf38, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580cf0u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03852eb0, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580d04u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03859d6c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580d3cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0385ad5c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580d4cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0385b6a4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580d5cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0385bcac, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580d6cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0385c66c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580d7cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0385f674, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580dacu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0385ff88, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580dbcu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03862718, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580dccu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x038635bc, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580ddcu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03866740, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580e0cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03867bd8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580e1cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x038695f8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580e2cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03869854, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580e3cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0386c73c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580e4cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03873934, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580e98u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03873e1c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580ea8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03875714, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580eb8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x038779e0, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580ec8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03879494, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10580ed8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0387aa7c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1058ceecu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0387aedc, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1058cefcu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0387b1d0, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1058cf0cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0387f7e4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1058cf2cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03880624, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1058cf3cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x038810f0, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1058cf4cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03882070, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1058cf5cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03891100, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1058d0b8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x038e055c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10594a34u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0393fc94, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10595444u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03947898, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10595658u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0394a3a4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x105956a8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03952fa4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x105956fcu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0395facc, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x105957a8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x039642fc, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x105957dcu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0396632c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x105957ecu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03967bd4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x105957fcu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0396a518, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1059580cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0396a9e4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1059581cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x031ade30,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054bc68u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031aefa4u,
                              0x1028df10u, 0x1028df3cu},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031aefa4u,
                              0x1028dfb8u, 0x1028df48u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031aefa4u,
                              0x1028de78u, 0x1028dea0u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031aefa4u,
                              0x1028df54u, 0x1028de30u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031aefa4u,
                              0x1028deb0u, 0x1028ded8u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031aefa4u,
                              0x1028dee4u, 0x1028de6cu}>));
BOTW_EXPORT(0x031af644,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054bc78u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031b0068u,
                              0x1028e2f8u, 0x1028e324u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031b0068u,
                              0x1028e3a0u, 0x1028e330u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031b0068u,
                              0x1028e260u, 0x1028e288u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031b0068u,
                              0x1028e33cu, 0x1028e248u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031b0068u,
                              0x1028e298u, 0x1028e2c0u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031b0068u,
                              0x1028e2ccu, 0x1028e254u}>));
BOTW_EXPORT(0x031b2034,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054bca8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031b2aa0u,
                              0x1028e804u, 0x1028e830u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031b2aa0u,
                              0x1028e8e0u, 0x1028e83cu},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031b2aa0u,
                              0x1028e848u, 0x1028e870u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031b2aa0u,
                              0x1028e974u, 0x1028e7ecu, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031b2aa0u,
                              0x1028e880u, 0x1028e8a8u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031b2aa0u,
                              0x1028e8b4u, 0x1028e7f8u}>));
BOTW_EXPORT(0x031b4cfc,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054bcb8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031b574cu,
                              0x1028ebb8u, 0x1028ebe4u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031b574cu,
                              0x1028ecbcu, 0x1028ebf0u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031b574cu,
                              0x1028ebfcu, 0x1028ec24u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031b574cu,
                              0x1028ed50u, 0x1028eb5cu, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031b574cu,
                              0x1028ec34u, 0x1028ec5cu},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031b574cu,
                              0x1028ec68u, 0x1028eb68u},
                EnumTableSpec{0x1048f49cu, 0x1050169cu, 0x1048f4a0u, 0x1048f4a4u, 4u, 0x031b574cu,
                              0x1028ec94u, 0x1028eb74u}>));
BOTW_EXPORT(0x031b5fa4,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054bcc8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031b66bcu,
                              0x1028eeb4u, 0x1028eee0u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031b66bcu,
                              0x1028ef90u, 0x1028eeecu},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031b66bcu,
                              0x1028eef8u, 0x1028ef20u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031b66bcu,
                              0x1028f024u, 0x1028ee9cu, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031b66bcu,
                              0x1028ef30u, 0x1028eea8u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031b66bcu,
                              0x1028ef5cu, 0x1028ef84u}>));
BOTW_EXPORT(0x031b8424,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054bcd8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031b8b3cu,
                              0x1028f24cu, 0x1028f278u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031b8b3cu,
                              0x1028f328u, 0x1028f284u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031b8b3cu,
                              0x1028f290u, 0x1028f2b8u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031b8b3cu,
                              0x1028f3bcu, 0x1028f1c8u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031b8b3cu,
                              0x1028f2c8u, 0x1028f2f0u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031b8b3cu,
                              0x1028f2fcu, 0x1028f1ecu}>));
BOTW_EXPORT(0x031baf80,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054bce8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031bbae8u,
                              0x1028f590u, 0x1028f5bcu},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031bbae8u,
                              0x1028f694u, 0x1028f5c8u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031bbae8u,
                              0x1028f5d4u, 0x1028f5fcu},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031bbae8u,
                              0x1028f728u, 0x1028f568u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031bbae8u,
                              0x1028f60cu, 0x1028f634u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031bbae8u,
                              0x1028f640u, 0x1028f574u},
                EnumTableSpec{0x1048f49cu, 0x1050169cu, 0x1048f4a0u, 0x1048f4a4u, 4u, 0x031bbae8u,
                              0x1028f66cu, 0x1028f580u}>));
BOTW_EXPORT(0x031c0f4c,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054bcf8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031c1870u,
                              0x1028f9c8u, 0x1028f9f4u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031c1870u,
                              0x1028fa70u, 0x1028fa00u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031c1870u,
                              0x1028f930u, 0x1028f958u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031c1870u,
                              0x1028fa0cu, 0x1028f918u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031c1870u,
                              0x1028f968u, 0x1028f990u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031c1870u,
                              0x1028f99cu, 0x1028f924u}>));
BOTW_EXPORT(0x031c6e44,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054bed0u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031c755cu,
                              0x10290854u, 0x10290880u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031c755cu,
                              0x10290930u, 0x1029088cu},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031c755cu,
                              0x10290898u, 0x102908c0u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031c755cu,
                              0x102909c4u, 0x1029083cu, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031c755cu,
                              0x102908d0u, 0x102908f8u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031c755cu,
                              0x10290904u, 0x10290848u}>));
BOTW_EXPORT(0x031cfa78,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054c0a0u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031d0700u,
                              0x1029158cu, 0x102915b8u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031d0700u,
                              0x10291668u, 0x102915c4u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031d0700u,
                              0x102915d0u, 0x102915f8u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031d0700u,
                              0x102916fcu, 0x10291574u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031d0700u,
                              0x10291608u, 0x10291630u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031d0700u,
                              0x1029163cu, 0x10291580u}>));
BOTW_EXPORT(0x031d93c0,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054c208u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031d9ca8u,
                              0x10291fd8u, 0x10292004u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031d9ca8u,
                              0x102920b4u, 0x10292010u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031d9ca8u,
                              0x1029201cu, 0x10292044u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031d9ca8u,
                              0x10292148u, 0x10291fc0u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031d9ca8u,
                              0x10292054u, 0x1029207cu},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031d9ca8u,
                              0x10292088u, 0x10291fccu}>));
BOTW_EXPORT(0x031da784,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054c218u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031db1d4u,
                              0x10292274u, 0x102922a0u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031db1d4u,
                              0x10292378u, 0x102922acu},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031db1d4u,
                              0x102922b8u, 0x102922e0u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031db1d4u,
                              0x1029240cu, 0x1029224cu, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031db1d4u,
                              0x102922f0u, 0x10292318u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031db1d4u,
                              0x10292324u, 0x10292258u},
                EnumTableSpec{0x1048f4c4u, 0x1050167cu, 0x1048f4c8u, 0x1048f4ccu, 6u, 0x031db1d4u,
                              0x10292204u, 0x102921fcu},
                EnumTableSpec{0x1048f4fcu, 0x1050168cu, 0x1048f500u, 0x1048f504u, 4u, 0x031db1d4u,
                              0x10292470u, 0x1029223cu},
                EnumTableSpec{0x1048f49cu, 0x1050169cu, 0x1048f4a0u, 0x1048f4a4u, 4u, 0x031db1d4u,
                              0x10292350u, 0x10292264u}>));
BOTW_EXPORT(
    0x031dbcfc,
    (&initStaticEnumGroup<StaticHeaderSpec{},
                          EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u,
                                        0x031dc6a4u, 0x10292898u, 0x102928c4u},
                          EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u,
                                        0x031dc6a4u, 0x10292974u, 0x102928d0u},
                          EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u,
                                        0x031dc6a4u, 0x102928dcu, 0x10292904u},
                          EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u,
                                        0x031dc6a4u, 0x10292a08u, 0x10292880u, 0x104869d0u,
                                        0x104869d4u, 7u, 0u, 1u, 2u, 3u, 0u, 1u, 2u, 0u},
                          EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u,
                                        0x031dc6a4u, 0x10292914u, 0x1029288cu},
                          EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u,
                                        0x031dc6a4u, 0x10292940u, 0x10292968u},
                          EnumTableSpec{0x1048f4c4u, 0x1050167cu, 0x1048f4c8u, 0x1048f4ccu, 6u,
                                        0x031dc6a4u, 0x10292838u, 0x102927e0u},
                          EnumTableSpec{0x1048f4fcu, 0x1050168cu, 0x1048f500u, 0x1048f504u, 4u,
                                        0x031dc6a4u, 0x10292a6cu, 0x10292870u}>));
BOTW_EXPORT(0x031df6c0,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054c248u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031dff8cu,
                              0x10292fe8u, 0x10293014u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031dff8cu,
                              0x102930ecu, 0x10293020u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031dff8cu,
                              0x1029302cu, 0x10293054u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031dff8cu,
                              0x10293180u, 0x10292fc0u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031dff8cu,
                              0x10293064u, 0x1029308cu},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031dff8cu,
                              0x10293098u, 0x10292fccu},
                EnumTableSpec{0x1048f49cu, 0x1050169cu, 0x1048f4a0u, 0x1048f4a4u, 4u, 0x031dff8cu,
                              0x102930c4u, 0x10292fd8u}>));
BOTW_EXPORT(0x031e0880,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054c258u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031e0ff4u,
                              0x102932e0u, 0x1029330cu},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031e0ff4u,
                              0x102933bcu, 0x10293318u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031e0ff4u,
                              0x10293324u, 0x1029334cu},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031e0ff4u,
                              0x10293450u, 0x102932c8u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031e0ff4u,
                              0x1029335cu, 0x10293384u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031e0ff4u,
                              0x10293390u, 0x102932d4u}>));
BOTW_EXPORT(0x031e7c50,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054c2a8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031e8a5cu,
                              0x10293eacu, 0x10293ed8u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031e8a5cu,
                              0x10293f54u, 0x10293ee4u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031e8a5cu,
                              0x10293e14u, 0x10293e3cu},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031e8a5cu,
                              0x10293ef0u, 0x10293dfcu, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031e8a5cu,
                              0x10293e4cu, 0x10293e74u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031e8a5cu,
                              0x10293e80u, 0x10293e08u}>));
BOTW_EXPORT(0x031ef014,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054c2e0u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031ef72cu,
                              0x102946c0u, 0x102946ecu},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031ef72cu,
                              0x1029479cu, 0x102946f8u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031ef72cu,
                              0x10294704u, 0x1029472cu},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031ef72cu,
                              0x10294830u, 0x1029469cu, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031ef72cu,
                              0x1029473cu, 0x102946a8u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031ef72cu,
                              0x10294768u, 0x10294790u}>));
BOTW_EXPORT(
    0x031f20c8,
    (&initStaticEnumGroup<StaticHeaderSpec{},
                          EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u,
                                        0x031f2c94u, 0x10294b1cu, 0x10294b48u},
                          EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u,
                                        0x031f2c94u, 0x10294c20u, 0x10294b54u},
                          EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u,
                                        0x031f2c94u, 0x10294b60u, 0x10294b88u},
                          EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u,
                                        0x031f2c94u, 0x10294cb4u, 0x10294af4u, 0x104869d0u,
                                        0x104869d4u, 7u, 0u, 1u, 2u, 3u, 0u, 1u, 2u, 0u},
                          EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u,
                                        0x031f2c94u, 0x10294b98u, 0x10294b00u},
                          EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u,
                                        0x031f2c94u, 0x10294bc4u, 0x10294becu},
                          EnumTableSpec{0x1048f4c4u, 0x1050167cu, 0x1048f4c8u, 0x1048f4ccu, 6u,
                                        0x031f2c94u, 0x10294aacu, 0x1029492cu},
                          EnumTableSpec{0x1048f4fcu, 0x1050168cu, 0x1048f500u, 0x1048f504u, 4u,
                                        0x031f2c94u, 0x10294d18u, 0x10294ae4u},
                          EnumTableSpec{0x1048f49cu, 0x1050169cu, 0x1048f4a0u, 0x1048f4a4u, 4u,
                                        0x031f2c94u, 0x10294bf8u, 0x10294b0cu}>));
BOTW_EXPORT(
    0x031f435c,
    (&initStaticEnumGroup<StaticHeaderSpec{},
                          EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u,
                                        0x031f5074u, 0x10294f5cu, 0x10294f88u},
                          EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u,
                                        0x031f5074u, 0x10295060u, 0x10294f94u},
                          EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u,
                                        0x031f5074u, 0x10294fa0u, 0x10294fc8u},
                          EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u,
                                        0x031f5074u, 0x102950f4u, 0x10294f34u, 0x104869d0u,
                                        0x104869d4u, 7u, 0u, 1u, 2u, 3u, 0u, 1u, 2u, 0u},
                          EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u,
                                        0x031f5074u, 0x10294fd8u, 0x10294f40u},
                          EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u,
                                        0x031f5074u, 0x10295004u, 0x1029502cu},
                          EnumTableSpec{0x1048f49cu, 0x1050169cu, 0x1048f4a0u, 0x1048f4a4u, 4u,
                                        0x031f5074u, 0x10295038u, 0x10294f4cu}>));
BOTW_EXPORT(0x031f7054,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1054c328u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031f793cu,
                              0x102958e0u, 0x1029590cu},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031f793cu,
                              0x10295988u, 0x10295918u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031f793cu,
                              0x10295848u, 0x10295870u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031f793cu,
                              0x10295924u, 0x10295830u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031f793cu,
                              0x10295880u, 0x102958a8u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031f793cu,
                              0x102958b4u, 0x1029583cu}>));
BOTW_EXPORT(0x03591390,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x10557dc4u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x03591b60u,
                              0x102e6830u, 0x102e685cu},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x03591b60u,
                              0x102e68d8u, 0x102e6868u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x03591b60u,
                              0x102e6798u, 0x102e67c0u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x03591b60u,
                              0x102e6874u, 0x102e6780u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x03591b60u,
                              0x102e67d0u, 0x102e67f8u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x03591b60u,
                              0x102e6804u, 0x102e678cu}>));
BOTW_EXPORT(0x036178e4,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x10558610u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x03617ffcu,
                              0x102fbaf0u, 0x102fbb1cu},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x03617ffcu,
                              0x102fbbccu, 0x102fbb28u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x03617ffcu,
                              0x102fbb34u, 0x102fbb5cu},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x03617ffcu,
                              0x102fbc60u, 0x102fbad8u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x03617ffcu,
                              0x102fbb6cu, 0x102fbb94u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x03617ffcu,
                              0x102fbba0u, 0x102fbae4u}>));
BOTW_EXPORT(0x0363c8bc,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x10558a9cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x0363d078u,
                              0x102fee74u, 0x102feea0u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x0363d078u,
                              0x102feff4u, 0x102feeacu},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x0363d078u,
                              0x102feddcu, 0x102fee04u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x0363d078u,
                              0x102fef90u, 0x102fedc4u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x0363d078u,
                              0x102fee14u, 0x102fee3cu},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x0363d078u,
                              0x102fee48u, 0x102fedd0u}>));
BOTW_EXPORT(0x0364c414,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x10558aacu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x0364e614u,
                              0x102ff2b8u, 0x102ff2e4u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x0364e614u,
                              0x102ff6acu, 0x102ff2f0u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x0364e614u,
                              0x102ff2fcu, 0x102ff324u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x0364e614u,
                              0x102ff740u, 0x102ff2a0u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x0364e614u,
                              0x102ff334u, 0x102ff35cu},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x0364e614u,
                              0x102ff368u, 0x102ff2acu}>));
BOTW_EXPORT(0x0365b5a8,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x10558ac8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x0365cd28u,
                              0x103009e4u, 0x10300a10u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x0365cd28u,
                              0x10300cb8u, 0x10300a1cu},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x0365cd28u,
                              0x10300a28u, 0x10300a50u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x0365cd28u,
                              0x10300d4cu, 0x103009ccu, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x0365cd28u,
                              0x10300a60u, 0x10300a88u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x0365cd28u,
                              0x10300a94u, 0x103009d8u}>));
BOTW_EXPORT(0x03661cbc,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x10558ae8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x03662954u,
                              0x10301630u, 0x1030165cu},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x03662954u,
                              0x1030170cu, 0x10301668u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x03662954u,
                              0x10301674u, 0x1030169cu},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x03662954u,
                              0x103017a0u, 0x10301618u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x03662954u,
                              0x103016acu, 0x103016d4u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x03662954u,
                              0x103016e0u, 0x10301624u}>));
BOTW_EXPORT(0x0366b8d4,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x10558b18u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x0366c22cu,
                              0x10301fc0u, 0x10301fecu},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x0366c22cu,
                              0x10302068u, 0x10301ff8u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x0366c22cu,
                              0x10301f28u, 0x10301f50u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x0366c22cu,
                              0x10302004u, 0x10301f10u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x0366c22cu,
                              0x10301f60u, 0x10301f88u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x0366c22cu,
                              0x10301f94u, 0x10301f1cu}>));
BOTW_EXPORT(0x037bf778,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x105802ecu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x037bfffcu,
                              0x1031ba24u, 0x1031ba50u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x037bfffcu,
                              0x1031bb00u, 0x1031ba5cu},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x037bfffcu,
                              0x1031ba68u, 0x1031ba90u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x037bfffcu,
                              0x1031bb94u, 0x1031ba0cu, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x037bfffcu,
                              0x1031baa0u, 0x1031bac8u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x037bfffcu,
                              0x1031bad4u, 0x1031ba18u}>));
BOTW_EXPORT(0x037cb4e4,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1058037cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x037cbdecu,
                              0x1031c72cu, 0x1031c758u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x037cbdecu,
                              0x1031c85cu, 0x1031c764u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x037cbdecu,
                              0x1031c694u, 0x1031c6bcu},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x037cbdecu,
                              0x1031c7f8u, 0x1031c668u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x037cbdecu,
                              0x1031c6ccu, 0x1031c6f4u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x037cbdecu,
                              0x1031c700u, 0x1031c684u}>));
BOTW_EXPORT(0x0387c728,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1058cf1cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x0387d194u,
                              0x1032b240u, 0x1032b26cu},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x0387d194u,
                              0x1032b2e8u, 0x1032b278u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x0387d194u,
                              0x1032b1a8u, 0x1032b1d0u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x0387d194u,
                              0x1032b284u, 0x1032b190u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x0387d194u,
                              0x1032b1e0u, 0x1032b208u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x0387d194u,
                              0x1032b214u, 0x1032b19cu}>));
BOTW_EXPORT(0x03882d38,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1058cf6cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x03883450u,
                              0x1032be88u, 0x1032beb4u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x03883450u,
                              0x1032bf64u, 0x1032bec0u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x03883450u,
                              0x1032beccu, 0x1032bef4u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x03883450u,
                              0x1032bff8u, 0x1032be70u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x03883450u,
                              0x1032bf04u, 0x1032bf2cu},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x03883450u,
                              0x1032bf38u, 0x1032be7cu}>));
BOTW_EXPORT(
    0x03883874,
    (&initStaticEnumGroup<StaticHeaderSpec{},
                          EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u,
                                        0x03883dd0u, 0x1032c078u, 0x1032c0a4u},
                          EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u,
                                        0x03883dd0u, 0x1032c0f4u, 0x1032c0b0u},
                          EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u,
                                        0x03883dd0u, 0x1032c0bcu, 0x1032c0e4u},
                          EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u,
                                        0x03883dd0u, 0x1032c188u, 0x1032c06cu, 0x104869d0u,
                                        0x104869d4u, 7u, 0u, 1u, 2u, 3u, 0u, 1u, 2u, 0u}>));
BOTW_EXPORT(0x038847ec,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1058cf7cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x038852a4u,
                              0x1032c314u, 0x1032c340u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x038852a4u,
                              0x1032c3f0u, 0x1032c34cu},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x038852a4u,
                              0x1032c358u, 0x1032c380u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x038852a4u,
                              0x1032c484u, 0x1032c2fcu, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x038852a4u,
                              0x1032c390u, 0x1032c3b8u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x038852a4u,
                              0x1032c3c4u, 0x1032c308u}>));
BOTW_EXPORT(
    0x0388a82c,
    (&initStaticEnumGroup<StaticHeaderSpec{},
                          EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u,
                                        0x0388ba68u, 0x1032d128u, 0x1032d154u},
                          EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u,
                                        0x0388ba68u, 0x1032d31cu, 0x1032d160u},
                          EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u,
                                        0x0388ba68u, 0x1032d16cu, 0x1032d194u},
                          EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u,
                                        0x0388ba68u, 0x1032d3b0u, 0x1032d100u, 0x104869d0u,
                                        0x104869d4u, 7u, 0u, 1u, 2u, 3u, 0u, 1u, 2u, 0u},
                          EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u,
                                        0x0388ba68u, 0x1032d1a4u, 0x1032d10cu},
                          EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u,
                                        0x0388ba68u, 0x1032d1d0u, 0x1032d1f8u},
                          EnumTableSpec{0x1048f49cu, 0x1050169cu, 0x1048f4a0u, 0x1048f4a4u, 4u,
                                        0x0388ba68u, 0x1032d204u, 0x1032d118u}>));
BOTW_EXPORT(0x038902e8,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1058d0a8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x03890a00u,
                              0x1032db24u, 0x1032db50u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x03890a00u,
                              0x1032dbccu, 0x1032db5cu},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x03890a00u,
                              0x1032da8cu, 0x1032dab4u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x03890a00u,
                              0x1032db68u, 0x1032da74u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x03890a00u,
                              0x1032dac4u, 0x1032daecu},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x03890a00u,
                              0x1032daf8u, 0x1032da80u}>));
BOTW_EXPORT(0x038a1b70,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1058d180u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x038a228cu,
                              0x1032fa0cu, 0x1032fa38u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x038a228cu,
                              0x1032fae8u, 0x1032fa44u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x038a228cu,
                              0x1032fa50u, 0x1032fa78u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x038a228cu,
                              0x1032fb7cu, 0x1032f9f4u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x038a228cu,
                              0x1032fa88u, 0x1032fab0u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x038a228cu,
                              0x1032fabcu, 0x1032fa00u}>));

} // namespace ksys

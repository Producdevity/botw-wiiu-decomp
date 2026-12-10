// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

#include <cstring>

namespace uking::ui {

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

BOTW_EXPORT(0x02ae0628, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10508920u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02ae518c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10508a80u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02afbc04, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10508ee0u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b04c1c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x105095c8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b05274, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x105095ecu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b0ffe4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10509a44u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b132d4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10509bdcu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b17050, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10509ec4u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b17b3c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10509ed4u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b1c30c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050a334u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b25e94, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050a510u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b29220, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050a680u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b29474, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050a690u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b316dc, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050aa20u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b331ec, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050acf8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b333a8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ad08u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b3353c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ad18u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b33814, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ad28u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b339d8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ad38u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b33c14, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ad48u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b33e08, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ad58u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b33f80, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ad68u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b34184, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ad78u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b342b0, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ad88u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b343b8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ad98u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b34808, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050adbcu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b34970, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050adccu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b34a78, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050addcu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b34c80, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050adecu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b35a5c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ae10u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b35a9c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ae20u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b35c10, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ae30u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b35db0, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ae40u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b35eb8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ae50u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b35efc, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ae60u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b360e4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ae84u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b36124, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050ae94u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b36338, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050aea4u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b36620, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050aec8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b367bc, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050aed8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b36978, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050aee8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b36b14, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050aef8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b36cb8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050af08u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b36e5c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050af18u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b37024, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050af28u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b371ac, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050af38u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b372d0, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050af48u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b375b8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050af58u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b37738, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050af68u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b37950, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050af78u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b37ae4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050af88u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b37b28, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050af98u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b37c9c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050afa8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b37da4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050afb8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b37eac, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050afc8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b37ef0, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050afd8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b37f30, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050afe8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b38058, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050aff8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b381d0, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b008u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b382f4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b018u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b38560, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b028u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b38944, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b038u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b38ee8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b048u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b3913c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b058u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b39184, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b068u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b391f8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b078u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b39238, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b088u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b39278, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b098u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b392b8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b0a8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b392f8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b0b8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b39338, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b0c8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b39378, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b0d8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b394c4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b0e8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b39718, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b0f8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b39760, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050b108u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b52a88, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050bcd4u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b5bab0, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050c32cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b61978, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050c5dcu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02b61bd8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1050c5ecu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02e1dc94, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10528eb8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02e543f8, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10529f58u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02e66008, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1052a244u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02e6a9e4, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1052a684u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02ed51dc, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1052d3b4u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02f07888, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1052dfecu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02f09e5c, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1052e29cu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02f87e90, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x1053fa14u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02f9e640, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10540ce0u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02fa4a64, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10541428u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x02fabeec, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10541a68u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0300d540, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x105453ecu, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x03065bc0, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10548da4u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(0x0306c628, (&initStaticEnumGroup<StaticHeaderSpec{
                             0x10548df8u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu}>));
BOTW_EXPORT(
    0x02aa83b4,
    (&initStaticEnumGroup<StaticHeaderSpec{},
                          EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u,
                                        0x02aa8abcu, 0x101a1340u, 0x101a136cu},
                          EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u,
                                        0x02aa8abcu, 0x101a13e8u, 0x101a1378u},
                          EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u,
                                        0x02aa8abcu, 0x101a12a8u, 0x101a12d0u},
                          EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u,
                                        0x02aa8abcu, 0x101a1384u, 0x101a1290u, 0x104869d0u,
                                        0x104869d4u, 7u, 0u, 1u, 2u, 3u, 0u, 1u, 2u, 0u},
                          EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u,
                                        0x02aa8abcu, 0x101a12e0u, 0x101a1308u},
                          EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u,
                                        0x02aa8abcu, 0x101a1314u, 0x101a129cu}>));
BOTW_EXPORT(
    0x02aa8be8,
    (&initStaticEnumGroup<StaticHeaderSpec{},
                          EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u,
                                        0x02aa92f0u, 0x101a15a4u, 0x101a15d0u},
                          EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u,
                                        0x02aa92f0u, 0x101a164cu, 0x101a15dcu},
                          EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u,
                                        0x02aa92f0u, 0x101a150cu, 0x101a1534u},
                          EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u,
                                        0x02aa92f0u, 0x101a15e8u, 0x101a14f4u, 0x104869d0u,
                                        0x104869d4u, 7u, 0u, 1u, 2u, 3u, 0u, 1u, 2u, 0u},
                          EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u,
                                        0x02aa92f0u, 0x101a1544u, 0x101a156cu},
                          EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u,
                                        0x02aa92f0u, 0x101a1578u, 0x101a1500u}>));
BOTW_EXPORT(
    0x02aa9430,
    (&initStaticEnumGroup<StaticHeaderSpec{},
                          EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u,
                                        0x02aa9b38u, 0x101a1808u, 0x101a1834u},
                          EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u,
                                        0x02aa9b38u, 0x101a18b0u, 0x101a1840u},
                          EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u,
                                        0x02aa9b38u, 0x101a1770u, 0x101a1798u},
                          EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u,
                                        0x02aa9b38u, 0x101a184cu, 0x101a1758u, 0x104869d0u,
                                        0x104869d4u, 7u, 0u, 1u, 2u, 3u, 0u, 1u, 2u, 0u},
                          EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u,
                                        0x02aa9b38u, 0x101a17a8u, 0x101a17d0u},
                          EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u,
                                        0x02aa9b38u, 0x101a17dcu, 0x101a1764u}>));
BOTW_EXPORT(0x02b274fc,
            (&initStaticEnumGroup<
                StaticHeaderSpec{0x1050a670u, 0x00000000u, 0x7f800000u, 0x7f7fffffu, 0x008004efu},
                EnumTableSpec{0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x02b27c14u,
                              0x101ac1ccu, 0x101ac1f8u},
                EnumTableSpec{0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x02b27c14u,
                              0x101ac2a8u, 0x101ac204u},
                EnumTableSpec{0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x02b27c14u,
                              0x101ac210u, 0x101ac238u},
                EnumTableSpec{0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x02b27c14u,
                              0x101ac33cu, 0x101ac1b4u, 0x104869d0u, 0x104869d4u, 7u, 0u, 1u, 2u,
                              3u, 0u, 1u, 2u, 0u},
                EnumTableSpec{0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x02b27c14u,
                              0x101ac248u, 0x101ac270u},
                EnumTableSpec{0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x02b27c14u,
                              0x101ac27cu, 0x101ac1c0u}>));
} // namespace uking::ui

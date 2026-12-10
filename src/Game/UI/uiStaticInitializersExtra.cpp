// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

#include <cstring>

namespace uking::ui {

namespace {

[[maybe_unused]] constexpr u32 kVecNewAddr = 0x0420cbd8u;
[[maybe_unused]] constexpr u32 kParseEnumEntriesAddr = 0x03c6d9acu;
[[maybe_unused]] constexpr u32 kOsGetTimeAddr = 0x040050a8u;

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

enum class StaticOpKind : u8 {
    Write8,
    Write16,
    Write32,
    Write64,
    StoreTime64,
    Call1,
    Call2,
    Call5,
};

struct StaticInitOp {
    StaticOpKind kind;
    u32 addr;
    u64 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;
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

[[maybe_unused]] void runStaticOps(const StaticInitOp* ops, s32 count) {
#if BOTW_GUEST_LAYOUT
    for (s32 i = 0; i < count; ++i) {
        const StaticInitOp& op = ops[i];
        switch (op.kind) {
        case StaticOpKind::Write8:
            *botw::guest_to_host<u8>(op.addr) = static_cast<u8>(op.v0);
            break;
        case StaticOpKind::Write16:
            *botw::guest_to_host<be<u16>>(op.addr) = static_cast<u16>(op.v0);
            break;
        case StaticOpKind::Write32:
            *botw::guest_to_host<be<u32>>(op.addr) = static_cast<u32>(op.v0);
            break;
        case StaticOpKind::Write64:
            *botw::guest_to_host<be<u64>>(op.addr) = op.v0;
            break;
        case StaticOpKind::StoreTime64:
            *botw::guest_to_host<be<u64>>(op.addr) = botw::abi::call<u64>(kOsGetTimeAddr);
            break;
        case StaticOpKind::Call1:
            botw::abi::call<void>(op.addr, static_cast<u32>(op.v0));
            break;
        case StaticOpKind::Call2:
            botw::abi::call<void>(op.addr, static_cast<u32>(op.v0), op.v1);
            break;
        case StaticOpKind::Call5:
            botw::abi::call<void>(op.addr, static_cast<u32>(op.v0), op.v1, op.v2, op.v3, op.v4);
            break;
        }
    }
#else
    (void)ops;
    (void)count;
#endif
}

[[maybe_unused]] void initEnumTable(const EnumTableSpec& s) {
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
            for (u32 i = 0; i < s.val_count; ++i)
                va[i] = vals[i];
        }
        dst[4] = s.val_arr;
        dst[5] = s.val_arr + s.val_count * 4u;
    }
    auto* inner = botw::guest_to_host<be<u32>>(s.inner_guard);
    if (static_cast<u32>(*inner) == 0u) {
        *inner = 1u;
        botw::abi::call<void>(kVecNewAddr, s.entries_buf, s.entry_count, 8u, s.elem_ctor);
    }
    const u32 buf_end = s.entries_buf + s.entry_count * 8u;
    dst[2] = s.entries_buf;
    dst[3] = buf_end;

    botw::GuestLocal<GuestSpan> span_arg;
    span_arg->begin = s.entries_buf;
    span_arg->end = buf_end;

    const char* values_cstr = botw::guest_to_host<const char>(s.values_str);
    const u32 values_len = static_cast<u32>(std::strlen(values_cstr));
    botw::GuestLocal<GuestStringView> view_arg;
    view_arg->data = s.values_str;
    view_arg->length = values_len;

    botw::abi::call<void>(kParseEnumEntriesAddr, span_arg.ptr(), view_arg.ptr());

    const char* name_cstr = botw::guest_to_host<const char>(s.type_name);
    dst[0] = s.type_name;
    dst[1] = static_cast<u32>(std::strlen(name_cstr));
#else
    (void)s;
#endif
}

[[maybe_unused]] void initStaticEx_02b148e8() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10509c0cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10509c04u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10509c00u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10509c08u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10509bf0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10509bf8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10509bfcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10509c11u, 0xfeu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10509c10u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 9);
}

[[maybe_unused]] void initStaticEx_02dde7c8() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10528a6cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528a64u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528a60u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528a68u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10528a50u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528a58u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528a5cu, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x02ddf0d0u, 0x101ed8ecu,
                   0x101ed918u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x02ddf0d0u,
                   0x101ed9c8u, 0x101ed924u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x02ddf0d0u, 0x101ed930u,
                   0x101ed958u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x02ddf0d0u, 0x101eda5cu,
                   0x101ed8d4u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x02ddf0d0u, 0x101ed968u,
                   0x101ed990u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x02ddf0d0u, 0x101ed99cu,
                   0x101ed8e0u});
}

[[maybe_unused]] void initStaticEx_02de21f0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10528d10u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d18u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d1cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d20u, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d24u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 5);
}

[[maybe_unused]] void initStaticEx_02de2ef0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10528d28u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d30u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d34u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d6cu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d74u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d40u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d44u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d64u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d60u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d5cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d68u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d70u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d50u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d54u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d90u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d7cu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d4cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d84u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d78u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d38u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d98u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528da8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528da4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d58u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d3cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d9cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528dbcu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e0cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e10u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528dd8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528dc0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e04u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528dc4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d88u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d80u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e3cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d94u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e18u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e40u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e44u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e34u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e00u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528dfcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528da0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528d8cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528df8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528dc8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e30u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e2cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528de8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528db0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528dacu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528db4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e28u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528df4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528df0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e24u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e20u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528decu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e48u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e58u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e1cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528de4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e7cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e80u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e14u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e68u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528db8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e84u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e74u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e70u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e78u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10528d49u, 0xfeu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e6cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e38u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e08u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528ddcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528dd4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528dccu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528dd0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e4cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e64u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e60u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e5cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e50u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528e54u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10528d48u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10528de0u, 0x3f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 88);
}

[[maybe_unused]] void initStaticEx_02e6fca4() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1052ac18u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052ac14u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052ac10u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x1052ac00u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052ac0cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052ac08u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 6);
}

[[maybe_unused]] void initStaticEx_02e8bad0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x1052b768u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b770u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b774u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b784u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7a8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b780u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b778u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b77cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7b8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b794u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b790u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b798u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7d4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7e4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7e8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7d8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7ccu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7f8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7ecu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7f4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7f0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7a4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7b4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7b0u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7c4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7c0u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7bcu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7c8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7e0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b810u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b80cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b804u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b800u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7fcu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1052b789u, 0xfeu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7acu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1052b788u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b79cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b78cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7d0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7a0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b7dcu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b814u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b81cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b820u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b824u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b848u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b83cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b840u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b838u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b834u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b818u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b830u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b82cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b89cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b86cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b870u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b880u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b874u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b878u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b868u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b808u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b8a0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b8a4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b88cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b890u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b828u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b87cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b858u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b8acu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b85cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b894u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b860u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b850u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b854u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b84cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b8b0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b864u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b8c4u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b898u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b8b4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b8c0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b8bcu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b844u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b8a8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b884u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b8b8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1052b888u, 0x3f000000u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 88);
}

[[maybe_unused]] void initStaticEx_02f36ac8() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10530de8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530df0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530df4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e04u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e24u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530df8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e28u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e20u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e2cu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e14u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e00u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e34u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e30u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e4cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e50u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e48u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e18u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e58u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e5cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ea0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e74u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e9cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e98u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530dfcu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e60u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e1cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ed0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530eccu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e54u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ea8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e94u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e90u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e40u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e8cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e88u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ec4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e84u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f00u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ec8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ec0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ebcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ed8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530edcu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ee4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e38u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e3cu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e0cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e64u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e44u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f08u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530eb4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ef4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f0cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f10u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530efcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ef8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f04u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530eb8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e10u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e08u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f14u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f38u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f3cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f18u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f40u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ef0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f24u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f20u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f1cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f48u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f44u, 0x1022a404u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e80u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e78u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e7cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530eecu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ed4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f50u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f4cu, 0x1022a40cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f58u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f54u, 0x1022a3fcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f60u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ee8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ee0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530eb0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530eacu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f28u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f34u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f30u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f2cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e68u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e6cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530e70u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530ea4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f90u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530fb0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f9cu, 0x1022a490u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f98u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f94u, 0x1022a480u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530fa8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f64u, 0x1022a45cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f88u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f8cu, 0x1022a434u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f7cu, 0x1022a418u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f84u, 0x1022a428u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f70u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f78u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f74u, 0x1022a474u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f80u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f6cu, 0x1022a468u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530facu, 0x1022a4a4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530fa0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530fa4u, 0x1022a444u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f68u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530f5cu, 0x1022a450u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 114);
}

[[maybe_unused]] void initStaticEx_02f37e7c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10530fb8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530fc0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530fc4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530fc8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530fd0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530fd4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10530fccu, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_0300c3e0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10545280u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545288u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054528cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452b0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452ecu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452dcu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452c0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452e0u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452e4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545304u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545320u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452a0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545324u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054529cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545300u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545318u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452d0u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545330u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545334u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545338u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054533cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452d4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452d8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452bcu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452ccu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452c8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452c4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054530cu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452b8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452f8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452f4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452fcu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452f0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545328u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054531cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452e8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545314u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452a4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545310u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452b4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545298u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545340u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054538cu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545344u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054532cu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545348u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054534cu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105452a8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545350u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545308u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545354u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054535cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545358u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453b0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453a8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453a4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453b4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453a0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054536cu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453d8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453d4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453d0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453dcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453ccu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545360u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545364u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545368u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453c8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453c4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453c0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054539cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453b8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453bcu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054537cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453e0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453e4u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453e8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105452adu, 0xfeu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545294u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545290u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545384u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105453acu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545398u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545390u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545394u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545370u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545374u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545378u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545380u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105452acu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10545388u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 91);
}

[[maybe_unused]] void initStaticEx_03042328() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10547e04u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547da8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547da0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547dc4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547dbcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547de4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547dc0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547df8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547dc8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547dfcu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547dccu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e08u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547dd0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e00u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ddcu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547decu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547da4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547df0u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547dd8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547de8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547db8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e0cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e10u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e14u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e18u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e1cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e20u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e24u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e28u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e2cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e30u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e34u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e38u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e3cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e40u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e44u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e48u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547df4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e50u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547dd4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e4cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547dacu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e54u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547de0u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e58u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e5cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e60u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e64u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e68u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e6cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e70u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e74u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e78u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e7cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e80u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ef0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ea4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e84u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547edcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547eb4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ee8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ec4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ed8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547eecu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ee4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ed0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ee0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e88u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547eccu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e8cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ec8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e90u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d8cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10547db5u, 0xfeu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e9cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d88u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e98u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547eb0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547db0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ed4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ebcu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10547db4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ea0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ea8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547e94u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ec0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547eb8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547eacu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10547d90u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d98u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d9cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547f08u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547f00u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ef4u, 0x10258cf0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547f0cu, 0x10258d14u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d38u, 0x5u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d3cu, 0x10547ef4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547f18u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547f10u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d34u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d40u, 0x5u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d50u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547f04u, 0x10258ce8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547ef8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d58u, 0x7u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d54u, 0x1046bd68u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547efcu, 0x10258cf4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d5cu, 0x1046bd74u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d30u, 0x10258d08u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547f14u, 0x10258cfcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d70u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d84u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d80u, 0x10258d20u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d60u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d68u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d78u, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d74u, 0x1046bd44u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d6cu, 0x1046bd40u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d7cu, 0x1046bd34u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d48u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d4cu, 0x1046bd5cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d44u, 0x1046bd48u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10547d64u, 0x1046bd3cu, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 123);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x03043ac8u, 0x102588f4u,
                   0x10258920u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x03043ac8u,
                   0x10258a44u, 0x1025892cu});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x03043ac8u, 0x1025885cu,
                   0x10258884u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x03043ac8u, 0x102589e0u,
                   0x10258834u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x03043ac8u, 0x10258894u,
                   0x102588bcu});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x03043ac8u, 0x102588c8u,
                   0x10258840u});
}

[[maybe_unused]] void initStaticEx_03062bf0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10548c58u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c50u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c98u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c60u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548ca4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548ca0u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c9cu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cd0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cccu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cc8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cc0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c5cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cbcu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cb4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c80u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cb8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c7cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c68u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548ca8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10548c65u, 0xfeu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cb0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c78u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cacu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c6cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10548c64u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c84u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c94u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c90u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c8cu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c88u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c70u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c74u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cd8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cd4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cc4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d34u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548ce8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cf4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d48u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d4cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d04u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cdcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d24u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d40u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d3cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548ce0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cf8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cfcu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cecu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d00u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d64u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d38u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d54u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548ce4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d78u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d70u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548cf0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d30u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d7cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d80u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d84u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548da0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d6cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d44u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d14u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d08u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d0cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d18u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d9cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d60u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d5cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d58u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d20u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d98u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d94u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d50u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d90u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d68u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d74u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d8cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d88u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c54u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d2cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d28u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c3cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c38u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d10u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548d1cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10548c40u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c4cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c48u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c14u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c10u, 0x1025b40cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c0cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c2cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c28u, 0x1025b448u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c08u, 0x1025b3f8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c1cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c34u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c24u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c20u, 0x1025b434u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c30u, 0x1025b45cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548c18u, 0x1025b420u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 103);
}

[[maybe_unused]] void initStaticEx_0306b8f4() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10548dc4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548dbcu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548db8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548dc0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548dd0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10548dc8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10548dc8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548dd4u, 0xau, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548de0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10548dd8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10548dd8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548de4u, 0xfu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548df0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10548de8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10548df4u, 0xfu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10548de8u, 0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 16);
}

} // namespace

BOTW_EXPORT(0x02b148e8, &initStaticEx_02b148e8);
BOTW_EXPORT(0x02dde7c8, &initStaticEx_02dde7c8);
BOTW_EXPORT(0x02de21f0, &initStaticEx_02de21f0);
BOTW_EXPORT(0x02de2ef0, &initStaticEx_02de2ef0);
BOTW_EXPORT(0x02e6fca4, &initStaticEx_02e6fca4);
BOTW_EXPORT(0x02e8bad0, &initStaticEx_02e8bad0);
BOTW_EXPORT(0x02f36ac8, &initStaticEx_02f36ac8);
BOTW_EXPORT(0x02f37e7c, &initStaticEx_02f37e7c);
BOTW_EXPORT(0x0300c3e0, &initStaticEx_0300c3e0);
BOTW_EXPORT(0x03042328, &initStaticEx_03042328);
BOTW_EXPORT(0x03062bf0, &initStaticEx_03062bf0);
BOTW_EXPORT(0x0306b8f4, &initStaticEx_0306b8f4);

} // namespace uking::ui

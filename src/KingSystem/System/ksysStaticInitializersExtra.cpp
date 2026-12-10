// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

#include <cstring>

namespace ksys {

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

[[maybe_unused]] void initStaticEx_03180610() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x1054b7f8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b800u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b804u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b808u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b810u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b814u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b80cu, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_031d68d0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1054c0dcu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c0d4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c0d0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c0d8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x1054c0c0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c0c8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c0ccu, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031d76b4u, 0x10291bbcu,
                   0x10291be8u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031d76b4u,
                   0x10291c98u, 0x10291bf4u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031d76b4u, 0x10291c00u,
                   0x10291c28u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031d76b4u, 0x10291d2cu,
                   0x10291ba4u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031d76b4u, 0x10291c38u,
                   0x10291c60u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031d76b4u, 0x10291c6cu,
                   0x10291bb0u});
}

[[maybe_unused]] void initStaticEx_031dd8d8() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1054c244u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c23cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c238u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c240u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x1054c228u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c230u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c234u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031de2d0u, 0x10292c28u,
                   0x10292c54u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031de2d0u,
                   0x10292d04u, 0x10292c60u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031de2d0u, 0x10292c6cu,
                   0x10292c94u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031de2d0u, 0x10292d98u,
                   0x10292c10u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031de2d0u, 0x10292ca4u,
                   0x10292cccu});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031de2d0u, 0x10292cd8u,
                   0x10292c1cu});
}

[[maybe_unused]] void initStaticEx_031e326c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1054c284u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c27cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c278u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c280u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x1054c268u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c270u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c274u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031e3ec4u, 0x1029362cu,
                   0x10293658u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031e3ec4u,
                   0x10293708u, 0x10293664u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031e3ec4u, 0x10293670u,
                   0x10293698u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031e3ec4u, 0x1029379cu,
                   0x10293614u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031e3ec4u, 0x102936a8u,
                   0x102936d0u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031e3ec4u, 0x102936dcu,
                   0x10293620u});
}

[[maybe_unused]] void initStaticEx_031e5dd0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1054c2a4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c29cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c298u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c2a0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x1054c288u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c290u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c294u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031e6a28u, 0x10293ae4u,
                   0x10293b10u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031e6a28u,
                   0x10293b8cu, 0x10293b1cu});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031e6a28u, 0x10293a4cu,
                   0x10293a74u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031e6a28u, 0x10293b28u,
                   0x102939f8u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031e6a28u, 0x10293a84u,
                   0x10293a1cu});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031e6a28u, 0x10293ab0u,
                   0x10293ad8u});
}

[[maybe_unused]] void initStaticEx_031ec898() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1054c2d4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c2ccu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c2c8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c2d0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x1054c2b8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c2c0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c2c4u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031eda84u, 0x10294398u,
                   0x102943c4u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031eda84u,
                   0x1029449cu, 0x102943d0u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031eda84u, 0x102943dcu,
                   0x10294404u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031eda84u, 0x10294530u,
                   0x10294334u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031eda84u, 0x10294414u,
                   0x10294358u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031eda84u, 0x10294440u,
                   0x10294468u});
    initEnumTable({0x1048f49cu, 0x1050169cu, 0x1048f4a0u, 0x1048f4a4u, 4u, 0x031eda84u, 0x10294474u,
                   0x10294364u});
    initEnumTable({0x1048f4c4u, 0x1050167cu, 0x1048f4c8u, 0x1048f4ccu, 6u, 0x031eda84u, 0x102942e0u,
                   0x10294104u});
    initEnumTable({0x1048f4fcu, 0x1050168cu, 0x1048f500u, 0x1048f504u, 4u, 0x031eda84u, 0x10294594u,
                   0x10294318u});
}

[[maybe_unused]] void initStaticEx_031f57e0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1054c300u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c304u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x1054c2f0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c2fcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c2f8u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 5);
}

[[maybe_unused]] void initStaticEx_031f9274() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1054c354u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c34cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c348u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c350u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x1054c338u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c340u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c344u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_031fad08() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x1054c358u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c364u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c360u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

[[maybe_unused]] void initStaticEx_031fd480() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1054c38cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c384u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c380u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c388u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x1054c370u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c378u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c37cu, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x031fea84u, 0x10296274u,
                   0x102962a0u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x031fea84u,
                   0x10296350u, 0x102962acu});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x031fea84u, 0x102962b8u,
                   0x102962e0u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x031fea84u, 0x102963e4u,
                   0x1029625cu, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x031fea84u, 0x102962f0u,
                   0x10296318u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x031fea84u, 0x10296324u,
                   0x10296268u});
}

[[maybe_unused]] void initStaticEx_031ff848() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x1054c5a0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c5acu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c5a8u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

[[maybe_unused]] void initStaticEx_03205110() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x1054c5b0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c5b8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c5bcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c5c0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c5c8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c5ccu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054c5c4u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_0342a148() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10553f48u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10553f54u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10553f50u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

[[maybe_unused]] void initStaticEx_034705bc() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10554f20u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554f2cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554f28u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10554f31u, 0xfeu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10554f30u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 5);
}

[[maybe_unused]] void initStaticEx_03479d4c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10555058u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555064u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555060u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10555069u, 0xfeu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10555068u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 5);
}

[[maybe_unused]] void initStaticEx_03481f88() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write8, 0x10555088u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10555089u, 0xfeu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10555078u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555084u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555080u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 5);
}

[[maybe_unused]] void initStaticEx_034ccac4() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10555218u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555224u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555220u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

[[maybe_unused]] void initStaticEx_034dbd70() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x105553a0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105553acu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105553a8u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

[[maybe_unused]] void initStaticEx_034dd728() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x105553b0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105553b8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105553bcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105553c0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105553c8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105553ccu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105553c4u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_034ec808() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10555638u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555644u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555640u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

[[maybe_unused]] void initStaticEx_034ee9f0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10555658u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10555648u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555654u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555650u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 4);
}

[[maybe_unused]] void initStaticEx_034fc2dc() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x105557b8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105557c0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105557c4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105557d8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105557d4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105557d0u, 0x3efcfd09u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105557ccu, 0x3e40c0adu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105557c8u, 0x3e28a8b1u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 8);
}

[[maybe_unused]] void initStaticEx_034fd790() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10555884u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055587cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555878u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555880u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10555868u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555870u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555874u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_034fe264() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x105558a4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055589cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555898u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105558a0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10555888u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555890u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555894u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_034ff4b4() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x105558c4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105558bcu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105558b8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105558c0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x105558a8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105558b0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105558b4u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_03545ba8() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x105560d0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105560dcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105560d8u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

[[maybe_unused]] void initStaticEx_03549128() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1055613cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556144u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556138u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556140u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10556128u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556130u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556134u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_0354bc18() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10556148u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556154u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556150u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

[[maybe_unused]] void initStaticEx_0354f108() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10556170u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055616cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556168u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10556158u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556164u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556160u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 6);
}

[[maybe_unused]] void initStaticEx_035513cc() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1055619cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105561a0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556198u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105561a4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10556188u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556190u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556194u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105561a8u, 0x44160000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105561acu, 0x43200000u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 9);
}

[[maybe_unused]] void initStaticEx_03555fec() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10556274u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556278u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055627cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556270u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10556260u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556268u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055626cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556288u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556280u, 0x44660000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556284u, 0x43820000u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 10);
}

[[maybe_unused]] void initStaticEx_0355ad84() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10556344u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055633cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556338u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556340u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10556328u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556330u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556334u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_0355b5f4() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10556364u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055635cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556358u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556360u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10556348u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556350u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556354u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_0355efd8() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1055638cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556388u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556394u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556390u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10556378u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556384u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556380u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_0356a12c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x105563e4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105563dcu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105563d8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105563e0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x105563c8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105563d0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105563d4u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_0356c84c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1055640cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556410u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556408u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556414u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x105563f8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556404u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556400u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556424u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556420u, 0x102e3634u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105563f4u, 0xc3e10000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105563f0u, 0x80000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105563e8u, 0xc3fa0000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055641cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105563ecu, 0xc4960000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556418u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 15);
}

[[maybe_unused]] void initStaticEx_0356d8c4() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10556440u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055643cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556438u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10556428u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556434u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556430u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 6);
}

[[maybe_unused]] void initStaticEx_03571650() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10556474u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556470u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055646cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10556458u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556460u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556464u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556468u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_03571fd8() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10556478u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556480u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556484u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055648cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556488u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556490u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556494u, 0x8004efu, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x03572714u, 0x102e3a48u,
                   0x102e3a74u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x03572714u,
                   0x102e3b24u, 0x102e3a80u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x03572714u, 0x102e3a8cu,
                   0x102e3ab4u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x03572714u, 0x102e3bb8u,
                   0x102e3a30u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x03572714u, 0x102e3ac4u,
                   0x102e3aecu});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x03572714u, 0x102e3af8u,
                   0x102e3a3cu});
}

[[maybe_unused]] void initStaticEx_03580958() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10557a7cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557a74u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557a70u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557a78u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10557a60u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557a68u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557a6cu, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_0358166c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10557a9cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557a94u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557a90u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557a98u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10557a80u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557a88u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557a8cu, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_03587b0c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10557ad4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557ad8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557adcu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10557ac0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557ac8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557accu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557ae4u, 0x43a00000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557ad0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557ae0u, 0x43b40000u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 9);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x0358826cu, 0x102e57d8u,
                   0x102e5804u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x0358826cu,
                   0x102e5880u, 0x102e5810u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x0358826cu, 0x102e5740u,
                   0x102e5768u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x0358826cu, 0x102e581cu,
                   0x102e5710u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x0358826cu, 0x102e5778u,
                   0x102e57a0u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x0358826cu, 0x102e57acu,
                   0x102e5734u});
}

[[maybe_unused]] void initStaticEx_0358fed4() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10557d48u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557d50u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557d54u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557db8u, 0x102e6610u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557dbcu, 0x3f70a3d7u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557dc0u, 0x3eaeae6bu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557d60u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557d58u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557d38u, 0x102e66b0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557d5cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557d44u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557d64u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557d3cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557d40u, 0x102e66c0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 14);
}

[[maybe_unused]] void initStaticEx_03592790() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10557dd8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557de4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557de0u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

[[maybe_unused]] void initStaticEx_035942e0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10557e2cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e30u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e28u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e34u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10557e18u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e20u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e24u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557decu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557de8u, 0x102e7138u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557df4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557df0u, 0x102e7158u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e00u, 0x102e7184u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e14u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557dfcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e04u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e10u, 0x102e7148u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e0cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e08u, 0x102e7190u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557df8u, 0x102e716cu, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 19);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x03595540u, 0x102e6e5cu,
                   0x102e6e88u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x03595540u,
                   0x102e6fa4u, 0x102e6e94u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x03595540u, 0x102e6dc4u,
                   0x102e6decu});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x03595540u, 0x102e6f40u,
                   0x102e6dacu, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x03595540u, 0x102e6dfcu,
                   0x102e6e24u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x03595540u, 0x102e6e30u,
                   0x102e6db8u});
}

[[maybe_unused]] void initStaticEx_0359646c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10557e54u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e4cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e48u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e50u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10557e38u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e40u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e44u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_035983c8() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10557e80u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e88u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e8cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557ea4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e7cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557ea0u, 0x102e7fe0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e94u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557eacu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557ea8u, 0x102e7fecu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e9cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e98u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e78u, 0x102e8010u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557eb4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557eb0u, 0x102e7ff8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557ebcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557e90u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557eb8u, 0x102e8004u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 17);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x03598b70u, 0x102e7d04u,
                   0x102e7d30u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x03598b70u,
                   0x102e7de0u, 0x102e7d3cu});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x03598b70u, 0x102e7d48u,
                   0x102e7d70u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x03598b70u, 0x102e7e74u,
                   0x102e7cecu, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x03598b70u, 0x102e7d80u,
                   0x102e7da8u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x03598b70u, 0x102e7db4u,
                   0x102e7cf8u});
}

[[maybe_unused]] void initStaticEx_03599d24() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10557ec0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557ec8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557eccu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557ed0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557ed8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557edcu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557ed4u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_0359b304() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10557f8cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557f90u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557f94u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10557f78u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557f84u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557f80u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557f74u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557f88u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557f70u, 0x102e8380u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 9);
}

[[maybe_unused]] void initStaticEx_0359dbdc() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10557fbcu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557fc4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557fb8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557fc0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10557fa8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557fb4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557fb0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557fa4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557fa0u, 0x102e894cu, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 9);
}

[[maybe_unused]] void initStaticEx_035a0504() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10557fd0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557fd8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557fdcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557fe0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557fe8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557fecu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557fe4u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_035ee8c0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10558278u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558274u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558270u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10558260u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055826cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558268u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 6);
}

[[maybe_unused]] void initStaticEx_035f2ecc() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x105582b0u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105582acu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105582a8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10558298u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105582a4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105582a0u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 6);
}

[[maybe_unused]] void initStaticEx_035f5500() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x105582d4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105582d0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105582ccu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x105582b8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105582c0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105582c4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105582c8u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x035f6c7cu, 0x102f57ccu,
                   0x102f57f8u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x035f6c7cu,
                   0x102f5a58u, 0x102f5804u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x035f6c7cu, 0x102f5810u,
                   0x102f5838u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x035f6c7cu, 0x102f5aecu,
                   0x102f57a4u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x035f6c7cu, 0x102f5848u,
                   0x102f5870u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x035f6c7cu, 0x102f587cu,
                   0x102f57b0u});
}

[[maybe_unused]] void initStaticEx_035fc290() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10558318u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558314u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558310u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10558300u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055830cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558308u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 6);
}

[[maybe_unused]] void initStaticEx_035ffc10() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1055833cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558334u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558330u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558338u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10558320u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558328u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055832cu, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_03604718() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x105584b8u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105584b4u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105584b0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x105584a0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105584acu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105584a8u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 6);
}

[[maybe_unused]] void initStaticEx_0361506c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10558574u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558578u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558570u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055857cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10558560u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558568u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055856cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558598u, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055859cu, 0x9u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105585a0u, 0xcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105585a4u, 0xau, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105585a8u, 0x12u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105585acu, 0xeu, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 13);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x03616f7cu, 0x102fb050u,
                   0x102fb07cu});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x03616f7cu,
                   0x102fb200u, 0x102fb088u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x03616f7cu, 0x102fafb8u,
                   0x102fafe0u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x03616f7cu, 0x102fb19cu,
                   0x102faf6cu, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x03616f7cu, 0x102faff0u,
                   0x102fb018u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x03616f7cu, 0x102fb024u,
                   0x102faf78u});
}

[[maybe_unused]] void initStaticEx_0362709c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10558958u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558964u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558960u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

[[maybe_unused]] void initStaticEx_0362e5fc() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1055899cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589a0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558998u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589a4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10558988u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558990u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558994u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589a8u, 0x3ea0d97cu, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 8);
}

[[maybe_unused]] void initStaticEx_03637574() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x105589f4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589fcu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589f0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589f8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x105589e0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589e8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589ecu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd78u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bda4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd90u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bdd4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd98u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bddcu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bdc0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd84u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bda0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bde0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bdb4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd80u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd7cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bde8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bdc8u, 0x3f19999au, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bdccu, 0x3f19999au, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558a00u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558a04u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd8cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bda8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd94u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bdd0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bdbcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bdb8u, 0x3f19999au, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bde4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bdacu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558a08u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 34);
}

[[maybe_unused]] void initStaticEx_036646b4() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10558b14u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558b0cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558b08u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558b10u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10558af8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558b00u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558b04u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_03787b1c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10559794u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055978cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559788u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559790u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10559778u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559780u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559784u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x03788f74u, 0x10318d9cu,
                   0x10318dc8u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x03788f74u,
                   0x10318e44u, 0x10318dd4u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x03788f74u, 0x10318d04u,
                   0x10318d2cu});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x03788f74u, 0x10318de0u,
                   0x10318cd4u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x03788f74u, 0x10318d3cu,
                   0x10318d64u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x03788f74u, 0x10318d70u,
                   0x10318cf8u});
}

[[maybe_unused]] void initStaticEx_0378bfcc() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x105597a8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105597b4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105597b0u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

[[maybe_unused]] void initStaticEx_03790b68() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x1057f3d0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1057f3dcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1057f3d8u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

[[maybe_unused]] void initStaticEx_037938cc() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x1057f3e0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1057f3ecu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1057f3e8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1057f3f0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1057f3f8u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1057f3f4u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 6);
}

[[maybe_unused]] void initStaticEx_037d77a8() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x105804e8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105804f4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105804f0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105804fau, 0x40u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105804fbu, 0xffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105804f9u, 0x40u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105804f8u, 0x40u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_037dff0c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x105805e0u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105805e8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105805ecu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105805f8u, 0x3f73f3f1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105805fcu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105805f4u, 0x3eaaaa9fu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105805f0u, 0x3e3cbccfu, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_037e7404() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10580680u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580688u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058068cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806a8u, 0x1031f248u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806a0u, 0x1031f238u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806acu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806a4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806c8u, 0x1031f288u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806c0u, 0x1031f278u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806e8u, 0x1031f2c8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806fcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806b0u, 0x1031f258u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806b8u, 0x1031f268u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580704u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058070cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580708u, 0x1031f2f8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580700u, 0x1031f2e8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580690u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580710u, 0x1031f22cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806d4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806f4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058069cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806f8u, 0x1031f2d8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806dcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806d0u, 0x1031f298u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058071cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806e0u, 0x1031f2b8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580694u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806f0u, 0x1031f21cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806c4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806d8u, 0x1031f2a8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806e4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806b4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580724u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806bcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058067cu, 0x105806a0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580678u, 0x11u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580698u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806ccu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580714u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580718u, 0x1031f214u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580720u, 0x1031f308u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105806ecu, 0x10263910u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 43);
}

[[maybe_unused]] void initStaticEx_037f32d8() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10580780u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580788u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058078cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807b0u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807acu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807a4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580790u, 0x1031fe50u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807b4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580778u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058077cu, 0x10580790u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807c4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580794u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580798u, 0x1031fe60u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807a0u, 0x1031fe70u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807b8u, 0x3f276c8bu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807ccu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807c0u, 0x3d2c0831u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807d8u, 0x3e28a8b1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807a8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807e0u, 0x3efcfd09u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807bcu, 0x3dd4fdf4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807e4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807c8u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807d4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807d0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058079cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807dcu, 0x3e40c0adu, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 27);
}

[[maybe_unused]] void initStaticEx_037fad24() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x105807e8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807f0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807f4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807f8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580804u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580824u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580820u, 0x3e9ba5e3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058081cu, 0x3d5d2f1bu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580814u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105807fcu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580800u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580810u, 0x3d2c0831u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580818u, 0x3e9ba5e3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058080cu, 0x3dd4fdf4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580808u, 0x3f276c8bu, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 15);
}

[[maybe_unused]] void initStaticEx_0380107c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10580828u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580830u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580834u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058083cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580838u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580840u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580844u, 0x8004efu, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x03802eacu, 0x10320adcu,
                   0x10320b08u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x03802eacu,
                   0x10320e38u, 0x10320b14u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x03802eacu, 0x10320b20u,
                   0x10320b48u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x03802eacu, 0x10320eccu,
                   0x10320ac4u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x03802eacu, 0x10320b58u,
                   0x10320b80u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x03802eacu, 0x10320b8cu,
                   0x10320ad0u});
}

[[maybe_unused]] void initStaticEx_0382ccd0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10580874u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580870u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058087cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580878u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10580860u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580868u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058086cu, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x0382e32cu, 0x10323a98u,
                   0x10323ac4u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x0382e32cu,
                   0x10323b40u, 0x10323ad0u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x0382e32cu, 0x10323a00u,
                   0x10323a28u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x0382e32cu, 0x10323adcu,
                   0x103239b4u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x0382e32cu, 0x10323a38u,
                   0x10323a60u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x0382e32cu, 0x10323a6cu,
                   0x103239f4u});
}

[[maybe_unused]] void initStaticEx_03832910() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10580894u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058089cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580890u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580898u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10580880u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580888u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058088cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808b8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808a0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808bcu, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808a4u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808a8u, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808acu, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808b0u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808c0u, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808c4u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808c8u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808b4u, 0x5u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 18);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x038332e0u, 0x10323fa8u,
                   0x10323fd4u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x038332e0u,
                   0x10324050u, 0x10323fe0u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x038332e0u, 0x10323f10u,
                   0x10323f38u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x038332e0u, 0x10323fecu,
                   0x10323ef8u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x038332e0u, 0x10323f48u,
                   0x10323f70u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x038332e0u, 0x10323f7cu,
                   0x10323f04u});
}

[[maybe_unused]] void initStaticEx_0385905c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10580d34u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580d2cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580d28u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580d30u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10580d18u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580d24u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580d20u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580d38u, 0x4080900u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 8);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x03859c64u, 0x103279b4u,
                   0x103279e0u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x03859c64u,
                   0x10327a5cu, 0x103279ecu});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x03859c64u, 0x1032791cu,
                   0x10327944u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x03859c64u, 0x103279f8u,
                   0x10327894u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x03859c64u, 0x10327954u,
                   0x1032797cu});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x03859c64u, 0x10327988u,
                   0x1032790cu});
}

[[maybe_unused]] void initStaticEx_0386cdb0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10580e7cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580e74u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580e70u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580e78u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10580e60u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580e68u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580e6cu, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_038915fc() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x1058d0c8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d0d4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d0d0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d0e8u, 0x3ecccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d0f4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d0f0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d0ecu, 0x3ecccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d0dcu, 0x3e4ccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d0e4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d0e0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d0d8u, 0x3e4ccccdu, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 11);
}

[[maybe_unused]] void initStaticEx_038a18c0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x1058d160u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d15cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d158u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d164u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x1058d148u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d150u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d154u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d17cu, 0x6u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d168u, 0x1032f92cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d16cu, 0x1047c8f0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d170u, 0xau, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d172u, 0x6u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d173u, 0x6u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d17eu, 0xau, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d17fu, 0xau, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d17du, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d174u, 0x1032f92cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d178u, 0x1047c908u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d171u, 0x4u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 19);
}

[[maybe_unused]] void initStaticEx_038d28b0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x1058d490u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d49cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d498u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d4a1u, 0xfeu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d4a0u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 5);
}

[[maybe_unused]] void initStaticEx_038de564() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x1058d4a8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d4b4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d4b0u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

[[maybe_unused]] void initStaticEx_038df388() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x1058d4b8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d4c4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d4c0u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

[[maybe_unused]] void initStaticEx_038e9748() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10594a58u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10594a69u, 0xfeu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10594a68u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10594a48u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594a54u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594a50u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594a64u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594a5cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594a60u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 9);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x038e9ea0u, 0x10334870u,
                   0x1033489cu});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x038e9ea0u,
                   0x1033494cu, 0x103348a8u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x038e9ea0u, 0x103348b4u,
                   0x103348dcu});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x038e9ea0u, 0x103349e0u,
                   0x10334858u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x038e9ea0u, 0x103348ecu,
                   0x10334914u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x038e9ea0u, 0x10334920u,
                   0x10334864u});
}

[[maybe_unused]] void initStaticEx_038edcac() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10594aacu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594aa8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ab4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ab0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10594a98u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594aa4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594aa0u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_038f0444() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10594b24u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594b1cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594b18u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594b20u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10594b08u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594b10u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594b14u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_038f0b60() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10594b28u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594b34u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594b30u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

[[maybe_unused]] void initStaticEx_038f0f48() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10594b54u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594b50u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594b4cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10594b38u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594b40u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594b44u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594b48u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x038f1dd0u, 0x10335800u,
                   0x1033582cu});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x038f1dd0u,
                   0x103358dcu, 0x10335838u});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x038f1dd0u, 0x10335844u,
                   0x1033586cu});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x038f1dd0u, 0x10335970u,
                   0x103357e8u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x038f1dd0u, 0x1033587cu,
                   0x103358a4u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x038f1dd0u, 0x103358b0u,
                   0x103357f4u});
}

[[maybe_unused]] void initStaticEx_038f837c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10594c44u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c3cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c38u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c40u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10594c28u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c30u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c34u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
    initEnumTable({0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x038f94a8u, 0x10336214u,
                   0x10336240u});
    initEnumTable({0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x038f94a8u,
                   0x103362f0u, 0x1033624cu});
    initEnumTable({0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x038f94a8u, 0x10336258u,
                   0x10336280u});
    initEnumTable({0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x038f94a8u, 0x10336384u,
                   0x103361e4u, 0x104869d0u, 0x104869d4u, 7u, 0x0u, 0x1u, 0x2u, 0x3u, 0x0u, 0x1u,
                   0x2u, 0x0u});
    initEnumTable({0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x038f94a8u, 0x10336290u,
                   0x103362b8u});
    initEnumTable({0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x038f94a8u, 0x103362c4u,
                   0x103361f0u});
}

[[maybe_unused]] void initStaticEx_038fdb48() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10594c60u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c68u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c6cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c4cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c70u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c5cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c7cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c48u, 0x10336a68u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c78u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c54u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c50u, 0x10336a6cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c58u, 0x10336a70u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c74u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 13);
}

[[maybe_unused]] void initStaticEx_03900ca0() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10594cb8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594cc0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594cc4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c9cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594c98u, 0x10336e8cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594cacu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594cd0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594cccu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ca4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594cb4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ca0u, 0x10336e94u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ca8u, 0x10336e88u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594cb0u, 0x10336e80u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594cc8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594cd4u, 0x8004efu, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 15);
}

[[maybe_unused]] void initStaticEx_039018d4() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10594cecu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594cf4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ce8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594cf0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10594cd8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ce0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ce4u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_0390212c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10594d14u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594d10u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594d0cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10594cf8u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594d00u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594d04u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594d08u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_03948148() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10595668u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595670u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595674u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595680u, 0x3e4ccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595684u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1059567cu, 0x3e4ccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595678u, 0x3f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_0394987c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10595688u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595690u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595694u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105956a0u, 0x3e4ccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105956a4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1059569cu, 0x3e4ccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595698u, 0x3f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 7);
}

[[maybe_unused]] void initStaticEx_0395c454() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::Write32, 0x10595790u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595794u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::StoreTime64, 0x10595780u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1059578cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595788u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 5);
}

[[maybe_unused]] void initStaticEx_0396b93c() {
    static constexpr StaticInitOp kOps0[] = {
        {StaticOpKind::StoreTime64, 0x10595830u, 0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1059583cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595838u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticOps(kOps0, 3);
}

} // namespace

BOTW_EXPORT(0x03180610, &initStaticEx_03180610);
BOTW_EXPORT(0x031d68d0, &initStaticEx_031d68d0);
BOTW_EXPORT(0x031dd8d8, &initStaticEx_031dd8d8);
BOTW_EXPORT(0x031e326c, &initStaticEx_031e326c);
BOTW_EXPORT(0x031e5dd0, &initStaticEx_031e5dd0);
BOTW_EXPORT(0x031ec898, &initStaticEx_031ec898);
BOTW_EXPORT(0x031f57e0, &initStaticEx_031f57e0);
BOTW_EXPORT(0x031f9274, &initStaticEx_031f9274);
BOTW_EXPORT(0x031fad08, &initStaticEx_031fad08);
BOTW_EXPORT(0x031fd480, &initStaticEx_031fd480);
BOTW_EXPORT(0x031ff848, &initStaticEx_031ff848);
BOTW_EXPORT(0x03205110, &initStaticEx_03205110);
BOTW_EXPORT(0x0342a148, &initStaticEx_0342a148);
BOTW_EXPORT(0x034705bc, &initStaticEx_034705bc);
BOTW_EXPORT(0x03479d4c, &initStaticEx_03479d4c);
BOTW_EXPORT(0x03481f88, &initStaticEx_03481f88);
BOTW_EXPORT(0x034ccac4, &initStaticEx_034ccac4);
BOTW_EXPORT(0x034dbd70, &initStaticEx_034dbd70);
BOTW_EXPORT(0x034dd728, &initStaticEx_034dd728);
BOTW_EXPORT(0x034ec808, &initStaticEx_034ec808);
BOTW_EXPORT(0x034ee9f0, &initStaticEx_034ee9f0);
BOTW_EXPORT(0x034fc2dc, &initStaticEx_034fc2dc);
BOTW_EXPORT(0x034fd790, &initStaticEx_034fd790);
BOTW_EXPORT(0x034fe264, &initStaticEx_034fe264);
BOTW_EXPORT(0x034ff4b4, &initStaticEx_034ff4b4);
BOTW_EXPORT(0x03545ba8, &initStaticEx_03545ba8);
BOTW_EXPORT(0x03549128, &initStaticEx_03549128);
BOTW_EXPORT(0x0354bc18, &initStaticEx_0354bc18);
BOTW_EXPORT(0x0354f108, &initStaticEx_0354f108);
BOTW_EXPORT(0x035513cc, &initStaticEx_035513cc);
BOTW_EXPORT(0x03555fec, &initStaticEx_03555fec);
BOTW_EXPORT(0x0355ad84, &initStaticEx_0355ad84);
BOTW_EXPORT(0x0355b5f4, &initStaticEx_0355b5f4);
BOTW_EXPORT(0x0355efd8, &initStaticEx_0355efd8);
BOTW_EXPORT(0x0356a12c, &initStaticEx_0356a12c);
BOTW_EXPORT(0x0356c84c, &initStaticEx_0356c84c);
BOTW_EXPORT(0x0356d8c4, &initStaticEx_0356d8c4);
BOTW_EXPORT(0x03571650, &initStaticEx_03571650);
BOTW_EXPORT(0x03571fd8, &initStaticEx_03571fd8);
BOTW_EXPORT(0x03580958, &initStaticEx_03580958);
BOTW_EXPORT(0x0358166c, &initStaticEx_0358166c);
BOTW_EXPORT(0x03587b0c, &initStaticEx_03587b0c);
BOTW_EXPORT(0x0358fed4, &initStaticEx_0358fed4);
BOTW_EXPORT(0x03592790, &initStaticEx_03592790);
BOTW_EXPORT(0x035942e0, &initStaticEx_035942e0);
BOTW_EXPORT(0x0359646c, &initStaticEx_0359646c);
BOTW_EXPORT(0x035983c8, &initStaticEx_035983c8);
BOTW_EXPORT(0x03599d24, &initStaticEx_03599d24);
BOTW_EXPORT(0x0359b304, &initStaticEx_0359b304);
BOTW_EXPORT(0x0359dbdc, &initStaticEx_0359dbdc);
BOTW_EXPORT(0x035a0504, &initStaticEx_035a0504);
BOTW_EXPORT(0x035ee8c0, &initStaticEx_035ee8c0);
BOTW_EXPORT(0x035f2ecc, &initStaticEx_035f2ecc);
BOTW_EXPORT(0x035f5500, &initStaticEx_035f5500);
BOTW_EXPORT(0x035fc290, &initStaticEx_035fc290);
BOTW_EXPORT(0x035ffc10, &initStaticEx_035ffc10);
BOTW_EXPORT(0x03604718, &initStaticEx_03604718);
BOTW_EXPORT(0x0361506c, &initStaticEx_0361506c);
BOTW_EXPORT(0x0362709c, &initStaticEx_0362709c);
BOTW_EXPORT(0x0362e5fc, &initStaticEx_0362e5fc);
BOTW_EXPORT(0x03637574, &initStaticEx_03637574);
BOTW_EXPORT(0x036646b4, &initStaticEx_036646b4);
BOTW_EXPORT(0x03787b1c, &initStaticEx_03787b1c);
BOTW_EXPORT(0x0378bfcc, &initStaticEx_0378bfcc);
BOTW_EXPORT(0x03790b68, &initStaticEx_03790b68);
BOTW_EXPORT(0x037938cc, &initStaticEx_037938cc);
BOTW_EXPORT(0x037d77a8, &initStaticEx_037d77a8);
BOTW_EXPORT(0x037dff0c, &initStaticEx_037dff0c);
BOTW_EXPORT(0x037e7404, &initStaticEx_037e7404);
BOTW_EXPORT(0x037f32d8, &initStaticEx_037f32d8);
BOTW_EXPORT(0x037fad24, &initStaticEx_037fad24);
BOTW_EXPORT(0x0380107c, &initStaticEx_0380107c);
BOTW_EXPORT(0x0382ccd0, &initStaticEx_0382ccd0);
BOTW_EXPORT(0x03832910, &initStaticEx_03832910);
BOTW_EXPORT(0x0385905c, &initStaticEx_0385905c);
BOTW_EXPORT(0x0386cdb0, &initStaticEx_0386cdb0);
BOTW_EXPORT(0x038915fc, &initStaticEx_038915fc);
BOTW_EXPORT(0x038a18c0, &initStaticEx_038a18c0);
BOTW_EXPORT(0x038d28b0, &initStaticEx_038d28b0);
BOTW_EXPORT(0x038de564, &initStaticEx_038de564);
BOTW_EXPORT(0x038df388, &initStaticEx_038df388);
BOTW_EXPORT(0x038e9748, &initStaticEx_038e9748);
BOTW_EXPORT(0x038edcac, &initStaticEx_038edcac);
BOTW_EXPORT(0x038f0444, &initStaticEx_038f0444);
BOTW_EXPORT(0x038f0b60, &initStaticEx_038f0b60);
BOTW_EXPORT(0x038f0f48, &initStaticEx_038f0f48);
BOTW_EXPORT(0x038f837c, &initStaticEx_038f837c);
BOTW_EXPORT(0x038fdb48, &initStaticEx_038fdb48);
BOTW_EXPORT(0x03900ca0, &initStaticEx_03900ca0);
BOTW_EXPORT(0x039018d4, &initStaticEx_039018d4);
BOTW_EXPORT(0x0390212c, &initStaticEx_0390212c);
BOTW_EXPORT(0x03948148, &initStaticEx_03948148);
BOTW_EXPORT(0x0394987c, &initStaticEx_0394987c);
BOTW_EXPORT(0x0395c454, &initStaticEx_0395c454);
BOTW_EXPORT(0x0396b93c, &initStaticEx_0396b93c);

} // namespace ksys

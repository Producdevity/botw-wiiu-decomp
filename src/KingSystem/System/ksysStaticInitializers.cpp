// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace ksys {

namespace {

enum class StaticOpKind : u8 {
    Write8,
    Write16,
    Write32,
    Write64,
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

[[maybe_unused]] void runStaticInit(const StaticInitOp* ops, s32 count) {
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

[[maybe_unused]] void initStatic_03180410() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1054b7dcu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b7e8u, 0x29u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b7e0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b7ecu, 0x2fu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b7e4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b7d8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b7f0u, 0x2au, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 7);
}

[[maybe_unused]] void initStatic_03180da4() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1054b828u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b834u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1054b840u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b82cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b838u, 0x1028b53cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b83cu, 0x1046cf58u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1054b842u, 0xbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1054b843u, 0x6u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b830u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1054b841u, 0x4u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 10);
}

[[maybe_unused]] void initStatic_03183f38() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1054b85cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b860u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b864u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b858u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b854u, 0x3f490fdbu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 5);
}

[[maybe_unused]] void initStatic_03185624() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1054b898u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8a0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8c0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b890u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8a8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8b4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8a4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8bcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8acu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8ccu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8b8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8d0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b888u, 0x3c0efa35u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8c8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8e0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b894u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b89cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8b0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8c4u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8dcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8d4u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8e4u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8d8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b88cu, 0x4032b8c2u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 24);
}

[[maybe_unused]] void initStatic_031859ac() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1054b8ecu, 0x4032b8c2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b914u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b920u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8fcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8e8u, 0x3c0efa35u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b904u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b928u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b91cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8f8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b908u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b92cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b918u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8f4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b930u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b910u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b900u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b924u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b934u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b8f0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b90cu, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 20);
}

[[maybe_unused]] void initStatic_031888e8() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1054b950u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b954u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b958u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b95cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b960u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b964u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b938u, 0x3c0efa35u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b940u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b968u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b96cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b93cu, 0x4032b8c2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b944u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b94cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b948u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b970u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b974u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b978u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b97cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b980u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b984u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b988u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b98cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b990u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b994u, 0xbf800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 24);
}

[[maybe_unused]] void initStatic_031898f4() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1054b9c0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9bcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9e8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9e0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9b8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9c4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9ecu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9dcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9b4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9c8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9f0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9d8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9ccu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9a4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9d0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9d4u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9e4u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9a0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9f4u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9b0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9a8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b998u, 0x3c0efa35u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9acu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b99cu, 0x4032b8c2u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 24);
}

[[maybe_unused]] void initStatic_0318f754() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1054ba14u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9fcu, 0x3c0efa35u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba18u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba1cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba20u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba24u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba28u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba04u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba2cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba30u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba00u, 0x4032b8c2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba34u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054b9f8u, 0x40490fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba38u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba0cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba3cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba08u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba40u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba44u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba48u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba4cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba50u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba54u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba10u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054ba58u, 0xbf800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 25);
}

[[maybe_unused]] void initStatic_031a835c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1054bbdcu, 0xff7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1054bbe0u, 0xff7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_0342554c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10553e00u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10553dfcu, 0x102c35f0u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_0344226c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105546ecu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546c8u, 0x102c71d4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546e0u, 0x102c70fcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546dcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546e8u, 0x102c71e0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546f0u, 0x102c714cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546ccu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546d8u, 0x102c70f8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546d4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546f4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546d0u, 0x102c70f4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546e4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f6a4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546fcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546f8u, 0x102c70dcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554704u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554700u, 0x102c7100u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055470cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554708u, 0x102c7154u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554714u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554710u, 0x102c711cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055471cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554718u, 0x102c71f8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554724u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554720u, 0x102c715cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f6b0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055472cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554728u, 0x102c7164u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554734u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554730u, 0x102c716cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f6bcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055473cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554738u, 0x102c7174u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554744u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554740u, 0x102c717cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f6c8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055474cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554748u, 0x102c70e4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554754u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554750u, 0x102c70ecu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055475cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554758u, 0x102c7184u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554764u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554760u, 0x102c7124u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055476cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554768u, 0x102c718cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f6d4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554774u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554770u, 0x102c7204u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055477cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554778u, 0x102c7214u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554784u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554780u, 0x102c7194u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055478cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554788u, 0x102c712cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554794u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554790u, 0x102c7224u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f6e0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055479cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554798u, 0x102c70e4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547a4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547a0u, 0x102c70ecu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f6ecu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547acu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547a8u, 0x102c7204u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547b4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547b0u, 0x102c7214u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f6f8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547bcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547b8u, 0x102c719cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547c4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547c0u, 0x102c7134u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f704u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547d4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547ccu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547c8u, 0x102c71a4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547d0u, 0x102c71acu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f710u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547dcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547d8u, 0x102c7234u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547e4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547e0u, 0x102c7104u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547ecu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547e8u, 0x102c7108u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547f4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547f0u, 0x102c71b4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f71cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547fcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105547f8u, 0x102c713cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554804u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554800u, 0x102c710cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055480cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554808u, 0x102c7144u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554814u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554810u, 0x102c7110u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f728u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055481cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554818u, 0x102c71bcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554824u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554820u, 0x102c7114u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055482cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554828u, 0x102c7118u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554834u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554830u, 0x102c71c4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f734u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546bcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546b8u, 0x102c71ecu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546c4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105546c0u, 0x102c71ccu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 109);
}

[[maybe_unused]] void initStatic_03446f64() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1055487cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055488cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554894u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554890u, 0x102c754cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554880u, 0x102c75d8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554860u, 0x102c75b8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554898u, 0x102c7954u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554884u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055489cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055486cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554888u, 0x102c7544u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554870u, 0x102c75c8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548a0u, 0x102c7554u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554850u, 0x102c7520u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554878u, 0x102c75d0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554858u, 0x102c75b0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055485cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554854u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554874u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554864u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548a4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554868u, 0x102c75c0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f740u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548dcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548c8u, 0x102c7528u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548e0u, 0x102c7534u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548acu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548d4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548ccu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548b4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548c0u, 0x102c7524u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548d0u, 0x102c752cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548a8u, 0x102c75e0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548b8u, 0x102c75f0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548e4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548c4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548f0u, 0x102c75f8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548e8u, 0x102c7804u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548fcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548f8u, 0x102c7600u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548ecu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548d8u, 0x102c7530u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548f4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548b0u, 0x102c75e8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105548bcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f74cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055490cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554904u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554908u, 0x102c7960u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554900u, 0x102c7810u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554914u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554910u, 0x102c7970u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055491cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554918u, 0x102c7984u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f758u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554924u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554920u, 0x102c7714u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055492cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554928u, 0x102c7724u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554934u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554930u, 0x102c7824u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055493cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554938u, 0x102c7734u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554944u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554940u, 0x102c7998u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055494cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554948u, 0x102c7838u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554954u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554950u, 0x102c79acu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055495cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554958u, 0x102c7850u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554964u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554960u, 0x102c79c0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055496cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554968u, 0x102c7714u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554974u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554970u, 0x102c79d0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055497cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554978u, 0x102c7734u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554984u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554980u, 0x102c79e8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055498cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554988u, 0x102c77b4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f764u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549ccu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549c0u, 0x102c7874u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549b0u, 0x102c7a0cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554998u, 0x102c7508u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549a0u, 0x102c7608u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549d0u, 0x102c79fcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554990u, 0x102c75acu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549a4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549c8u, 0x102c7508u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549b8u, 0x102c7868u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554994u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549a8u, 0x102c79fcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549bcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549acu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549b4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055499cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549d4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549c4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f770u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a00u, 0x102c75f8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549dcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549e4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a14u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549f8u, 0x102c7600u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549ecu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549e0u, 0x102c7538u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a0cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a1cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a18u, 0x102c7618u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549fcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a04u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a10u, 0x102c7744u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549f4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549e8u, 0x102c7530u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549d8u, 0x102c7610u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105549f0u, 0x102c7524u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a08u, 0x102c7804u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f77cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a24u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a20u, 0x102c7a1cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a2cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a28u, 0x102c7a30u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a34u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a30u, 0x102c7a44u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a3cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a38u, 0x102c7a5cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a44u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a40u, 0x102c7a1cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a4cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a48u, 0x102c7a30u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a54u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a5cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a58u, 0x102c7620u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a68u, 0x102c7a80u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a6cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a60u, 0x102c7a74u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a50u, 0x102c75acu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a64u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f794u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a84u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a74u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a88u, 0x102c7764u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a80u, 0x102c7754u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a7cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a70u, 0x102c7610u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a78u, 0x102c7628u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a8cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f7a0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a94u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a90u, 0x102c7774u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a9cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554a98u, 0x102c7880u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554aa4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554aa0u, 0x102c7a8cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f7acu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ab4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554abcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554aa8u, 0x102c75acu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554aacu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ab8u, 0x102c7620u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ab0u, 0x102c7508u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f7b8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ac0u, 0x102c7610u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ad4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ad0u, 0x102c7618u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ac4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ac8u, 0x102c7744u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554accu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f7c4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554adcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ad8u, 0x102c7898u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f7d0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ae4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ae0u, 0x102c7610u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f7dcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554aecu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ae8u, 0x102c7a9cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554af4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554af0u, 0x102c7ab0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554afcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554af8u, 0x102c78acu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b04u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b00u, 0x102c7ac4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b0cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b08u, 0x102c7ab0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b14u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b10u, 0x102c78acu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f7e8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b30u, 0x102c7508u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b18u, 0x102c75acu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b20u, 0x102c7630u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b1cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b34u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b2cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b28u, 0x102c7620u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b24u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f7f4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b3cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b38u, 0x102c7610u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b44u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b50u, 0x102c7744u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b54u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b48u, 0x102c7600u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b4cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b40u, 0x102c7524u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f800u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b5cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b58u, 0x102c7adcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f80cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b64u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b60u, 0x102c7610u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f818u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b6cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b68u, 0x102c7aecu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f824u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b70u, 0x102c7610u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b74u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f830u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bb4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bb0u, 0x102c7a1cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b80u, 0x102c7b1cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b78u, 0x102c7afcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bb8u, 0x102c7a30u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b84u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ba8u, 0x102c77b4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b90u, 0x102c79d0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bacu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b9cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b7cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b94u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ba0u, 0x102c79e8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b98u, 0x102c7734u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b8cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bbcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ba4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554b88u, 0x102c7714u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f83cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bc4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bd8u, 0x102c7640u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554be0u, 0x102c755cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bc0u, 0x102c753cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554becu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bd0u, 0x102c7638u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554be8u, 0x102c7b3cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bccu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bd4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bc8u, 0x102c7540u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bdcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554be4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f848u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c14u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bf0u, 0x102c7648u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c08u, 0x102c7660u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c10u, 0x102c7668u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c1cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c00u, 0x102c7658u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bfcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bf8u, 0x102c7650u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c18u, 0x102c7670u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c04u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554bf4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c0cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f854u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c24u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c20u, 0x102c7564u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c2cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c28u, 0x102c7566u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c34u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c30u, 0x102c7568u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c3cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c38u, 0x102c756au, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c44u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c40u, 0x102c756cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c4cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c48u, 0x102c756eu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f860u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c74u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c7cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c70u, 0x102c7b54u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c78u, 0x102c7784u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c68u, 0x102c75acu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c64u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c54u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c50u, 0x102c75acu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c60u, 0x102c78c0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c5cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c6cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c58u, 0x102c7b48u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f86cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c94u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c80u, 0x102c77c8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c98u, 0x102c7b70u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c84u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c8cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c88u, 0x102c7b64u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c90u, 0x102c78d0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554c9cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ca4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ca0u, 0x102c7b80u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ca8u, 0x102c7794u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cacu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f878u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cd4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cb0u, 0x102c7b90u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cdcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cbcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cccu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cc0u, 0x102c77a4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cb8u, 0x102c7b9cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cc8u, 0x102c77d4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cd8u, 0x102c78e0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cc4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cd0u, 0x102c7bacu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cb4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f884u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ce4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cecu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cf4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ce0u, 0x102c7678u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cf0u, 0x102c7bbcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ce8u, 0x102c7680u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f890u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cfcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d04u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d08u, 0x102c7bc8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554cf8u, 0x102c78f4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d0cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d00u, 0x102c7688u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f89cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d2cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d44u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d38u, 0x102c76a0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d10u, 0x102c7570u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d14u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d1cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d48u, 0x102c76b0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d24u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d28u, 0x102c7510u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d18u, 0x102c7690u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d4cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d20u, 0x102c7578u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d30u, 0x102c7698u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d34u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d3cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d40u, 0x102c76a8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f8a8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d6cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d5cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d88u, 0x102c758au, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d74u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d8cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d64u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d84u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d78u, 0x102c7586u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d50u, 0x102c7580u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d70u, 0x102c76bbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d80u, 0x102c7588u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d60u, 0x102c76b8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d54u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d68u, 0x102c7584u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d7cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d58u, 0x102c7582u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f8b4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554db4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554dbcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d98u, 0x102c7900u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554dccu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d90u, 0x102c7bd8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554db8u, 0x102c7924u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554da4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554dc8u, 0x102c7930u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554dc0u, 0x102c76c0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554dacu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d94u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554d9cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554db0u, 0x102c7918u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554da0u, 0x102c790cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554da8u, 0x102c7be8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554dc4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f8c0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554df4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554dd4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554dd8u, 0x102c758cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554dd0u, 0x102c76c8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554de8u, 0x102c7518u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ddcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554de4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554de0u, 0x102c7bf8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554decu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554df0u, 0x102c7510u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f8ccu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554dfcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554df8u, 0x102c7594u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e04u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e00u, 0x102c7596u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e0cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e08u, 0x102c7598u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e14u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e10u, 0x102c7584u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e1cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e18u, 0x102c76d0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f8d8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e40u, 0x102c7be8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e3cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e2cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e38u, 0x102c76e4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e20u, 0x102c76d4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e24u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e44u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e28u, 0x102c793cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e34u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e30u, 0x102c76dcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f8e4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e5cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e50u, 0x102c76f4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e58u, 0x102c76fcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e48u, 0x102c76ecu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e54u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e4cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f8f0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e6cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e64u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e60u, 0x102c7704u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e68u, 0x102c770cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f8fcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e74u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e70u, 0x102c7948u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e7cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e78u, 0x102c7564u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e84u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e80u, 0x102c7566u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e8cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e88u, 0x102c756cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f908u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e94u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e90u, 0x102c759cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e9cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554e98u, 0x102c75a4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f914u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055483cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554838u, 0x102c7564u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554844u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554840u, 0x102c7594u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055484cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554848u, 0x102c7568u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f920u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ea4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ea0u, 0x102c7c04u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f92cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554eb4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554eacu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554ea8u, 0x102c77e0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10554eb0u, 0x102c7c14u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1046f938u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 459);
}

[[maybe_unused]] void initStatic_03466054() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x10554ee0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f970u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f974u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f978u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f98cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f99cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f9a0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f9acu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f9b0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f9b4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f9b8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f9c8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f9dcu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f9e8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f9ecu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10554ee1u, 0xfeu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f9f0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046f9f4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa04u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa14u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa18u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa24u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa28u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa2cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa30u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa40u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa50u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa60u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa64u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa68u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa7cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa80u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa8cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fa9cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046faa0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fab8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fabcu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fac8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fadcu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046faf8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb04u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb14u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb18u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb1cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb30u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb38u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb3cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb40u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb44u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb48u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb4cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb54u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb58u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb5cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb60u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb64u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb68u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb70u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb7cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb80u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb8cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb90u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb94u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fb98u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fba8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fbbcu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fbc8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fbccu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fbd0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fbd4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fbe4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fbf4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fc04u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fc08u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fc0cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fc20u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fc34u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fc44u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fc4cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fc70u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fc80u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fc88u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fcacu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fcbcu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fcc0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fcc4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fce8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fcf4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fcf8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fcfcu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd00u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd10u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd24u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd30u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd34u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd38u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd3cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd4cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd60u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd68u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd6cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd70u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd74u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd78u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd7cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd88u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fd9cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fda4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fdacu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fdb4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fdb8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fdc4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fdd8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fde0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fde4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fde8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fdecu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fdf0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fe00u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fe14u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fe20u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fe24u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fe28u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fe2cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fe34u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1046fe3cu, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 126);
}

[[maybe_unused]] void initStatic_03471320() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x10554f34u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10554f35u, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_034726e4() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x10554f38u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10554f39u, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03472a80() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x10554f3au, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10554f3bu, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_034730ac() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x10554f3cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10554f3du, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03473c50() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x10554f3eu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10554f3fu, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03475eac() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x10554f44u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10554f45u, 0xfeu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555050u, 0x1u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_0347604c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x10555054u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10555055u, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_0347a698() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x1055506cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055506du, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_0347ff64() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x10555070u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10555071u, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03484354() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x1055508au, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055508bu, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_0348500c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x1055508cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055508du, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_034c4eb0() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10555204u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10555211u, 0xfeu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055520cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10555210u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555200u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10555208u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 6);
}

[[maybe_unused]] void initStatic_034ce330() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write16, 0x10555228u, 0x1ffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055522au, 0x22u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055522cu, 0x3fu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055522eu, 0x122u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555230u, 0xdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555232u, 0x1022u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555234u, 0x1b6u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555236u, 0x12u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555238u, 0x1f8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055523au, 0x21u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055523cu, 0xd8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055523eu, 0x1021u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555240u, 0x1bu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555242u, 0x1122u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555244u, 0x36u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555246u, 0x112u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555248u, 0x1b0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055524au, 0x11u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055524cu, 0x92u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055524eu, 0x1012u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555250u, 0x38u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555252u, 0x121u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555254u, 0x1c0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555256u, 0x20u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555258u, 0x7u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055525au, 0x222u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055525cu, 0x49u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055525eu, 0x2022u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555260u, 0x124u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555262u, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555264u, 0x30u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555266u, 0x111u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555268u, 0x12u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055526au, 0x1112u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055526cu, 0x18u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055526eu, 0x1121u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555270u, 0x90u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555272u, 0x1011u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555274u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555276u, 0x1222u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555278u, 0x24u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055527au, 0x102u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055527cu, 0x180u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055527eu, 0x10u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555280u, 0x120u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555282u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555284u, 0x6u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555286u, 0x212u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555288u, 0xc0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055528au, 0x1020u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055528cu, 0x9u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055528eu, 0x2122u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555290u, 0x48u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555292u, 0x2021u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555294u, 0x10u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555296u, 0x1111u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x10555298u, 0x8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055529au, 0x2121u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055529cu, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x1055529eu, 0x1212u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x105552a0u, 0x20u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x105552a2u, 0x101u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x105552a4u, 0x80u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x105552a6u, 0x1010u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x105552a8u, 0x100u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x105552aau, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x105552acu, 0x40u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x105552aeu, 0x2020u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x105552b0u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x105552b2u, 0x202u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x105552b4u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write16, 0x105552b6u, 0x2222u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 72);
}

[[maybe_unused]] void initStatic_03551df4() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105561d4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105561d0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105561b4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105561b0u, 0x102e1070u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105561bcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105561ccu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105561c0u, 0x102e1080u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105561c4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105561c8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105561b8u, 0x102e1078u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 10);
}

[[maybe_unused]] void initStatic_03552318() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105561d8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105561dcu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03554748() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x1055623cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10556244u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03557540() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105562a0u, 0x42a00000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055628cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556294u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055629cu, 0x43b40000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556298u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556290u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 6);
}

[[maybe_unused]] void initStatic_035599cc() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105562b4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562b8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562c0u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562c8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562c4u, 0x102e1e1cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562d0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562e8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562ccu, 0x102e1e38u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562d8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562d4u, 0x102e1e54u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556308u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562e4u, 0x102e1e8cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556304u, 0x102e1ef4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556310u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562bcu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055630cu, 0x102e1f10u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556318u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562e0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562f0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562dcu, 0x102e1e70u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562ecu, 0x102e1ea4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556314u, 0x102e1f2cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556320u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562f8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562f4u, 0x102e1ec0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556300u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105562fcu, 0x102e1edcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055631cu, 0x102e1f48u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 28);
}

[[maybe_unused]] void initStatic_03572ecc() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1055649cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10556498u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105564a4u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105564a8u, 0x43b40000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105564acu, 0x42a00000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105564a0u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 6);
}

[[maybe_unused]] void initStatic_03589f78() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10557af4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557aecu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557ae8u, 0x102e5c34u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557af0u, 0x102e5c2cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557afcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557af8u, 0x102e5c48u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557b04u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557b00u, 0x102e5c54u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 8);
}

[[maybe_unused]] void initStatic_035ad6f4() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10557ff8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558004u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558008u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558000u, 0x40c90fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055800cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558010u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558014u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558018u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055801cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10557ffcu, 0x40490fdbu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 10);
}

[[maybe_unused]] void initStatic_035bf384() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1055811cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558118u, 0x40c90fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558114u, 0x40490fdbu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_035c72f4() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558160u, 0x40490fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558164u, 0x40c90fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558144u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558140u, 0x102ea834u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055814cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558148u, 0x102ea90cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558154u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055815cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055813cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558158u, 0x102ea8a4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558150u, 0x102ea86cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558138u, 0x102ea8d8u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 12);
}

[[maybe_unused]] void initStatic_035cedb0() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10472854u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472850u, 0x102eb53cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472868u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472864u, 0x102eb658u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047287cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472878u, 0x102eb554u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472890u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047288cu, 0x102eb670u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104728a4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104728a0u, 0x102eb384u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104728b8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104728b4u, 0x102eb39cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104728ccu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104728c8u, 0x102eb3b4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104728e0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104728dcu, 0x102eb3ccu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104728f4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104728f0u, 0x102eb68cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472908u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472904u, 0x102eb6a0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047291cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472918u, 0x102eb6b4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472930u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047292cu, 0x102eb6c8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472944u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472940u, 0x102eb6dcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472958u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472954u, 0x102eb6f0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047296cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472968u, 0x102eb570u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472980u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047297cu, 0x102eb584u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472994u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472990u, 0x102eb704u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104729a8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104729a4u, 0x102eb720u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104729bcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104729b8u, 0x102eb734u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104729d0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104729ccu, 0x102eb748u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104729e4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104729e0u, 0x102eb75cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104729f8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104729f4u, 0x102eb48cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a0cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a08u, 0x102eb770u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a20u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a1cu, 0x102eb790u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a34u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a30u, 0x102eb7a8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a48u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a44u, 0x102eb7c0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a5cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a58u, 0x102eb7dcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a70u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a6cu, 0x102eb59cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a84u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a80u, 0x102eb5b0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a98u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472a94u, 0x102eb7f8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472aacu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472aa8u, 0x102eb814u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ac0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472abcu, 0x102eb830u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ad4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ad0u, 0x102eb4a0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ae8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ae4u, 0x102eb4b4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472afcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472af8u, 0x102eb4c8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b10u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b0cu, 0x102eb84cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b24u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b20u, 0x102eb5c4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b38u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b34u, 0x102eb5e0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b4cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b48u, 0x102eb5fcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b60u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b5cu, 0x102eb618u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b74u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b70u, 0x102eb638u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x10472cb0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b88u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b84u, 0x102eb3e4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b9cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472b98u, 0x102eb3fcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472bb0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472bacu, 0x102eb414u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472bc4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472bc0u, 0x102eb868u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472bd8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472bd4u, 0x102eb888u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472becu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472be8u, 0x102eb8a8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c00u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472bfcu, 0x102eb42cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c14u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c10u, 0x102eb444u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c28u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c24u, 0x102eb45cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c3cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c38u, 0x102eb474u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c50u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c4cu, 0x102eb4dcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c64u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c60u, 0x102eb4f8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c78u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c74u, 0x102eb8c8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c8cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c88u, 0x102eb514u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ca0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472c9cu, 0x102eb528u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x10472cbcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558178u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 115);
}

[[maybe_unused]] void initStatic_035d21e8() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10472d54u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472d7cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472d90u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472d8cu, 0x102ec234u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472d64u, 0x102ebf5cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e1cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472da0u, 0x102ec248u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472dccu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472d14u, 0x102ec0fcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472cecu, 0x102ec0e4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472de0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472df4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ddcu, 0x102ec284u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472df0u, 0x102ec298u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472db4u, 0x102ec25cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472d40u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472d50u, 0x102ebf44u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472d2cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472d18u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472d28u, 0x102ec218u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472d3cu, 0x102ebf2cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472da4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472d68u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472db8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472d78u, 0x102ebf74u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e04u, 0x102ec118u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472dc8u, 0x102ec270u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e08u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e18u, 0x102ec12cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e30u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472cf0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472d04u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472d00u, 0x102ec200u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e2cu, 0x102ec2acu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e44u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ebcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e40u, 0x102ec2c8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f34u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f0cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ef4u, 0x102ec384u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e58u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e54u, 0x102ec2dcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ea8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e90u, 0x102ec034u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ee0u, 0x102ec368u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ee4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e7cu, 0x102ec304u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f1cu, 0x102ec158u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ea4u, 0x102ec318u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472eccu, 0x102ec350u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f08u, 0x102ec144u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ed0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472eb8u, 0x102ec338u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ef8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f20u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f30u, 0x102ec3a0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f48u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f44u, 0x102ec3bcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472fd4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472fe8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e68u, 0x102ec2f0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e94u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f5cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f58u, 0x102ec3d8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e80u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472e6cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f70u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f6cu, 0x102ec048u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f84u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f80u, 0x102ec05cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472fa8u, 0x102ec3f4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f98u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ffcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472ff8u, 0x102ec1c0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047300cu, 0x102ec1e0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472fe4u, 0x102ec1a4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472fd0u, 0x102ec188u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472f94u, 0x102ec070u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472facu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473010u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472fbcu, 0x102ec16cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10472fc0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1047314cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473038u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473074u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104730d8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104730acu, 0x102ebfecu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104730e8u, 0x102ec084u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104730d4u, 0x102ec01cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104730b0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473088u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473070u, 0x102ec430u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047305cu, 0x102ec410u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473024u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473034u, 0x102ebfa4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104730c0u, 0x102ec004u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104730c4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047309cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473100u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104730ecu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473048u, 0x102ebfbcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473060u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047304cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473020u, 0x102ebf8cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x104730fcu, 0x102ec0a0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473114u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473098u, 0x102ebfd4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473084u, 0x102ec450u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473110u, 0x102ec470u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473128u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047313cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473138u, 0x102ec0d0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10473124u, 0x102ec0bcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x10473158u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 114);
}

[[maybe_unused]] void initStatic_035dc07c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105581d0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105581d4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105581c0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105581c4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105581d8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105581b8u, 0x13u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105581bcu, 0x1047aee8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105581e0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105581e4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105581e8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105581dcu, 0x3e800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105581ecu, 0x3e800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105581ccu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105581c8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 14);
}

[[maybe_unused]] void initStatic_035e00a8() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558210u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055820cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558200u, 0x8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558204u, 0x1047afb8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558208u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558214u, 0x8004efu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 6);
}

[[maybe_unused]] void initStatic_035eca18() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1055824cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558248u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558244u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_035ed6fc() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558258u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558254u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558250u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_035eef8c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558284u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558280u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055827cu, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_035f17f8() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558290u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055828cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558288u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_035f6e2c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105582e0u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105582dcu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105582d8u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_035f9048() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105582ecu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105582e8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105582e4u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_035fa018() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105582f8u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105582f4u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105582f0u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_03600be8() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558340u, 0x1du, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558344u, 0x1047b05cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558384u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558364u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558380u, 0x102f7bd8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558370u, 0x102f7cacu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055837cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583a4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583bcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558394u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558390u, 0x102f7c5cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558388u, 0x102f7b9cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583c0u, 0x102f7cf8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583a8u, 0x102f7bf0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055836cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583acu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583a0u, 0x102f7cc8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583b0u, 0x102f7cd8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583b4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558374u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583b8u, 0x102f7ce8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558368u, 0x102f7b8cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558378u, 0x102f7cb8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055839cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558398u, 0x102f7be4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055835cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055838cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583c4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583ccu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583c8u, 0x102f7bacu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558358u, 0x102f7bccu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583d4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583d0u, 0x102f7d08u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583dcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583d8u, 0x102f7bbcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583e4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583e0u, 0x102f7c68u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583ecu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558414u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055841cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558424u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558434u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558360u, 0x102f7c4cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558420u, 0x102f7c98u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558428u, 0x102f7c10u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558418u, 0x102f7d3cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055843cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055842cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583f8u, 0x102f7c78u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558348u, 0x1du, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055834cu, 0x10558358u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558354u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583f0u, 0x102f7d18u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055840cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558408u, 0x102f7c88u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558400u, 0x102f7d28u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583e8u, 0x102f7d18u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558410u, 0x102f7bfcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558438u, 0x102f7c24u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583fcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558430u, 0x102f7d54u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558404u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105583f4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558350u, 0x102f7c30u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 64);
}

[[maybe_unused]] void initStatic_03601ad0() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558448u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558444u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558440u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_0360bd4c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1055851cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558520u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558510u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558518u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558530u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055852cu, 0x102fa3b0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558538u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558534u, 0x102fa3c0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558540u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055853cu, 0x102fa3d0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055850cu, 0x102fa3f0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558528u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558548u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558544u, 0x102fa3e0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558514u, 0x102fa3f0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558524u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 16);
}

[[maybe_unused]] void initStatic_03621618() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558784u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558790u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105587dcu, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105587deu, 0xau, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105587e8u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105587dfu, 0x6u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587e0u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105587f4u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105587ddu, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587ecu, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105587eau, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105587f6u, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587d4u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587d8u, 0x1047b44cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558818u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105587f7u, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055880cu, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055880eu, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558810u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055880fu, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055881au, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105587ebu, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558804u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055878cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587e4u, 0x1047b474u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105587f5u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055880du, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587f0u, 0x1047b4a8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105587e9u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558788u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587f8u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558800u, 0x6u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587fcu, 0x1047b8b8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558824u, 0x6u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558826u, 0x26u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558808u, 0x1047b4dcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055881bu, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558814u, 0x1047b510u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558802u, 0x26u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558803u, 0x1eu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558801u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055883cu, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055883eu, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558830u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055881cu, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558832u, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558840u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558833u, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558844u, 0x1047b5acu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558819u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055883fu, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055883du, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558828u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558827u, 0x1eu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558825u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558834u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558848u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055884au, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558860u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558858u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558838u, 0x1047b578u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558854u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055884bu, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055884cu, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055882cu, 0x1047b544u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558820u, 0x1047b950u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558862u, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558863u, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558856u, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558857u, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558849u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558861u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055885cu, 0x1047b614u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558855u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558864u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558868u, 0x1047b648u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055886cu, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558850u, 0x1047b5e0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558831u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055886eu, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055886fu, 0x6u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558870u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558874u, 0x1047b67cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055887cu, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558884u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558886u, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055886du, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558887u, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558880u, 0x1047b6b0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558885u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558888u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558890u, 0x8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558878u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055887au, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055887bu, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558892u, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558879u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558893u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055889cu, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588a8u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588aau, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588c0u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588c2u, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588abu, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588a9u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558894u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588b4u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055888cu, 0x1047b6e4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588b6u, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10558891u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588d8u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588dau, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588c3u, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588dbu, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558898u, 0x1047b718u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588d9u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588ccu, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588ceu, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588cfu, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588cdu, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588c4u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588c1u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588c8u, 0x1047b7e8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588dcu, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588b7u, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588b5u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588b8u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588bcu, 0x1047b7b4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588a0u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588a4u, 0x1047b74cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588acu, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588b0u, 0x1047b780u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588e4u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588d0u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588d4u, 0x1047b81cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055889eu, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588e6u, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055889fu, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1055889du, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588e0u, 0x1047b850u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588f0u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588f2u, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588f3u, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588f1u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588e7u, 0x2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055879cu, 0x102fc8d8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587b0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587a8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587bcu, 0x102fc918u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x105588e5u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587c4u, 0x102fc96cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587a0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587c0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587d0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558798u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055877cu, 0x8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587b4u, 0x102fc950u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587b8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558794u, 0x102fc8b8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558780u, 0x10558794u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588e8u, 0x102fc788u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587c8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588ecu, 0x1047b884u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587a4u, 0x102fc8f8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587ccu, 0x102fc978u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105587acu, 0x102fc934u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 166);
}

[[maybe_unused]] void initStatic_036220a0() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558900u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588f8u, 0x41c80000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588fcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105588f4u, 0x41c80000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558908u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558904u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 6);
}

[[maybe_unused]] void initStatic_03625f50() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558914u, 0x102fd07cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055890cu, 0xffffffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558910u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_03631218() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105589c8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589c4u, 0x102fe630u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589d0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589ccu, 0x102fe644u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589b0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589d8u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589d4u, 0x102fe654u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589bcu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589c0u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589b8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589b4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105589acu, 0x102fe660u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047ba1cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047ba20u, 0x3fb33333u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047ba24u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047ba38u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047ba3cu, 0x3fb33333u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047ba40u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047ba54u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047ba58u, 0x3fb33333u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047ba5cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047ba70u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047ba74u, 0x4039999au, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047ba78u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047ba8cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047ba90u, 0x40733333u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047ba94u, 0x3fcccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047baa8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047baacu, 0x4039999au, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bab0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bac4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bac8u, 0x40733333u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047baccu, 0x3fcccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bae0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bae4u, 0x3fd9999au, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bae8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bafcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb00u, 0x3fd9999au, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb04u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb18u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb1cu, 0x3fe66666u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb20u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb34u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb38u, 0x3fe66666u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb3cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb50u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb54u, 0x3f0ccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb58u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb6cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb70u, 0x3f0ccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb74u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb88u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb8cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bb90u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bba4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bba8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bbacu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bbc0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bbc4u, 0x3fb9999au, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bbc8u, 0x3e19999au, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bbdcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bbe0u, 0x3f666666u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bbe4u, 0x3e4ccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bbf8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bbfcu, 0x3f666666u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc00u, 0x3e4ccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc14u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc18u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc1cu, 0x3f400000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc30u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc34u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc38u, 0x3f400000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc4cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc50u, 0x3fe8f5c3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc54u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc68u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc6cu, 0x3fe8f5c3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc70u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc84u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc88u, 0x3f8ccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bc8cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bca0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bca4u, 0x3f8ccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bca8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bcbcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bcc0u, 0x3f666666u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bcc4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bcd8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bcdcu, 0x3f666666u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bce0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bcf4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bcf8u, 0x3fb33333u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bcfcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd10u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd14u, 0x40b9999au, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd18u, 0xbdcccccdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd2cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd30u, 0x3fc00000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd34u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd48u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd4cu, 0x3fb33333u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd50u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd64u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd68u, 0x3fb33333u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1047bd6cu, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 105);
}

[[maybe_unused]] void initStatic_0363ad18() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558a10u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558a0cu, 0x102fecf0u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03695074() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558cacu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558c7cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558c80u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558c84u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558c88u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558cb0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558cb4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558cb8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558cbcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558cc0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558cc4u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558c8cu, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558c90u, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558c94u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558c98u, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558c9cu, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558ca0u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558ca4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558ca8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558cc8u, 0x3f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 20);
}

[[maybe_unused]] void initStatic_0369ed5c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558cd0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558cd4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558cd8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558cdcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558ce0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558ce4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558ce8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558cecu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558cccu, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 9);
}

[[maybe_unused]] void initStatic_0369fe64() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558cf0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558cf4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558cf8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558cfcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d00u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d04u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d08u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d0cu, 0x3f000000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 8);
}

[[maybe_unused]] void initStatic_036b7830() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558d14u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d48u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d4cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d50u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d54u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d58u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d5cu, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d60u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d28u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d44u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d40u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d34u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d3cu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d30u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d38u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d2cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558d64u, 0x1u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 17);
}

[[maybe_unused]] void initStatic_036ef518() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10558e9cu, 0x40490fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10558ea0u, 0x40c90fdbu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03701f70() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105591fcu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105591f4u, 0x40c90fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559204u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105591f0u, 0x40490fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105591f8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559200u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 6);
}

[[maybe_unused]] void initStatic_03704518() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10559208u, 0x40490fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055920cu, 0x40c90fdbu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03709560() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1055921cu, 0x40490fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559220u, 0x40c90fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559224u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_0370aaa4() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10559228u, 0x40490fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055922cu, 0x40c90fdbu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_0370bd6c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10559238u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559240u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559234u, 0x40c90fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055923cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559244u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559230u, 0x40490fdbu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 6);
}

[[maybe_unused]] void initStatic_03718dfc() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10559524u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559530u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559514u, 0x11u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559528u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055951cu, 0x6u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055952cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559518u, 0x1047c140u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559520u, 0x1047c128u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 8);
}

[[maybe_unused]] void initStatic_03776e24() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1055959cu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559598u, 0x10317744u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105595a4u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105595a0u, 0x10317750u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 4);
}

[[maybe_unused]] void initStatic_0377e61c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1055974cu, 0x6u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559750u, 0x1047c1e8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559760u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055975cu, 0x1031880cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559768u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559764u, 0x10318820u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559758u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559754u, 0x10318814u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10559770u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1055976cu, 0x10318804u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 10);
}

[[maybe_unused]] void initStatic_03795434() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1057f40cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1057f410u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1057f41cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1057f418u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1057f420u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1057f414u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 6);
}

[[maybe_unused]] void initStatic_037b9b64() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105802bcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105802c0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105802ccu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105802c8u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105802d0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105802c4u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 6);
}

[[maybe_unused]] void initStatic_037bb9d4() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105802d4u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105802d8u, 0x1047c2d4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105802e4u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105802dcu, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105802e8u, 0x1047c2e4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105802e0u, 0x1047c2f4u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 6);
}

[[maybe_unused]] void initStatic_037cd5f4() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105803a0u, 0x30c90fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058039cu, 0x33b40000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105803a8u, 0x3c8efa35u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105803acu, 0x4b360b61u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105803b0u, 0x3bb60b61u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105803b4u, 0x4e22f983u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105803bcu, 0x3ea2f983u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105803b8u, 0x42652ee0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580398u, 0xc0490fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580394u, 0x40490fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580390u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105803a4u, 0x30000000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 12);
}

[[maybe_unused]] void initStatic_037d9770() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105804fcu, 0x1cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580500u, 0x1031dbf4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580504u, 0x1cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580508u, 0x1031dc10u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058050cu, 0x6u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580510u, 0x1031dba4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580514u, 0x6u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580518u, 0x1031dbacu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058051cu, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580520u, 0x1047c360u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 10);
}

[[maybe_unused]] void initStatic_03823984() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10580848u, 0x3u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058084cu, 0x4u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_038347d0() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105808e4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808f0u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808f4u, 0xeu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808f8u, 0xfu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808fcu, 0x1au, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580924u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580900u, 0x1bu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580904u, 0x12u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580908u, 0x13u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808ecu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580928u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058092cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580930u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808e8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058090cu, 0x12u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580914u, 0xcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580918u, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058091cu, 0xcu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580920u, 0xdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808d4u, 0x1cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580910u, 0x13u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808dcu, 0x1eu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808ccu, 0x10u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808d8u, 0x1du, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808e0u, 0x1fu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105808d0u, 0x11u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 26);
}

[[maybe_unused]] void initStatic_03838348() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10580934u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580944u, 0x10580954u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058093cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580938u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580950u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580a54u, 0x10580a64u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058094cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580a60u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580a5cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580948u, 0x40u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580940u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580a58u, 0x40u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 12);
}

[[maybe_unused]] void initStatic_0383e600() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10580c7cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580c78u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580c74u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_0384a458() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10580cbcu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580ca8u, 0xffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580cacu, 0xffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580cb0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580ca0u, 0x1000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580ca4u, 0x1000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580cc0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580cb8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580cc4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580cc8u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580cccu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580cd0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580cd4u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580cd8u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580cb4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580cdcu, 0x1u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 16);
}

[[maybe_unused]] void initStatic_03865b8c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10580df4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580e00u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580df8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580decu, 0x103287d8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580df0u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580dfcu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 6);
}

[[maybe_unused]] void initStatic_03866070() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10580e04u, 0x3f814afdu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580e08u, 0x42c80000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03870be8() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10580e80u, 0x1032a8d4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580e84u, 0x1047c7e8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10580e88u, 0x7u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10580e94u, 0x7u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10580e8au, 0x17u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10580e96u, 0x17u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580e8cu, 0x1032a8d4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10580e97u, 0x9u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10580e95u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10580e8bu, 0x9u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x10580e89u, 0x4u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10580e90u, 0x1047c844u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 12);
}

[[maybe_unused]] void initStatic_038944b8() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1058d0fcu, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d0f8u, 0x1032e0d0u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03898a5c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x1058d114u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d115u, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_0389fef0() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1058d120u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d128u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d11cu, 0x40c90fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d124u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d12cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d118u, 0x40490fdbu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 6);
}

[[maybe_unused]] void initStatic_038a0480() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1058d130u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d134u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d140u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d13cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d144u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d138u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 6);
}

[[maybe_unused]] void initStatic_038afd54() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1058d3a0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3b8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3a4u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3bcu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3c0u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3c4u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d39cu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3c8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3ccu, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3d0u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3d4u, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3d8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3dcu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3e0u, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3e4u, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3e8u, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3ecu, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3f0u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3f4u, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3f8u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3fcu, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d400u, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d404u, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d408u, 0x3f000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d40cu, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d410u, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d414u, 0xbf000000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3acu, 0x3fc00000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3b0u, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3b4u, 0x3fc00000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d3a8u, 0x8004efu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 31);
}

[[maybe_unused]] void initStatic_038c5c20() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1058d420u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d424u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d428u, 0x10332300u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_038cc238() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1058d448u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d444u, 0x10332650u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d450u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d44cu, 0x1033264cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d458u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d454u, 0x1033264cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d460u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d45cu, 0x1033264cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d468u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d464u, 0x1033264cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d470u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d46cu, 0x1033264cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d478u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d474u, 0x1033264cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d480u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d47cu, 0x1033264cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Call1, 0x0420ce6cu, 0x1047cb38u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d440u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1058d43cu, 0x1033264cu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 19);
}

[[maybe_unused]] void initStatic_038ce6cc() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x1058d484u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d485u, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_038ce918() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x1058d486u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d487u, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_038cfb88() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x1058d488u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d489u, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_038d0cdc() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x1058d48au, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d48bu, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_038d2d64() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x1058d4a2u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d4a3u, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_038dbfa0() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write8, 0x1058d4a4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write8, 0x1058d4a5u, 0xfeu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_038eb4a4() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10594a70u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594a6cu, 0x10334e84u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594a80u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594a84u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594a8cu, 0x44660000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594a78u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594a90u, 0x42a00000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594a88u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594a74u, 0x10334e7cu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594a7cu, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 10);
}

[[maybe_unused]] void initStatic_038ef458() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10594ab8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594abcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ac0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ac4u, 0xffffffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ac8u, 0xffffffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594accu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ad0u, 0xffffffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ad4u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ad8u, 0xffffffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594adcu, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ae0u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ae4u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594ae8u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594aecu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594af0u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594af4u, 0xffffffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594af8u, 0x1u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594afcu, 0xffffffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10594b00u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 19);
}

[[maybe_unused]] void initStatic_0390624c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10595248u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595244u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595240u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_03908ef4() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1059524cu, 0x40490fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595250u, 0x40c90fdbu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_0391b138() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105952b8u, 0x40490fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105952bcu, 0x40c90fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105952c0u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_03926510() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10595354u, 0x40490fdbu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595358u, 0x40c90fdbu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_0392d32c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10595360u, 0x10263910u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1059535cu, 0x1033add8u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595364u, 0x6bu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595368u, 0x1047d090u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 4);
}

[[maybe_unused]] void initStatic_03932fac() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1059536cu, 0x9u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595370u, 0x1047d7bcu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03939a84() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10595378u, 0x4032b8c2u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105953a0u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105953acu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595388u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595374u, 0x3c0efa35u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595390u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105953b4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105953a8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595384u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595394u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105953b8u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105953a4u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595380u, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105953bcu, 0x0u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1059539cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1059538cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105953b0u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105953c0u, 0xbf800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1059537cu, 0x3f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595398u, 0x0u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 20);
}

[[maybe_unused]] void initStatic_0394f4e4() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105956b8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105956bcu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_039503dc() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105956c0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105956c4u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_039508a4() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105956c8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105956ccu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03950bf0() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105956d0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105956d4u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03950f5c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105956d8u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105956dcu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03951490() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105956e0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105956e4u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_039519dc() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105956f0u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105956ecu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105956e8u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_03951f50() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105956f4u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105956f8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03953a24() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10595714u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595710u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1059570cu, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_039542d4() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10595718u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1059571cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03954738() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10595728u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595724u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595720u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_03954a94() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10595734u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595730u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1059572cu, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_03954d74() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10595740u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1059573cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595738u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_0395759c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10595744u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595748u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03958924() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1059574cu, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595750u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_039596c0() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x1059575cu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595758u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595754u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_03959d68() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10595768u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595764u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595760u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_0395a3f4() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10595774u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x10595770u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1059576cu, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_0395a95c() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10595778u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1059577cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_0395cf40() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x10595798u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x1059579cu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_0395dc88() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105957a0u, 0x7f800000u, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105957a4u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 2);
}

[[maybe_unused]] void initStatic_03960f50() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105957c0u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105957bcu, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105957b8u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_03961428() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105957ccu, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105957c8u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105957c4u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

[[maybe_unused]] void initStatic_03961a24() {
    static constexpr StaticInitOp kOps[] = {
        {StaticOpKind::Write32, 0x105957d8u, 0x8004efu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105957d4u, 0x7f7fffffu, 0u, 0u, 0u, 0u},
        {StaticOpKind::Write32, 0x105957d0u, 0x7f800000u, 0u, 0u, 0u, 0u},
    };
    runStaticInit(kOps, 3);
}

} // namespace

BOTW_EXPORT(0x03180410, &initStatic_03180410);
BOTW_EXPORT(0x03180da4, &initStatic_03180da4);
BOTW_EXPORT(0x03183f38, &initStatic_03183f38);
BOTW_EXPORT(0x03185624, &initStatic_03185624);
BOTW_EXPORT(0x031859ac, &initStatic_031859ac);
BOTW_EXPORT(0x031888e8, &initStatic_031888e8);
BOTW_EXPORT(0x031898f4, &initStatic_031898f4);
BOTW_EXPORT(0x0318f754, &initStatic_0318f754);
BOTW_EXPORT(0x031a835c, &initStatic_031a835c);
BOTW_EXPORT(0x0342554c, &initStatic_0342554c);
BOTW_EXPORT(0x0344226c, &initStatic_0344226c);
BOTW_EXPORT(0x03446f64, &initStatic_03446f64);
BOTW_EXPORT(0x03466054, &initStatic_03466054);
BOTW_EXPORT(0x03471320, &initStatic_03471320);
BOTW_EXPORT(0x034726e4, &initStatic_034726e4);
BOTW_EXPORT(0x03472a80, &initStatic_03472a80);
BOTW_EXPORT(0x034730ac, &initStatic_034730ac);
BOTW_EXPORT(0x03473c50, &initStatic_03473c50);
BOTW_EXPORT(0x03475eac, &initStatic_03475eac);
BOTW_EXPORT(0x0347604c, &initStatic_0347604c);
BOTW_EXPORT(0x0347a698, &initStatic_0347a698);
BOTW_EXPORT(0x0347ff64, &initStatic_0347ff64);
BOTW_EXPORT(0x03484354, &initStatic_03484354);
BOTW_EXPORT(0x0348500c, &initStatic_0348500c);
BOTW_EXPORT(0x034c4eb0, &initStatic_034c4eb0);
BOTW_EXPORT(0x034ce330, &initStatic_034ce330);
BOTW_EXPORT(0x03551df4, &initStatic_03551df4);
BOTW_EXPORT(0x03552318, &initStatic_03552318);
BOTW_EXPORT(0x03554748, &initStatic_03554748);
BOTW_EXPORT(0x03557540, &initStatic_03557540);
BOTW_EXPORT(0x035599cc, &initStatic_035599cc);
BOTW_EXPORT(0x03572ecc, &initStatic_03572ecc);
BOTW_EXPORT(0x03589f78, &initStatic_03589f78);
BOTW_EXPORT(0x035ad6f4, &initStatic_035ad6f4);
BOTW_EXPORT(0x035bf384, &initStatic_035bf384);
BOTW_EXPORT(0x035c72f4, &initStatic_035c72f4);
BOTW_EXPORT(0x035cedb0, &initStatic_035cedb0);
BOTW_EXPORT(0x035d21e8, &initStatic_035d21e8);
BOTW_EXPORT(0x035dc07c, &initStatic_035dc07c);
BOTW_EXPORT(0x035e00a8, &initStatic_035e00a8);
BOTW_EXPORT(0x035eca18, &initStatic_035eca18);
BOTW_EXPORT(0x035ed6fc, &initStatic_035ed6fc);
BOTW_EXPORT(0x035eef8c, &initStatic_035eef8c);
BOTW_EXPORT(0x035f17f8, &initStatic_035f17f8);
BOTW_EXPORT(0x035f6e2c, &initStatic_035f6e2c);
BOTW_EXPORT(0x035f9048, &initStatic_035f9048);
BOTW_EXPORT(0x035fa018, &initStatic_035fa018);
BOTW_EXPORT(0x03600be8, &initStatic_03600be8);
BOTW_EXPORT(0x03601ad0, &initStatic_03601ad0);
BOTW_EXPORT(0x0360bd4c, &initStatic_0360bd4c);
BOTW_EXPORT(0x03621618, &initStatic_03621618);
BOTW_EXPORT(0x036220a0, &initStatic_036220a0);
BOTW_EXPORT(0x03625f50, &initStatic_03625f50);
BOTW_EXPORT(0x03631218, &initStatic_03631218);
BOTW_EXPORT(0x0363ad18, &initStatic_0363ad18);
BOTW_EXPORT(0x03695074, &initStatic_03695074);
BOTW_EXPORT(0x0369ed5c, &initStatic_0369ed5c);
BOTW_EXPORT(0x0369fe64, &initStatic_0369fe64);
BOTW_EXPORT(0x036b7830, &initStatic_036b7830);
BOTW_EXPORT(0x036ef518, &initStatic_036ef518);
BOTW_EXPORT(0x03701f70, &initStatic_03701f70);
BOTW_EXPORT(0x03704518, &initStatic_03704518);
BOTW_EXPORT(0x03709560, &initStatic_03709560);
BOTW_EXPORT(0x0370aaa4, &initStatic_0370aaa4);
BOTW_EXPORT(0x0370bd6c, &initStatic_0370bd6c);
BOTW_EXPORT(0x03718dfc, &initStatic_03718dfc);
BOTW_EXPORT(0x03776e24, &initStatic_03776e24);
BOTW_EXPORT(0x0377e61c, &initStatic_0377e61c);
BOTW_EXPORT(0x03795434, &initStatic_03795434);
BOTW_EXPORT(0x037b9b64, &initStatic_037b9b64);
BOTW_EXPORT(0x037bb9d4, &initStatic_037bb9d4);
BOTW_EXPORT(0x037cd5f4, &initStatic_037cd5f4);
BOTW_EXPORT(0x037d9770, &initStatic_037d9770);
BOTW_EXPORT(0x03823984, &initStatic_03823984);
BOTW_EXPORT(0x038347d0, &initStatic_038347d0);
BOTW_EXPORT(0x03838348, &initStatic_03838348);
BOTW_EXPORT(0x0383e600, &initStatic_0383e600);
BOTW_EXPORT(0x0384a458, &initStatic_0384a458);
BOTW_EXPORT(0x03865b8c, &initStatic_03865b8c);
BOTW_EXPORT(0x03866070, &initStatic_03866070);
BOTW_EXPORT(0x03870be8, &initStatic_03870be8);
BOTW_EXPORT(0x038944b8, &initStatic_038944b8);
BOTW_EXPORT(0x03898a5c, &initStatic_03898a5c);
BOTW_EXPORT(0x0389fef0, &initStatic_0389fef0);
BOTW_EXPORT(0x038a0480, &initStatic_038a0480);
BOTW_EXPORT(0x038afd54, &initStatic_038afd54);
BOTW_EXPORT(0x038c5c20, &initStatic_038c5c20);
BOTW_EXPORT(0x038cc238, &initStatic_038cc238);
BOTW_EXPORT(0x038ce6cc, &initStatic_038ce6cc);
BOTW_EXPORT(0x038ce918, &initStatic_038ce918);
BOTW_EXPORT(0x038cfb88, &initStatic_038cfb88);
BOTW_EXPORT(0x038d0cdc, &initStatic_038d0cdc);
BOTW_EXPORT(0x038d2d64, &initStatic_038d2d64);
BOTW_EXPORT(0x038dbfa0, &initStatic_038dbfa0);
BOTW_EXPORT(0x038eb4a4, &initStatic_038eb4a4);
BOTW_EXPORT(0x038ef458, &initStatic_038ef458);
BOTW_EXPORT(0x0390624c, &initStatic_0390624c);
BOTW_EXPORT(0x03908ef4, &initStatic_03908ef4);
BOTW_EXPORT(0x0391b138, &initStatic_0391b138);
BOTW_EXPORT(0x03926510, &initStatic_03926510);
BOTW_EXPORT(0x0392d32c, &initStatic_0392d32c);
BOTW_EXPORT(0x03932fac, &initStatic_03932fac);
BOTW_EXPORT(0x03939a84, &initStatic_03939a84);
BOTW_EXPORT(0x0394f4e4, &initStatic_0394f4e4);
BOTW_EXPORT(0x039503dc, &initStatic_039503dc);
BOTW_EXPORT(0x039508a4, &initStatic_039508a4);
BOTW_EXPORT(0x03950bf0, &initStatic_03950bf0);
BOTW_EXPORT(0x03950f5c, &initStatic_03950f5c);
BOTW_EXPORT(0x03951490, &initStatic_03951490);
BOTW_EXPORT(0x039519dc, &initStatic_039519dc);
BOTW_EXPORT(0x03951f50, &initStatic_03951f50);
BOTW_EXPORT(0x03953a24, &initStatic_03953a24);
BOTW_EXPORT(0x039542d4, &initStatic_039542d4);
BOTW_EXPORT(0x03954738, &initStatic_03954738);
BOTW_EXPORT(0x03954a94, &initStatic_03954a94);
BOTW_EXPORT(0x03954d74, &initStatic_03954d74);
BOTW_EXPORT(0x0395759c, &initStatic_0395759c);
BOTW_EXPORT(0x03958924, &initStatic_03958924);
BOTW_EXPORT(0x039596c0, &initStatic_039596c0);
BOTW_EXPORT(0x03959d68, &initStatic_03959d68);
BOTW_EXPORT(0x0395a3f4, &initStatic_0395a3f4);
BOTW_EXPORT(0x0395a95c, &initStatic_0395a95c);
BOTW_EXPORT(0x0395cf40, &initStatic_0395cf40);
BOTW_EXPORT(0x0395dc88, &initStatic_0395dc88);
BOTW_EXPORT(0x03960f50, &initStatic_03960f50);
BOTW_EXPORT(0x03961428, &initStatic_03961428);
BOTW_EXPORT(0x03961a24, &initStatic_03961a24);

} // namespace ksys

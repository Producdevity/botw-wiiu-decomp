// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace ksys {

namespace {

constexpr u32 kOperatorNewAddr = 0x0308e578u;
constexpr u32 kOperatorNewHeapAddr = 0x0308e5a0u;
constexpr u32 kVecNewAddr = 0x0420cd64u;

enum class CtorOp : u8 {
    StoreU32,
    StoreU64,
    StoreU16,
    StoreU8,
    StoreArgU32,
    StoreArgU16,
    StoreArgU8,
    StoreSelfPtr,
    Call0,
    CallArg,
    Call1Const,
    Call2Const,
    Call3Const,
    CallSelfOff,
    VecNew,
};

struct CtorStep {
    CtorOp op;
    s32 offset;
    u32 param_a = 0;
    u32 param_b = 0;
    u32 param_c = 0;
    u64 param_64 = 0;
};

template <CtorStep Step> inline void runCtorStep(u8* self, u32 a0, u32 a1, u32 a2, u32 a3) {
    auto pickArg = [&](u32 idx) -> u32 {
        return idx == 0u ? a0 : (idx == 1u ? a1 : (idx == 2u ? a2 : a3));
    };
    if constexpr (Step.op == CtorOp::StoreU32) {
#if BOTW_GUEST_LAYOUT
        *reinterpret_cast<be<u32>*>(self + Step.offset) = Step.param_a;
#else
        (void)self;
#endif
    } else if constexpr (Step.op == CtorOp::StoreU64) {
#if BOTW_GUEST_LAYOUT
        *reinterpret_cast<be<u64>*>(self + Step.offset) = Step.param_64;
#else
        (void)self;
#endif
    } else if constexpr (Step.op == CtorOp::StoreU16) {
        *reinterpret_cast<be<u16>*>(self + Step.offset) = static_cast<u16>(Step.param_a);
    } else if constexpr (Step.op == CtorOp::StoreU8) {
        *(self + Step.offset) = static_cast<u8>(Step.param_a);
    } else if constexpr (Step.op == CtorOp::StoreArgU32) {
        *reinterpret_cast<be<u32>*>(self + Step.offset) = pickArg(Step.param_a);
    } else if constexpr (Step.op == CtorOp::StoreArgU16) {
        *reinterpret_cast<be<u16>*>(self + Step.offset) = static_cast<u16>(pickArg(Step.param_a));
    } else if constexpr (Step.op == CtorOp::StoreArgU8) {
        *(self + Step.offset) = static_cast<u8>(pickArg(Step.param_a));
    } else if constexpr (Step.op == CtorOp::StoreSelfPtr) {
#if BOTW_GUEST_LAYOUT
        *reinterpret_cast<be<u32>*>(self + Step.offset) = botw::host_to_guest(self) + Step.param_a;
#else
        (void)self;
#endif
    } else if constexpr (Step.op == CtorOp::Call0) {
        botw::abi::call<void>(Step.param_a, self + Step.offset);
    } else if constexpr (Step.op == CtorOp::CallArg) {
        botw::abi::call<void>(Step.param_a, self + Step.offset, pickArg(Step.param_b));
    } else if constexpr (Step.op == CtorOp::Call1Const) {
        botw::abi::call<void>(Step.param_a, self + Step.offset, Step.param_b);
    } else if constexpr (Step.op == CtorOp::Call2Const) {
        botw::abi::call<void>(Step.param_a, self + Step.offset, Step.param_b, Step.param_c);
    } else if constexpr (Step.op == CtorOp::Call3Const) {
        botw::abi::call<void>(Step.param_a, self + Step.offset, Step.param_b, Step.param_c,
                              static_cast<u32>(Step.param_64));
    } else if constexpr (Step.op == CtorOp::CallSelfOff) {
        botw::abi::call<void>(Step.param_a, self + Step.offset,
                              self + static_cast<s32>(Step.param_b));
    } else if constexpr (Step.op == CtorOp::VecNew) {
        botw::abi::call<void>(kVecNewAddr, self + Step.offset, Step.param_a, Step.param_b,
                              Step.param_c);
    }
    (void)pickArg;
}

template <u32 Size, CtorStep... Steps> [[maybe_unused]] void* construct0(void* self) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, Size);
        if (self == nullptr)
            return nullptr;
    }
    auto* base = static_cast<u8*>(self);
    (runCtorStep<Steps>(base, 0u, 0u, 0u, 0u), ...);
    return self;
}

template <u32 Size, CtorStep... Steps> [[maybe_unused]] void* construct1(void* self, u32 a1) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, Size);
        if (self == nullptr)
            return nullptr;
    }
    auto* base = static_cast<u8*>(self);
    (runCtorStep<Steps>(base, 0u, a1, 0u, 0u), ...);
    return self;
}

template <u32 Size, CtorStep... Steps>
[[maybe_unused]] void* construct2(void* self, u32 a1, u32 a2) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, Size);
        if (self == nullptr)
            return nullptr;
    }
    auto* base = static_cast<u8*>(self);
    (runCtorStep<Steps>(base, 0u, a1, a2, 0u), ...);
    return self;
}

template <u32 Size, u32 Align, CtorStep... Steps>
[[maybe_unused]] void* makeHeap2(u32 a0, void* heap) {
    void* self = botw::abi::call<void*>(kOperatorNewHeapAddr, Size, heap, Align);
    if (self == nullptr)
        return nullptr;
    auto* base = static_cast<u8*>(self);
    (runCtorStep<Steps>(base, a0, 0u, 0u, 0u), ...);
    return self;
}

} // namespace

BOTW_EXPORT(0x031889ac, (&construct1<236u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x3f800000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x3f800000u},
                                     CtorStep{CtorOp::CallArg, 12, 0x031899bcu, 1u},
                                     CtorStep{CtorOp::CallArg, 184, 0x03185a38u, 1u}>));
BOTW_EXPORT(
    0x03192504,
    (&construct0<
        36u, CtorStep{CtorOp::StoreU32, 32, 0x1028c0f0u},
        CtorStep{CtorOp::StoreU32, 4, 0x10263910u}, CtorStep{CtorOp::StoreU32, 0, 0x1028c16cu},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u}>));
BOTW_EXPORT(0x031a0838, (&construct0<40u, CtorStep{CtorOp::Call0, 0, 0x03ad417cu},
                                     CtorStep{CtorOp::StoreU32, 32, 0x1028c840u},
                                     CtorStep{CtorOp::StoreU32, 36, 0x1028c790u}>));
BOTW_EXPORT(
    0x031bba2c,
    (&construct0<
        32u, CtorStep{CtorOp::StoreSelfPtr, 4, 0u}, CtorStep{CtorOp::StoreSelfPtr, 0, 0u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreU8, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0xffffffffu}, CtorStep{CtorOp::StoreU8, 25, 0x00000001u}>));
BOTW_EXPORT(0x031f6898, (&construct0<24u, CtorStep{CtorOp::Call0, 0, 0x0378dca0u},
                                     CtorStep{CtorOp::Call0, 12, 0x0378c550u},
                                     CtorStep{CtorOp::StoreU8, 21, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 20, 0x00000000u}>));
BOTW_EXPORT(0x031f9818, (&construct0<196u, CtorStep{CtorOp::StoreU16, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU16, 2, 0x00000000u},
                                     CtorStep{CtorOp::Call1Const, 4, 0x04211384u, 0x000000c0u}>));
BOTW_EXPORT(0x031fe718, (&construct0<16u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x1029605du},
                                     CtorStep{CtorOp::StoreU32, 8, 0x102961fcu}>));
BOTW_EXPORT(0x031fe8cc, (&construct0<32u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10296061u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x102965f0u}>));
BOTW_EXPORT(0x032f186c, (&construct0<16u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(
    0x033796d4,
    (&construct0<
        24u, CtorStep{CtorOp::StoreSelfPtr, 4, 0u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreSelfPtr, 0, 0u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(0x0340ecd4, (&construct0<28u, CtorStep{CtorOp::Call0, 0, 0x03a4d9f4u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x102c0d90u}>));
BOTW_EXPORT(0x0340ed28, (&construct0<28u, CtorStep{CtorOp::Call0, 0, 0x03a4d9f4u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x102c0da0u}>));
BOTW_EXPORT(0x0341acc4, (&construct0<20u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x102c0e67u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x102c1454u}>));
BOTW_EXPORT(0x0341d860, (&construct0<20u, CtorStep{CtorOp::StoreU32, 0, 0x461c4000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x42c80000u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0xc16b3334u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(
    0x03421870,
    (&construct0<
        112u, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x102c31dcu}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::Call1Const, 40, 0x04211384u, 0x00000020u},
        CtorStep{CtorOp::StoreU32, 76, 0x00000000u}, CtorStep{CtorOp::StoreU32, 72, 0x102c31ecu},
        CtorStep{CtorOp::StoreU8, 108, 0x00000000u}, CtorStep{CtorOp::StoreU32, 84, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 92, 0x00000000u}, CtorStep{CtorOp::StoreU32, 100, 0x3f800000u},
        CtorStep{CtorOp::StoreU32, 104, 0x3f800000u}, CtorStep{CtorOp::StoreU32, 96, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 109, 0x00000000u}, CtorStep{CtorOp::StoreU8, 110, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 80, 0x00000000u}, CtorStep{CtorOp::StoreU32, 88, 0x00000000u}>));
BOTW_EXPORT(0x03443784, (&construct0<16u, CtorStep{CtorOp::Call0, 0, 0x03acfe58u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x102c6c2cu}>));
BOTW_EXPORT(0x03443a30, (&construct0<24u, CtorStep{CtorOp::Call0, 0, 0x03acfe58u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x102c6cbcu}>));
BOTW_EXPORT(
    0x03461780,
    (&construct0<
        24u, CtorStep{CtorOp::StoreU32, 12, 0x102c8a0cu},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x102c8a2cu}>));
BOTW_EXPORT(
    0x03462b48,
    (&construct0<
        60u, CtorStep{CtorOp::StoreU32, 8, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 0, 0x102c8b5cu},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::Call0, 12, 0x039886b4u},
        CtorStep{CtorOp::StoreU32, 56, 0x00000000u}, CtorStep{CtorOp::StoreU32, 48, 0x3f800000u},
        CtorStep{CtorOp::StoreU32, 44, 0x00000000u}, CtorStep{CtorOp::StoreU32, 52, 0x00000000u}>));
BOTW_EXPORT(0x034eafe0, (&construct0<36u, CtorStep{CtorOp::Call0, 0, 0x037e591cu},
                                     CtorStep{CtorOp::StoreU32, 0, 0x102cf698u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x102cf708u},
                                     CtorStep{CtorOp::StoreU32, 32, 0x00000000u}>));
BOTW_EXPORT(
    0x034ec848,
    (&construct0<
        344u, CtorStep{CtorOp::StoreU32, 340, 0x102cf9dcu},
        CtorStep{CtorOp::StoreU8, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 52, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 56, 0x00000000u}, CtorStep{CtorOp::StoreU32, 80, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 48, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 60, 0x00000000u}, CtorStep{CtorOp::StoreU32, 76, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 44, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 64, 0x00000000u}, CtorStep{CtorOp::StoreU32, 72, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x00000000u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 84, 0x00000000u}, CtorStep{CtorOp::StoreU32, 68, 0x00000000u},
        CtorStep{CtorOp::Call0, 88, 0x038e8920u}, CtorStep{CtorOp::StoreU32, 100, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 96, 0x00000000u}, CtorStep{CtorOp::StoreU32, 92, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 116, 0x00000000u}, CtorStep{CtorOp::StoreU16, 112, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 104, 0x102cf878u}, CtorStep{CtorOp::StoreU16, 114, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 108, 0x00000000u}, CtorStep{CtorOp::StoreU32, 104, 0x102cf890u},
        CtorStep{CtorOp::Call0, 120, 0x038e8630u}, CtorStep{CtorOp::StoreU32, 152, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 156, 0x00000000u}, CtorStep{CtorOp::Call0, 160, 0x037e5ec0u},
        CtorStep{CtorOp::Call3Const, 208, 0x03626e60u, 0x00000000u, 0x00000002u, 0x00000001ull},
        CtorStep{CtorOp::StoreU32, 272, 0x00000000u}, CtorStep{CtorOp::StoreU32, 276, 0x00000001u},
        CtorStep{CtorOp::Call0, 280, 0x030bb49cu}, CtorStep{CtorOp::Call0, 208, 0x03627028u}>));
BOTW_EXPORT(0x034fac10, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x102d0984u},
                                     CtorStep{CtorOp::StoreU8, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(
    0x03559f60,
    (&construct0<
        652u, CtorStep{CtorOp::StoreU32, 0, 0x102e239cu},
        CtorStep{CtorOp::Call3Const, 4, 0x0420cbd8u, 0x00000004u, 0x0000008cu, 0x03559ed4ull},
        CtorStep{CtorOp::StoreU8, 564, 0x00000000u}, CtorStep{CtorOp::StoreU32, 568, 0x00000000u},
        CtorStep{CtorOp::Call0, 572, 0x030bb49cu}, CtorStep{CtorOp::StoreU8, 640, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 632, 0x00000000u}, CtorStep{CtorOp::StoreU32, 636, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 644, 0x41a00000u},
        CtorStep{CtorOp::StoreU32, 648, 0x42f00000u}>));
BOTW_EXPORT(
    0x0355b1a8,
    (&construct1<
        1368u, CtorStep{CtorOp::CallArg, 0, 0x03795650u, 1u},
        CtorStep{CtorOp::StoreU32, 1340, 0xffffffffu}, CtorStep{CtorOp::StoreU8, 1349, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 1356, 0x00000000u}, CtorStep{CtorOp::StoreU32, 1344, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 240, 0x102e28b8u}, CtorStep{CtorOp::StoreU8, 1348, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 128, 0x00000000u}, CtorStep{CtorOp::StoreU32, 364, 0x037a7cb8u},
        CtorStep{CtorOp::StoreSelfPtr, 356, 0u}, CtorStep{CtorOp::StoreU32, 232, 0x102e2408u},
        CtorStep{CtorOp::StoreU8, 1357, 0x00000000u}, CtorStep{CtorOp::StoreU32, 268, 0x0000000fu},
        CtorStep{CtorOp::StoreU16, 362, 0xffffffffu}, CtorStep{CtorOp::StoreU16, 360, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 1360, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 1352, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 1364, 0x00000000u}, CtorStep{CtorOp::StoreU32, 236, 0x102e28d0u},
        CtorStep{CtorOp::StoreU32, 0, 0x102e28a8u}>));
BOTW_EXPORT(
    0x0355c5bc,
    (&construct0<16u, CtorStep{CtorOp::StoreSelfPtr, 0, 0u}, CtorStep{CtorOp::StoreSelfPtr, 4, 0u},
                 CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 12, 0xffffffffu}>));
BOTW_EXPORT(
    0x0355f05c,
    (&construct0<
        120u, CtorStep{CtorOp::StoreU32, 0, 0x102e2c1cu}, CtorStep{CtorOp::Call0, 4, 0x0378c550u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreSelfPtr, 20, 16u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreSelfPtr, 16, 16u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 48, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 44, 0x00000000u}, CtorStep{CtorOp::StoreU8, 52, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x00000000u}, CtorStep{CtorOp::Call0, 56, 0x030bb49cu},
        CtorStep{CtorOp::StoreU8, 116, 0x00000000u}>));
BOTW_EXPORT(
    0x0355fd7c,
    (&construct0<
        168u, CtorStep{CtorOp::StoreU32, 0, 0x102e2f08u},
        CtorStep{CtorOp::Call1Const, 8, 0x04211384u, 0x00000060u},
        CtorStep{CtorOp::Call3Const, 8, 0x0420cbd8u, 0x00000002u, 0x00000030u, 0x03565368ull},
        CtorStep{CtorOp::Call1Const, 104, 0x04211384u, 0x00000030u},
        CtorStep{CtorOp::Call3Const, 104, 0x0420cbd8u, 0x00000002u, 0x00000018u, 0x03565270ull},
        CtorStep{CtorOp::StoreU32, 156, 0x00000000u}, CtorStep{CtorOp::StoreU32, 160, 0x3f800000u},
        CtorStep{CtorOp::StoreU32, 164, 0x00000000u}, CtorStep{CtorOp::StoreU32, 152, 0x00000000u},
        CtorStep{CtorOp::Call0, 0, 0x0355fc5cu}>));
BOTW_EXPORT(
    0x0355fedc,
    (&construct0<
        120u, CtorStep{CtorOp::StoreU32, 0, 0x102e2f60u},
        CtorStep{CtorOp::Call1Const, 8, 0x04211384u, 0x00000060u},
        CtorStep{CtorOp::Call3Const, 8, 0x0420cbd8u, 0x00000002u, 0x00000030u, 0x03565368ull},
        CtorStep{CtorOp::StoreU32, 108, 0x00000000u}, CtorStep{CtorOp::StoreU32, 112, 0x3f800000u},
        CtorStep{CtorOp::StoreU32, 116, 0x00000000u}, CtorStep{CtorOp::StoreU32, 104, 0x00000000u},
        CtorStep{CtorOp::Call0, 0, 0x0355fe38u}>));
BOTW_EXPORT(0x035652c0, (&construct0<2616u,
                                     CtorStep{CtorOp::Call3Const, 0, 0x0420cbd8u, 0x00000040u,
                                              0x00000028u, 0x0355fba0ull},
                                     CtorStep{CtorOp::StoreU32, 2592, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 2584, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 2564, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 2596, 0x42a00000u},
                                     CtorStep{CtorOp::StoreU32, 2568, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 2588, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 2608, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 2612, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 2576, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 2560, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 2572, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 2580, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 2600, 0x43c80000u}>));
BOTW_EXPORT(
    0x035659dc,
    (&construct0<
        120u, CtorStep{CtorOp::StoreU32, 0, 0x102e33c0u},
        CtorStep{CtorOp::Call1Const, 8, 0x04211384u, 0x00000060u},
        CtorStep{CtorOp::Call3Const, 8, 0x0420cbd8u, 0x00000002u, 0x00000030u, 0x0356a670ull},
        CtorStep{CtorOp::StoreU32, 108, 0x00000000u}, CtorStep{CtorOp::StoreU32, 112, 0x3f800000u},
        CtorStep{CtorOp::StoreU32, 116, 0x00000000u}, CtorStep{CtorOp::StoreU32, 104, 0x00000000u},
        CtorStep{CtorOp::Call0, 0, 0x03565938u}>));
BOTW_EXPORT(
    0x0356cbc4,
    (&construct0<16u, CtorStep{CtorOp::StoreSelfPtr, 0, 0u}, CtorStep{CtorOp::StoreSelfPtr, 4, 0u},
                 CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 12, 0xffffffffu}>));
BOTW_EXPORT(
    0x03570990,
    (&construct0<
        24u, CtorStep{CtorOp::StoreSelfPtr, 4, 0u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreSelfPtr, 0, 0u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(
    0x03570a4c,
    (&construct0<
        24u, CtorStep{CtorOp::StoreSelfPtr, 4, 0u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreSelfPtr, 0, 0u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(
    0x0357346c,
    (&construct1<
        1320u, CtorStep{CtorOp::StoreU32, 0, 0x102e4130u},
        CtorStep{CtorOp::Call3Const, 4, 0x0420cbd8u, 0x00000008u, 0x0000009cu, 0x0357625cull},
        CtorStep{CtorOp::StoreU32, 1252, 0xffffffffu}, CtorStep{CtorOp::StoreU8, 1256, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 1268, 0x00000000u}, CtorStep{CtorOp::StoreU8, 1269, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 1264, 0x00000003u},
        CtorStep{CtorOp::StoreU32, 1260, 0x00000006u},
        CtorStep{CtorOp::CallArg, 1272, 0x03596fdcu, 1u},
        CtorStep{CtorOp::StoreU32, 1316, 0x00000000u}>));
BOTW_EXPORT(0x0357fa0c, (&construct0<12u, CtorStep{CtorOp::StoreU32, 8, 0x102e5364u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x0358f854, (&construct0<28u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x102e66d8u},
                                     CtorStep{CtorOp::Call0, 12, 0x03ba9bc4u},
                                     CtorStep{CtorOp::Call0, 20, 0x03ba9bc4u}>));
BOTW_EXPORT(
    0x03590398,
    (&construct0<
        104u, CtorStep{CtorOp::StoreU32, 16, 0x3f19999au},
        CtorStep{CtorOp::StoreU32, 24, 0x3dcccccdu}, CtorStep{CtorOp::StoreU8, 6, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x3ecccccdu}, CtorStep{CtorOp::StoreU32, 44, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 56, 0x00000000u}, CtorStep{CtorOp::StoreU32, 64, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 76, 0x00000000u}, CtorStep{CtorOp::StoreU32, 84, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 88, 0x00000000u}, CtorStep{CtorOp::StoreU32, 0, 0x102e6a3cu},
        CtorStep{CtorOp::StoreU32, 68, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000001u},
        CtorStep{CtorOp::StoreU32, 80, 0x00000000u}, CtorStep{CtorOp::StoreU8, 93, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 4, 0x00000000u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 5, 0x00000000u}, CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 48, 0x00000000u}, CtorStep{CtorOp::StoreU32, 60, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x3f19999au}, CtorStep{CtorOp::StoreU32, 72, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 92, 0x00000000u}, CtorStep{CtorOp::StoreU32, 52, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 96, 0x42c80000u},
        CtorStep{CtorOp::StoreU32, 100, 0x43fa0000u}>));
BOTW_EXPORT(0x035925fc, (&construct0<56u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 52, 0x102e6b84u},
                                     CtorStep{CtorOp::Call0, 4, 0x037e5ec0u}>));
BOTW_EXPORT(0x035bcc98, (&construct0<24u, CtorStep{CtorOp::StoreU16, 2, 0x00000000u},
                                     CtorStep{CtorOp::StoreU16, 6, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU16, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU16, 18, 0x00000000u}>));
BOTW_EXPORT(
    0x035e0dc8,
    (&construct0<
        84u, CtorStep{CtorOp::Call0, 0, 0x03acfe58u}, CtorStep{CtorOp::StoreU32, 8, 0x102ef5b8u},
        CtorStep{CtorOp::StoreU32, 16, 0x10263910u}, CtorStep{CtorOp::StoreU32, 12, 0x10263a00u},
        CtorStep{CtorOp::Call0, 20, 0x03acfe58u}, CtorStep{CtorOp::StoreU32, 28, 0x102ef528u},
        CtorStep{CtorOp::Call0, 44, 0x03acfe58u}, CtorStep{CtorOp::StoreU32, 52, 0x102ef528u},
        CtorStep{CtorOp::Call0, 68, 0x03acfe58u}, CtorStep{CtorOp::StoreU32, 76, 0x102ef498u}>));
BOTW_EXPORT(
    0x035efdec,
    (&construct0<
        516u, CtorStep{CtorOp::Call0, 0, 0x0360589cu}, CtorStep{CtorOp::StoreU32, 12, 0x102f4c48u},
        CtorStep{CtorOp::StoreU32, 168, 0x102f5050u}, CtorStep{CtorOp::StoreU32, 16, 0x102f5040u},
        CtorStep{CtorOp::StoreU32, 164, 0x102f5068u}, CtorStep{CtorOp::StoreU32, 448, 0x00000100u},
        CtorStep{CtorOp::StoreU32, 452, 0x102f4048u}, CtorStep{CtorOp::StoreU32, 500, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 512, 0x00000000u}, CtorStep{CtorOp::StoreU32, 460, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 508, 0x00000000u}, CtorStep{CtorOp::StoreU8, 468, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 504, 0x00000000u}, CtorStep{CtorOp::StoreU32, 488, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 464, 0x00000000u}, CtorStep{CtorOp::StoreU32, 480, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 456, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 476, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 492, 0x00000000u}, CtorStep{CtorOp::StoreU32, 496, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 484, 0x00000000u}, CtorStep{CtorOp::StoreU8, 469, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 472, 0x00000000u}>));
BOTW_EXPORT(
    0x035f27d8,
    (&construct0<
        500u, CtorStep{CtorOp::Call0, 0, 0x0360589cu}, CtorStep{CtorOp::StoreU32, 12, 0x102f5228u},
        CtorStep{CtorOp::StoreU32, 168, 0x102f5630u}, CtorStep{CtorOp::StoreU32, 448, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 164, 0x102f5648u}, CtorStep{CtorOp::StoreU32, 16, 0x102f5620u},
        CtorStep{CtorOp::Call0, 452, 0x03a3c12cu}, CtorStep{CtorOp::Call0, 468, 0x03a3c12cu},
        CtorStep{CtorOp::StoreU32, 484, 0x00000000u}, CtorStep{CtorOp::StoreU8, 496, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 488, 0x00000001u},
        CtorStep{CtorOp::StoreU32, 492, 0xffffffffu}>));
BOTW_EXPORT(0x035f6cec, (&construct0<452u, CtorStep{CtorOp::Call0, 0, 0x0360589cu},
                                     CtorStep{CtorOp::StoreU32, 16, 0x102f6670u},
                                     CtorStep{CtorOp::StoreU32, 448, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x102f6698u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x102f6680u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102f6278u}>));
BOTW_EXPORT(
    0x035f99bc,
    (&construct0<
        476u, CtorStep{CtorOp::Call0, 0, 0x0360589cu}, CtorStep{CtorOp::StoreU32, 16, 0x102f7100u},
        CtorStep{CtorOp::StoreU8, 460, 0x00000000u}, CtorStep{CtorOp::StoreU8, 461, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 462, 0x00000001u}, CtorStep{CtorOp::StoreU32, 472, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 168, 0x102f7110u}, CtorStep{CtorOp::StoreU32, 448, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 468, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x102f6d08u},
        CtorStep{CtorOp::StoreU32, 456, 0x00000000u}, CtorStep{CtorOp::StoreU32, 452, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 464, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 164, 0x102f7128u}>));
BOTW_EXPORT(0x03603b10, (&construct0<164u, CtorStep{CtorOp::Call0, 0, 0x03a3e24cu},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102f8d20u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x102f8f48u},
                                     CtorStep{CtorOp::StoreU32, 160, 0x00000000u}>));
BOTW_EXPORT(0x03626c30, (&construct0<64u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x102fd2b4u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::Call0, 8, 0x030de800u}>));
BOTW_EXPORT(
    0x0362f99c,
    (&construct0<
        144u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 140, 0x102fe694u}, CtorStep{CtorOp::Call0, 4, 0x032a0e7cu},
        CtorStep{CtorOp::Call1Const, 104, 0x04211384u, 0x0000000cu},
        CtorStep{CtorOp::StoreU32, 104, 0x102fe480u}, CtorStep{CtorOp::StoreU32, 112, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 108, 0x102fe66cu}, CtorStep{CtorOp::StoreU32, 116, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 120, 0x00000000u}, CtorStep{CtorOp::StoreSelfPtr, 128, 4u},
        CtorStep{CtorOp::StoreU32, 124, 0x102fe540u}, CtorStep{CtorOp::StoreU8, 136, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 137, 0x00000000u}, CtorStep{CtorOp::StoreU32, 132, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 138, 0x00000000u}>));
BOTW_EXPORT(0x0364cfd8, (&construct0<16u, CtorStep{CtorOp::Call0, 0, 0x03acfe58u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x102ff4b4u}>));
BOTW_EXPORT(
    0x0364d04c,
    (&construct0<
        28u, CtorStep{CtorOp::Call0, 0, 0x03acfe58u}, CtorStep{CtorOp::StoreU32, 8, 0x102ff5d4u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x3f800000u}>));
BOTW_EXPORT(0x0364d30c, (&construct0<16u, CtorStep{CtorOp::Call0, 0, 0x03acfe58u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x102ff544u}>));
BOTW_EXPORT(
    0x0364d9ac,
    (&construct0<
        60u, CtorStep{CtorOp::Call0, 0, 0x03acfe58u}, CtorStep{CtorOp::StoreU32, 8, 0x102ff544u},
        CtorStep{CtorOp::Call0, 16, 0x03acfe58u}, CtorStep{CtorOp::StoreU32, 24, 0x102ff544u},
        CtorStep{CtorOp::Call0, 32, 0x03ad4ed0u}, CtorStep{CtorOp::StoreU32, 56, 0x102ff664u}>));
BOTW_EXPORT(
    0x0364e654,
    (&construct0<
        28u, CtorStep{CtorOp::Call0, 0, 0x03670ef0u}, CtorStep{CtorOp::StoreU32, 8, 0x10300928u},
        CtorStep{CtorOp::StoreU32, 12, 0x10300918u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 27, 0x00000000u}, CtorStep{CtorOp::StoreU8, 25, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 26, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 24, 0x00000000u}>));
BOTW_EXPORT(
    0x0365e9fc,
    (&construct0<
        308u, CtorStep{CtorOp::Call0, 0, 0x03670ef0u}, CtorStep{CtorOp::StoreU32, 8, 0x10301af4u},
        CtorStep{CtorOp::StoreU32, 12, 0x10301b5cu}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 124, 0x10301608u},
        CtorStep{CtorOp::StoreSelfPtr, 116, 112u}, CtorStep{CtorOp::StoreU32, 120, 0x00000000u},
        CtorStep{CtorOp::StoreSelfPtr, 112, 112u}, CtorStep{CtorOp::Call0, 128, 0x0365dfb4u},
        CtorStep{CtorOp::StoreU32, 248, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 188, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 156, 0x429d8000u}, CtorStep{CtorOp::StoreU32, 160, 0xbf800000u},
        CtorStep{CtorOp::StoreU32, 192, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 240, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 212, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 184, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 176, 0x3f800000u}, CtorStep{CtorOp::StoreU32, 220, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 244, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 168, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 232, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 208, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 216, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 180, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 152, 0x429d8000u}, CtorStep{CtorOp::StoreU32, 236, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 252, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 256, 0xffffffffu},
        CtorStep{CtorOp::StoreU8, 298, 0x00000000u}, CtorStep{CtorOp::StoreU8, 16, 0x00000001u},
        CtorStep{CtorOp::StoreU8, 305, 0x00000000u}, CtorStep{CtorOp::StoreU8, 17, 0x00000001u},
        CtorStep{CtorOp::StoreU8, 20, 0x00000000u}, CtorStep{CtorOp::StoreU8, 304, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 19, 0x00000000u}, CtorStep{CtorOp::StoreU8, 303, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 18, 0x00000000u}, CtorStep{CtorOp::StoreU32, 224, 0xffffffffu},
        CtorStep{CtorOp::StoreU8, 306, 0x00000000u}, CtorStep{CtorOp::StoreU32, 228, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 260, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 196, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 276, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 272, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 280, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 200, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 204, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 268, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 288, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 264, 0xffffffffu},
        CtorStep{CtorOp::StoreU8, 299, 0x00000000u}, CtorStep{CtorOp::StoreU8, 300, 0x000000ffu},
        CtorStep{CtorOp::StoreU8, 296, 0x00000000u}, CtorStep{CtorOp::StoreU32, 292, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 284, 0x00000000u}, CtorStep{CtorOp::StoreU8, 297, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 164, 0x3c088889u}, CtorStep{CtorOp::StoreU8, 301, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 172, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 302, 0x00000000u}>));
BOTW_EXPORT(
    0x0366fde4,
    (&construct0<
        36u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x1030271cu}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 8, 0x41a00000u}, CtorStep{CtorOp::StoreU32, 12, 0x3f800000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 29, 0x00000000u}>));
BOTW_EXPORT(0x03670ef0, (&construct0<16u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103029ccu},
                                     CtorStep{CtorOp::StoreU32, 8, 0x103029d0u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x10302a38u}>));
BOTW_EXPORT(
    0x03683084,
    (&construct0<
        24u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x49742400u}, CtorStep{CtorOp::StoreU32, 8, 0x49742400u},
        CtorStep{CtorOp::StoreU32, 16, 0x3f800000u}, CtorStep{CtorOp::StoreU16, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 22, 0x00000000u}, CtorStep{CtorOp::StoreU8, 23, 0x00000000u},
        CtorStep{CtorOp::Call1Const, 0, 0x03683018u, 0x00000000u}>));
BOTW_EXPORT(0x03688e4c, (&construct0<1120u, CtorStep{CtorOp::Call0, 0, 0x0368313cu},
                                     CtorStep{CtorOp::Call3Const, 96, 0x0420cbd8u, 0x00000019u,
                                              0x00000018u, 0x03688dfcull}>));
BOTW_EXPORT(
    0x0369434c,
    (&construct0<
        24u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreSelfPtr, 8, 0u},
        CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u}>));
BOTW_EXPORT(
    0x036959fc,
    (&construct0<
        24u, CtorStep{CtorOp::StoreSelfPtr, 4, 0u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreSelfPtr, 0, 0u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(
    0x0369f0ac,
    (&construct0<
        40u, CtorStep{CtorOp::Call0, 0, 0x0369fff8u}, CtorStep{CtorOp::StoreSelfPtr, 28, 0u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU16, 36, 0x00000affu},
        CtorStep{CtorOp::StoreU32, 16, 0x10304664u}>));
BOTW_EXPORT(0x0369f540, (&construct0<148u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 144, 0x00000000u}>));
BOTW_EXPORT(0x036c1a64, (&construct0<14900u, CtorStep{CtorOp::Call3Const, 304, 0x0420cbd8u,
                                                      0x00000013u, 0x00000300u, 0x036cf564ull}>));
BOTW_EXPORT(
    0x036ddfe4,
    (&construct0<16u, CtorStep{CtorOp::StoreSelfPtr, 0, 0u}, CtorStep{CtorOp::StoreSelfPtr, 4, 0u},
                 CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 12, 0xffffffffu}>));
BOTW_EXPORT(
    0x036de054,
    (&construct0<16u, CtorStep{CtorOp::StoreSelfPtr, 0, 0u}, CtorStep{CtorOp::StoreSelfPtr, 4, 0u},
                 CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 12, 0xffffffffu}>));
BOTW_EXPORT(
    0x036de424,
    (&construct0<
        40u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreSelfPtr, 12, 8u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreSelfPtr, 8, 8u}, CtorStep{CtorOp::StoreU32, 20, 0xffffffffu},
        CtorStep{CtorOp::Call0, 24, 0x03987f08u}, CtorStep{CtorOp::StoreU32, 20, 0x000002b0u}>));
BOTW_EXPORT(0x036efcc8, (&construct0<384u, CtorStep{CtorOp::Call0, 0, 0x03a82f34u}>));
BOTW_EXPORT(0x036efd10, (&construct0<12u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(
    0x037026c4,
    (&construct0<
        268u, CtorStep{CtorOp::StoreU32, 264, 0x1030a7f8u},
        CtorStep{CtorOp::StoreU32, 0, 0x00000003u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 40, 0x3f800000u},
        CtorStep{CtorOp::StoreU32, 36, 0x3f800000u}, CtorStep{CtorOp::StoreU32, 32, 0x3e23d70au},
        CtorStep{CtorOp::StoreU32, 28, 0x3df5c28fu}, CtorStep{CtorOp::StoreU32, 48, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 44, 0x00000000u}, CtorStep{CtorOp::StoreU32, 68, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 60, 0x3d4ccccdu}, CtorStep{CtorOp::StoreU32, 52, 0x3dcccccdu},
        CtorStep{CtorOp::StoreU32, 64, 0x3d4ccccdu}, CtorStep{CtorOp::StoreU32, 56, 0x00000000u}>));
BOTW_EXPORT(
    0x037048f0,
    (&construct0<
        44u, CtorStep{CtorOp::StoreU32, 40, 0x1030a984u},
        CtorStep{CtorOp::StoreU32, 0, 0x00000861u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x41a00000u}, CtorStep{CtorOp::StoreU32, 36, 0x41a00000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u}>));
BOTW_EXPORT(
    0x03707be8,
    (&construct0<
        32u, CtorStep{CtorOp::StoreU32, 28, 0x1030aaa8u},
        CtorStep{CtorOp::StoreU32, 0, 0x0000000bu}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x3f19999au}>));
BOTW_EXPORT(
    0x0370b660,
    (&construct0<
        60u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::Call0, 16, 0x03a4d9f4u}, CtorStep{CtorOp::StoreU32, 40, 0x1030acb4u},
        CtorStep{CtorOp::Call0, 44, 0x03a4d518u}>));
BOTW_EXPORT(0x0370bfd4, (&construct0<12u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 10, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 9, 0x00000000u}>));
BOTW_EXPORT(0x03713cac, (&construct0<16u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(
    0x03717c08,
    (&construct0<
        52u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::Call0, 4, 0x0370be20u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU8, 50, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 49, 0x00000000u}, CtorStep{CtorOp::StoreU8, 48, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 44, 0x00000000u}>));
BOTW_EXPORT(0x0378dfe8, (&construct0<147536u, CtorStep{CtorOp::Call0, 16, 0x030bb49cu},
                                     CtorStep{CtorOp::StoreU32, 76, 0x00000000u},
                                     CtorStep{CtorOp::Call1Const, 80, 0x04211384u, 0x00024000u},
                                     CtorStep{CtorOp::Call3Const, 80, 0x0420cbd8u, 0x00000800u,
                                              0x00000048u, 0x0378d794ull}>));
BOTW_EXPORT(
    0x03790c74,
    (&construct0<12u, CtorStep{CtorOp::StoreSelfPtr, 0, 0u}, CtorStep{CtorOp::StoreSelfPtr, 4, 0u},
                 CtorStep{CtorOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(
    0x03791d6c,
    (&construct2<
        20u, CtorStep{CtorOp::StoreArgU32, 8, 1u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreArgU8, 16, 2u}, CtorStep{CtorOp::StoreArgU8, 17, 2u},
        CtorStep{CtorOp::StoreU8, 19, 0x00000003u}, CtorStep{CtorOp::StoreU8, 18, 0x00000003u}>));
BOTW_EXPORT(0x037b4fe0, (&construct0<16u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(
    0x037b7cf0,
    (&construct1<
        32u, CtorStep{CtorOp::CallArg, 0, 0x030e9980u, 1u},
        CtorStep{CtorOp::StoreU32, 12, 0x1031b5d0u}, CtorStep{CtorOp::StoreU16, 22, 0x0000ffffu},
        CtorStep{CtorOp::StoreU16, 20, 0x0000ffffu}, CtorStep{CtorOp::StoreU16, 18, 0x0000ffffu},
        CtorStep{CtorOp::StoreU16, 16, 0x0000ffffu}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}>));
BOTW_EXPORT(0x037caf20, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(
    0x037cbe2c,
    (&construct0<
        164u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x7f7fffffu}, CtorStep{CtorOp::StoreU32, 36, 0xff7fffffu},
        CtorStep{CtorOp::StoreU32, 32, 0x7f7fffffu}, CtorStep{CtorOp::StoreU32, 40, 0xff7fffffu},
        CtorStep{CtorOp::Call0, 44, 0x030bc318u}>));
BOTW_EXPORT(0x037d2464, (&construct0<16u, CtorStep{CtorOp::Call0, 0, 0x0308f754u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x1031cd18u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x3f800000u}>));
BOTW_EXPORT(0x037d3774, (&construct0<16u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 4, 0x00000001u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x1031d06cu},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x1031d084u}>));
BOTW_EXPORT(0x037d3c28, (&construct0<24u, CtorStep{CtorOp::StoreU32, 20, 0x1031d20cu},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x037d7818, (&construct1<128u, CtorStep{CtorOp::CallArg, 0, 0x037d7f88u, 1u},
                                     CtorStep{CtorOp::StoreU8, 116, 0x00000001u},
                                     CtorStep{CtorOp::StoreU32, 112, 0x1031d924u},
                                     CtorStep{CtorOp::StoreU32, 124, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 120, 0x00000000u}>));
BOTW_EXPORT(
    0x037d96d0,
    (&construct0<16u, CtorStep{CtorOp::StoreSelfPtr, 0, 0u}, CtorStep{CtorOp::StoreSelfPtr, 4, 0u},
                 CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 12, 0xffffffffu}>));
BOTW_EXPORT(0x037d9990, (&construct0<120u, CtorStep{CtorOp::Call0, 0, 0x030cb670u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x1031e048u}>));
BOTW_EXPORT(0x037e591c, (&construct0<32u, CtorStep{CtorOp::Call0, 0, 0x030b70fcu},
                                     CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x1031eeb8u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x1031ef28u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(
    0x037e5ec0,
    (&construct0<
        48u, CtorStep{CtorOp::StoreU32, 44, 0x1031f334u}, CtorStep{CtorOp::StoreU8, 0, 0x00000001u},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::Call0, 12, 0x036293f8u}, CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}>));
BOTW_EXPORT(
    0x037fc9a0,
    (&construct0<16u, CtorStep{CtorOp::StoreSelfPtr, 0, 0u}, CtorStep{CtorOp::StoreSelfPtr, 4, 0u},
                 CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 12, 0xffffffffu}>));
BOTW_EXPORT(
    0x0382e36c,
    (&construct0<
        52u, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0xbf800000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreU8, 46, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU8, 45, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 44, 0x00000000u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU16, 48, 0x00000000u}>));
BOTW_EXPORT(0x0383325c, (&construct0<16u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(
    0x0385bfac,
    (&construct0<
        2856u, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::Call1Const, 40, 0x04211384u, 0x00000b00u}>));
BOTW_EXPORT(0x0385f77c, (&construct0<20u, CtorStep{CtorOp::StoreU16, 2, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263a00u}>));
BOTW_EXPORT(
    0x0385f8ac,
    (&construct0<
        28u, CtorStep{CtorOp::StoreU32, 16, 0x10328288u},
        CtorStep{CtorOp::StoreU16, 12, 0xffffffffu}, CtorStep{CtorOp::StoreU16, 14, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreU8, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x103282a8u},
        CtorStep{CtorOp::StoreU8, 21, 0x00000000u}>));
BOTW_EXPORT(0x03870870, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x1032a8c4u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x0389ff78, (&construct0<12u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 8, 0x00000000u}>));
BOTW_EXPORT(
    0x038a22cc,
    (&construct0<
        576u, CtorStep{CtorOp::StoreU32, 0, 0x1032ff48u},
        CtorStep{CtorOp::StoreU32, 4, 0x00000006u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::Call0, 20, 0x03abd324u}, CtorStep{CtorOp::StoreU32, 512, 0x00000003u},
        CtorStep{CtorOp::StoreU32, 508, 0x00000003u}, CtorStep{CtorOp::StoreU32, 520, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 516, 0x00000000u}, CtorStep{CtorOp::StoreU32, 564, 0x43480000u},
        CtorStep{CtorOp::StoreU32, 548, 0x3f800000u}, CtorStep{CtorOp::StoreU32, 544, 0x3e19999au},
        CtorStep{CtorOp::StoreU32, 560, 0x3f800000u}, CtorStep{CtorOp::StoreU8, 528, 0x00000001u},
        CtorStep{CtorOp::StoreU32, 536, 0x3fc00000u}, CtorStep{CtorOp::StoreU32, 552, 0x3a83126fu},
        CtorStep{CtorOp::StoreU32, 568, 0x3fc00000u}, CtorStep{CtorOp::StoreU32, 540, 0x3fc00000u},
        CtorStep{CtorOp::StoreU32, 556, 0x3ecccccdu}, CtorStep{CtorOp::StoreU32, 532, 0x40800000u},
        CtorStep{CtorOp::StoreU32, 524, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 572, 0x3f333333u}>));
BOTW_EXPORT(0x038a5080, (&construct0<188u, CtorStep{CtorOp::Call0, 0, 0x03a7e38cu},
                                     CtorStep{CtorOp::Call0, 160, 0x03a4d9f4u},
                                     CtorStep{CtorOp::StoreU32, 184, 0x1032fce4u}>));
BOTW_EXPORT(
    0x038a8138,
    (&construct0<
        20u, CtorStep{CtorOp::StoreU32, 0, 0x10330514u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreU8, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 13, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x3dcccccdu}>));
BOTW_EXPORT(
    0x038ad2c4,
    (&construct0<
        688u, CtorStep{CtorOp::Call0, 0, 0x03a7e38cu}, CtorStep{CtorOp::Call0, 160, 0x03a82f34u},
        CtorStep{CtorOp::StoreU32, 540, 0xffffffffu}, CtorStep{CtorOp::Call0, 544, 0x038ea9ecu},
        CtorStep{CtorOp::Call1Const, 644, 0x04211384u, 0x0000000cu},
        CtorStep{CtorOp::StoreU32, 652, 0x00000000u}, CtorStep{CtorOp::StoreU8, 660, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 664, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 668, 0x103308acu},
        CtorStep{CtorOp::StoreU32, 672, 0x10263910u}, CtorStep{CtorOp::StoreU32, 676, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 680, 0x103308acu},
        CtorStep{CtorOp::StoreU32, 684, 0x10263910u}>));
BOTW_EXPORT(0x038ad3e0, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x038b04d0, (&construct0<508u, CtorStep{CtorOp::StoreU32, 0, 0x103311e0u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::Call0, 16, 0x03abd324u},
                                     CtorStep{CtorOp::StoreU32, 504, 0x00000000u}>));
BOTW_EXPORT(0x038b3000, (&construct0<508u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103312e0u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000002u},
                                     CtorStep{CtorOp::Call0, 12, 0x03abd324u},
                                     CtorStep{CtorOp::StoreU8, 500, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 504, 0x00000000u}>));
BOTW_EXPORT(
    0x038b5b28,
    (&construct0<
        76u, CtorStep{CtorOp::StoreU32, 72, 0x10331ae8u}, CtorStep{CtorOp::Call0, 0, 0x030bb49cu},
        CtorStep{CtorOp::StoreU32, 60, 0x00000000u}, CtorStep{CtorOp::StoreU32, 64, 0x00000000u},
        CtorStep{CtorOp::StoreU16, 70, 0x0000ffffu}, CtorStep{CtorOp::StoreU16, 68, 0x0000ffffu}>));
BOTW_EXPORT(0x038bf14c, (&construct0<40u, CtorStep{CtorOp::StoreU32, 36, 0x10331fdcu},
                                     CtorStep{CtorOp::Call0, 0, 0x03b24e98u},
                                     CtorStep{CtorOp::StoreU8, 32, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 33, 0x00000000u},
                                     CtorStep{CtorOp::StoreU16, 2, 0x0000ffffu}>));
BOTW_EXPORT(0x038bf378, (&construct0<12u, CtorStep{CtorOp::StoreU32, 8, 0x10332014u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x038cb2b8, (&construct0<16u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(
    0x038d56b0,
    (&construct0<
        40u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreSelfPtr, 8, 0u},
        CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x10332ff0u}, CtorStep{CtorOp::StoreU8, 32, 0x00000001u}>));
BOTW_EXPORT(0x038dffbc, (&construct1<20u, CtorStep{CtorOp::StoreU32, 16, 0x10334370u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreArgU32, 12, 1u}>));
BOTW_EXPORT(
    0x038e4638,
    (&construct0<
        100u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::Call1Const, 4, 0x04211384u, 0x00000008u},
        CtorStep{CtorOp::StoreU8, 13, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 14, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU16, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU16, 18, 0x00000000u}, CtorStep{CtorOp::StoreU8, 12, 0x00000000u},
        CtorStep{CtorOp::Call2Const, 40, 0x030bb588u, 0x00000000u, 0x00000002u}>));
BOTW_EXPORT(0x038e6df8, (&construct0<36u, CtorStep{CtorOp::Call0, 0, 0x037e591cu},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103345ccu},
                                     CtorStep{CtorOp::StoreU32, 24, 0x1033463cu},
                                     CtorStep{CtorOp::StoreU32, 32, 0x00000000u}>));
BOTW_EXPORT(
    0x038e9fe0,
    (&construct0<
        68u, CtorStep{CtorOp::StoreU32, 64, 0x10334b78u}, CtorStep{CtorOp::Call0, 0, 0x037e5ec0u},
        CtorStep{CtorOp::StoreU32, 52, 0x00000000u}, CtorStep{CtorOp::StoreU32, 48, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 60, 0x00000000u}, CtorStep{CtorOp::StoreU32, 56, 0x00000000u}>));
BOTW_EXPORT(
    0x038ef710,
    (&construct0<
        24u, CtorStep{CtorOp::StoreSelfPtr, 4, 0u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreSelfPtr, 0, 0u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(
    0x038ef9e0,
    (&construct0<
        884u, CtorStep{CtorOp::StoreU32, 0, 0x10335588u},
        CtorStep{CtorOp::Call3Const, 4, 0x0420cbd8u, 0x00000006u, 0x00000084u, 0x038ef960ull},
        CtorStep{CtorOp::StoreU32, 796, 0x00000000u}, CtorStep{CtorOp::Call0, 800, 0x030bb49cu},
        CtorStep{CtorOp::StoreU32, 860, 0x00000000u}, CtorStep{CtorOp::StoreU8, 864, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 868, 0x41a00000u}, CtorStep{CtorOp::StoreU32, 872, 0x42f00000u},
        CtorStep{CtorOp::StoreU32, 880, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 876, 0x00000000u}>));
BOTW_EXPORT(
    0x038f0c5c,
    (&construct0<
        40u, CtorStep{CtorOp::StoreU32, 0, 0x103359dcu}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 4, 0x103359f4u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU16, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x10335718u},
        CtorStep{CtorOp::StoreU16, 30, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x10335730u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u}>));
BOTW_EXPORT(0x03905d6c, (&construct0<16u, CtorStep{CtorOp::StoreU32, 0, 0x103372c0u},
                                     CtorStep{CtorOp::Call0, 4, 0x03ba9bc4u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10337328u}>));
BOTW_EXPORT(0x03905e0c, (&construct0<16u, CtorStep{CtorOp::StoreU32, 0, 0x103372c0u},
                                     CtorStep{CtorOp::Call0, 4, 0x03ba9bc4u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10337390u}>));
BOTW_EXPORT(0x03905eac, (&construct0<16u, CtorStep{CtorOp::StoreU32, 0, 0x103372c0u},
                                     CtorStep{CtorOp::Call0, 4, 0x03ba9bc4u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103373f8u}>));
BOTW_EXPORT(0x03923b70, (&construct0<20u, CtorStep{CtorOp::StoreU16, 2, 0x00000000u},
                                     CtorStep{CtorOp::StoreU16, 6, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 13, 0x00000000u},
                                     CtorStep{CtorOp::StoreU16, 16, 0x00000000u}>));
BOTW_EXPORT(
    0x03926314,
    (&construct0<
        312u, CtorStep{CtorOp::Call0, 0, 0x039298f4u}, CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000010u}, CtorStep{CtorOp::StoreU32, 32, 0x10339690u},
        CtorStep{CtorOp::StoreU32, 48, 0x00000000u}, CtorStep{CtorOp::StoreU32, 44, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 56, 0x00000000u}, CtorStep{CtorOp::StoreU32, 52, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 60, 0x00000000u}, CtorStep{CtorOp::Call0, 192, 0x0370b660u},
        CtorStep{CtorOp::Call0, 252, 0x0370b660u}>));
BOTW_EXPORT(0x03927098, (&construct0<44u, CtorStep{CtorOp::Call0, 0, 0x03928090u},
                                     CtorStep{CtorOp::StoreU32, 32, 0x10339848u}>));
BOTW_EXPORT(0x03928090, (&construct0<44u, CtorStep{CtorOp::Call0, 0, 0x039298f4u},
                                     CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 32, 0x1033994cu},
                                     CtorStep{CtorOp::StoreU32, 36, 0x00000000u}>));
BOTW_EXPORT(0x03928f44, (&construct0<44u, CtorStep{CtorOp::Call0, 0, 0x039298f4u},
                                     CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 32, 0x10339a10u},
                                     CtorStep{CtorOp::StoreU32, 36, 0x00000000u}>));
BOTW_EXPORT(0x03932d08, (&construct0<68u, CtorStep{CtorOp::StoreU32, 0, 0x1033b104u},
                                     CtorStep{CtorOp::Call0, 20, 0x037e5ec0u}>));
BOTW_EXPORT(
    0x03945040,
    (&construct0<
        32u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x3f800000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0xbf800000u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(
    0x03948520,
    (&construct0<
        28u, CtorStep{CtorOp::StoreU32, 24, 0x1033fb80u},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 20, 0x00000001u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x03949bfc, (&construct0<20u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x1033fb90u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x1033fbccu},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(
    0x03949c84,
    (&construct0<
        24144u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24140, 0x1033fbbcu}, CtorStep{CtorOp::Call0, 4, 0x030df404u},
        CtorStep{CtorOp::Call1Const, 136, 0x04211384u, 0x00005dc0u},
        CtorStep{CtorOp::Call3Const, 136, 0x0420cbd8u, 0x000004b0u, 0x00000014u, 0x03949bfcull},
        CtorStep{CtorOp::StoreU32, 24136, 0x00000000u}>));
BOTW_EXPORT(
    0x03973080,
    (&construct0<
        212u, CtorStep{CtorOp::StoreU16, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 8, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::Call3Const, 20, 0x0420cbd8u, 0x00000020u, 0x00000004u, 0x03973a6cull},
        CtorStep{CtorOp::Call3Const, 148, 0x0420cbd8u, 0x0000000fu, 0x00000004u, 0x03973a6cull},
        CtorStep{CtorOp::StoreU32, 208, 0x00000000u}>));
BOTW_EXPORT(0x03975ea0, (&construct0<32u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u},
                                     CtorStep{CtorOp::Call0, 8, 0x039e3fe8u}>));
BOTW_EXPORT(
    0x03180024,
    (&makeHeap2<
        84u, 4u, CtorStep{CtorOp::StoreU32, 56, 0x1028b658u},
        CtorStep{CtorOp::Call0, 0, 0x031780dcu}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreArgU32, 28, 0u},
        CtorStep{CtorOp::StoreU32, 40, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 48, 0x3f800000u},
        CtorStep{CtorOp::StoreU8, 52, 0x00000000u}, CtorStep{CtorOp::StoreU32, 44, 0xffffffffu},
        CtorStep{CtorOp::StoreU8, 53, 0x00000000u}, CtorStep{CtorOp::StoreU32, 56, 0x1028b590u},
        CtorStep{CtorOp::StoreU32, 68, 0x00000000u}, CtorStep{CtorOp::StoreU32, 64, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 80, 0x00000000u}, CtorStep{CtorOp::StoreU32, 72, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 60, 0x00000000u}, CtorStep{CtorOp::StoreU32, 76, 0x00000000u}>));
BOTW_EXPORT(
    0x03180240,
    (&makeHeap2<
        64u, 4u, CtorStep{CtorOp::StoreU32, 56, 0x1028b658u},
        CtorStep{CtorOp::Call0, 0, 0x031780dcu}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreArgU32, 28, 0u},
        CtorStep{CtorOp::StoreU32, 40, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 48, 0x3f800000u},
        CtorStep{CtorOp::StoreU8, 52, 0x00000000u}, CtorStep{CtorOp::StoreU32, 44, 0xffffffffu},
        CtorStep{CtorOp::StoreU8, 53, 0x00000000u}, CtorStep{CtorOp::StoreU32, 56, 0x1028b980u},
        CtorStep{CtorOp::StoreU32, 60, 0x00000000u}>));
BOTW_EXPORT(
    0x035dc818,
    (&makeHeap2<
        108u, 4u, CtorStep{CtorOp::StoreArgU32, 4, 0u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x102ee468u}, CtorStep{CtorOp::Call0, 8, 0x03ad4ed0u},
        CtorStep{CtorOp::StoreU32, 32, 0x102eda58u}, CtorStep{CtorOp::Call0, 36, 0x03ad417cu},
        CtorStep{CtorOp::StoreU32, 68, 0x102eda10u}, CtorStep{CtorOp::StoreU32, 72, 0x102ee4b0u},
        CtorStep{CtorOp::Call0, 76, 0x03acfe58u}, CtorStep{CtorOp::StoreU32, 84, 0x102ed8f0u},
        CtorStep{CtorOp::Call0, 92, 0x03acfe58u}, CtorStep{CtorOp::StoreU32, 100, 0x102ed860u}>));
BOTW_EXPORT(
    0x035dc92c,
    (&makeHeap2<
        76u, 4u, CtorStep{CtorOp::StoreArgU32, 4, 0u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x102ee468u}, CtorStep{CtorOp::Call0, 8, 0x03ad4ed0u},
        CtorStep{CtorOp::StoreU32, 32, 0x102eda58u}, CtorStep{CtorOp::Call0, 36, 0x03ad417cu},
        CtorStep{CtorOp::StoreU32, 68, 0x102eda10u}, CtorStep{CtorOp::StoreU32, 72, 0x102ee4f8u}>));
BOTW_EXPORT(
    0x035dd418,
    (&makeHeap2<
        176u, 4u, CtorStep{CtorOp::StoreArgU32, 4, 0u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x102ee468u}, CtorStep{CtorOp::Call0, 8, 0x03ad4ed0u},
        CtorStep{CtorOp::StoreU32, 32, 0x102eda58u}, CtorStep{CtorOp::Call0, 36, 0x03ad417cu},
        CtorStep{CtorOp::StoreU32, 68, 0x102eda10u}, CtorStep{CtorOp::StoreU32, 72, 0x102ee768u},
        CtorStep{CtorOp::Call0, 76, 0x035e0dc8u}, CtorStep{CtorOp::Call0, 160, 0x03acfe58u},
        CtorStep{CtorOp::StoreU32, 168, 0x102ed8f0u}>));
BOTW_EXPORT(
    0x035dd508,
    (&makeHeap2<
        76u, 4u, CtorStep{CtorOp::StoreArgU32, 4, 0u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x102ee468u}, CtorStep{CtorOp::Call0, 8, 0x03ad4ed0u},
        CtorStep{CtorOp::StoreU32, 32, 0x102eda58u}, CtorStep{CtorOp::Call0, 36, 0x03ad417cu},
        CtorStep{CtorOp::StoreU32, 68, 0x102eda10u}, CtorStep{CtorOp::StoreU32, 72, 0x102ee7b0u}>));
BOTW_EXPORT(
    0x035dd5bc,
    (&makeHeap2<
        76u, 4u, CtorStep{CtorOp::StoreArgU32, 4, 0u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x102ee468u}, CtorStep{CtorOp::Call0, 8, 0x03ad4ed0u},
        CtorStep{CtorOp::StoreU32, 32, 0x102eda58u}, CtorStep{CtorOp::Call0, 36, 0x03ad417cu},
        CtorStep{CtorOp::StoreU32, 68, 0x102eda10u}, CtorStep{CtorOp::StoreU32, 72, 0x102ee7f8u}>));
BOTW_EXPORT(
    0x035dd670,
    (&makeHeap2<
        76u, 4u, CtorStep{CtorOp::StoreArgU32, 4, 0u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x102ee468u}, CtorStep{CtorOp::Call0, 8, 0x03ad4ed0u},
        CtorStep{CtorOp::StoreU32, 32, 0x102eda58u}, CtorStep{CtorOp::Call0, 36, 0x03ad417cu},
        CtorStep{CtorOp::StoreU32, 68, 0x102eda10u}, CtorStep{CtorOp::StoreU32, 72, 0x102ee840u}>));
BOTW_EXPORT(
    0x035dd724,
    (&makeHeap2<
        76u, 4u, CtorStep{CtorOp::StoreArgU32, 4, 0u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x102ee468u}, CtorStep{CtorOp::Call0, 8, 0x03ad4ed0u},
        CtorStep{CtorOp::StoreU32, 32, 0x102eda58u}, CtorStep{CtorOp::Call0, 36, 0x03ad417cu},
        CtorStep{CtorOp::StoreU32, 68, 0x102eda10u}, CtorStep{CtorOp::StoreU32, 72, 0x102ee888u}>));
BOTW_EXPORT(
    0x035dd7d8,
    (&makeHeap2<
        76u, 4u, CtorStep{CtorOp::StoreArgU32, 4, 0u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x102ee468u}, CtorStep{CtorOp::Call0, 8, 0x03ad4ed0u},
        CtorStep{CtorOp::StoreU32, 32, 0x102eda58u}, CtorStep{CtorOp::Call0, 36, 0x03ad417cu},
        CtorStep{CtorOp::StoreU32, 68, 0x102eda10u}, CtorStep{CtorOp::StoreU32, 72, 0x102ee8d0u}>));
BOTW_EXPORT(
    0x035dd88c,
    (&makeHeap2<
        76u, 4u, CtorStep{CtorOp::StoreArgU32, 4, 0u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x102ee468u}, CtorStep{CtorOp::Call0, 8, 0x03ad4ed0u},
        CtorStep{CtorOp::StoreU32, 32, 0x102eda58u}, CtorStep{CtorOp::Call0, 36, 0x03ad417cu},
        CtorStep{CtorOp::StoreU32, 68, 0x102eda10u}, CtorStep{CtorOp::StoreU32, 72, 0x102ee918u}>));
BOTW_EXPORT(
    0x035dd940,
    (&makeHeap2<
        76u, 4u, CtorStep{CtorOp::StoreArgU32, 4, 0u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x102ee468u}, CtorStep{CtorOp::Call0, 8, 0x03ad4ed0u},
        CtorStep{CtorOp::StoreU32, 32, 0x102eda58u}, CtorStep{CtorOp::Call0, 36, 0x03ad417cu},
        CtorStep{CtorOp::StoreU32, 68, 0x102eda10u}, CtorStep{CtorOp::StoreU32, 72, 0x102ee960u}>));
BOTW_EXPORT(
    0x035dd9f4,
    (&makeHeap2<
        76u, 4u, CtorStep{CtorOp::StoreArgU32, 4, 0u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x102ee468u}, CtorStep{CtorOp::Call0, 8, 0x03ad4ed0u},
        CtorStep{CtorOp::StoreU32, 32, 0x102eda58u}, CtorStep{CtorOp::Call0, 36, 0x03ad417cu},
        CtorStep{CtorOp::StoreU32, 68, 0x102eda10u}, CtorStep{CtorOp::StoreU32, 72, 0x102ee9a8u}>));
BOTW_EXPORT(
    0x035ddaa8,
    (&makeHeap2<
        76u, 4u, CtorStep{CtorOp::StoreArgU32, 4, 0u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x102ee468u}, CtorStep{CtorOp::Call0, 8, 0x03ad4ed0u},
        CtorStep{CtorOp::StoreU32, 32, 0x102eda58u}, CtorStep{CtorOp::Call0, 36, 0x03ad417cu},
        CtorStep{CtorOp::StoreU32, 68, 0x102eda10u}, CtorStep{CtorOp::StoreU32, 72, 0x102ee9f0u}>));
BOTW_EXPORT(
    0x035ddb5c,
    (&makeHeap2<
        76u, 4u, CtorStep{CtorOp::StoreArgU32, 4, 0u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x102ee468u}, CtorStep{CtorOp::Call0, 8, 0x03ad4ed0u},
        CtorStep{CtorOp::StoreU32, 32, 0x102eda58u}, CtorStep{CtorOp::Call0, 36, 0x03ad417cu},
        CtorStep{CtorOp::StoreU32, 68, 0x102eda10u}, CtorStep{CtorOp::StoreU32, 72, 0x102eea38u}>));
BOTW_EXPORT(
    0x035ddc10,
    (&makeHeap2<
        76u, 4u, CtorStep{CtorOp::StoreArgU32, 4, 0u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x102ee468u}, CtorStep{CtorOp::Call0, 8, 0x03ad4ed0u},
        CtorStep{CtorOp::StoreU32, 32, 0x102eda58u}, CtorStep{CtorOp::Call0, 36, 0x03ad417cu},
        CtorStep{CtorOp::StoreU32, 68, 0x102eda10u}, CtorStep{CtorOp::StoreU32, 72, 0x102eea80u}>));

} // namespace ksys

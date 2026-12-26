// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace ksys {

namespace {

constexpr u32 kOperatorNewAddr = 0x0308e578u;
constexpr u32 kOperatorNewHeapAddr = 0x0308e5a0u;
constexpr u32 kVecNewAddr = 0x0420cd64u;

enum class CtorExtraOp : u8 {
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

struct CtorExtraStep {
    CtorExtraOp op;
    s32 offset;
    u32 param_a = 0;
    u32 param_b = 0;
    u32 param_c = 0;
    u64 param_64 = 0;
};

template <CtorExtraStep Step>
inline void runCtorExtraStep(u8* self, u32 a0, u32 a1, u32 a2, u32 a3) {
    auto pickArg = [&](u32 idx) -> u32 {
        return idx == 0u ? a0 : (idx == 1u ? a1 : (idx == 2u ? a2 : a3));
    };
    if constexpr (Step.op == CtorExtraOp::StoreU32) {
#if BOTW_GUEST_LAYOUT
        *reinterpret_cast<be<u32>*>(self + Step.offset) = Step.param_a;
#else
        (void)self;
#endif
    } else if constexpr (Step.op == CtorExtraOp::StoreU64) {
#if BOTW_GUEST_LAYOUT
        *reinterpret_cast<be<u64>*>(self + Step.offset) = Step.param_64;
#else
        (void)self;
#endif
    } else if constexpr (Step.op == CtorExtraOp::StoreU16) {
        *reinterpret_cast<be<u16>*>(self + Step.offset) = static_cast<u16>(Step.param_a);
    } else if constexpr (Step.op == CtorExtraOp::StoreU8) {
        *(self + Step.offset) = static_cast<u8>(Step.param_a);
    } else if constexpr (Step.op == CtorExtraOp::StoreArgU32) {
        *reinterpret_cast<be<u32>*>(self + Step.offset) = pickArg(Step.param_a);
    } else if constexpr (Step.op == CtorExtraOp::StoreArgU16) {
        *reinterpret_cast<be<u16>*>(self + Step.offset) = static_cast<u16>(pickArg(Step.param_a));
    } else if constexpr (Step.op == CtorExtraOp::StoreArgU8) {
        *(self + Step.offset) = static_cast<u8>(pickArg(Step.param_a));
    } else if constexpr (Step.op == CtorExtraOp::StoreSelfPtr) {
#if BOTW_GUEST_LAYOUT
        *reinterpret_cast<be<u32>*>(self + Step.offset) = botw::host_to_guest(self) + Step.param_a;
#else
        (void)self;
#endif
    } else if constexpr (Step.op == CtorExtraOp::Call0) {
        botw::abi::call<void>(Step.param_a, self + Step.offset);
    } else if constexpr (Step.op == CtorExtraOp::CallArg) {
        botw::abi::call<void>(Step.param_a, self + Step.offset, pickArg(Step.param_b));
    } else if constexpr (Step.op == CtorExtraOp::Call1Const) {
        botw::abi::call<void>(Step.param_a, self + Step.offset, Step.param_b);
    } else if constexpr (Step.op == CtorExtraOp::Call2Const) {
        botw::abi::call<void>(Step.param_a, self + Step.offset, Step.param_b, Step.param_c);
    } else if constexpr (Step.op == CtorExtraOp::Call3Const) {
        botw::abi::call<void>(Step.param_a, self + Step.offset, Step.param_b, Step.param_c,
                              static_cast<u32>(Step.param_64));
    } else if constexpr (Step.op == CtorExtraOp::CallSelfOff) {
        botw::abi::call<void>(Step.param_a, self + Step.offset,
                              self + static_cast<s32>(Step.param_b));
    } else if constexpr (Step.op == CtorExtraOp::VecNew) {
        botw::abi::call<void>(kVecNewAddr, self + Step.offset, Step.param_a, Step.param_b,
                              Step.param_c);
    }
    (void)pickArg;
}

template <u32 Size, CtorExtraStep... Steps> [[maybe_unused]] void* construct0(void* self) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, Size);
        if (self == nullptr)
            return nullptr;
    }
    auto* base = static_cast<u8*>(self);
    (runCtorExtraStep<Steps>(base, 0u, 0u, 0u, 0u), ...);
    return self;
}

template <u32 Size, CtorExtraStep... Steps> [[maybe_unused]] void* construct1(void* self, u32 a1) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, Size);
        if (self == nullptr)
            return nullptr;
    }
    auto* base = static_cast<u8*>(self);
    (runCtorExtraStep<Steps>(base, 0u, a1, 0u, 0u), ...);
    return self;
}

template <u32 Size, CtorExtraStep... Steps>
[[maybe_unused]] void* construct2(void* self, u32 a1, u32 a2) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, Size);
        if (self == nullptr)
            return nullptr;
    }
    auto* base = static_cast<u8*>(self);
    (runCtorExtraStep<Steps>(base, 0u, a1, a2, 0u), ...);
    return self;
}

template <u32 Size, u32 Align, CtorExtraStep... Steps>
[[maybe_unused]] void* makeHeap2(u32 a0, void* heap) {
    void* self = botw::abi::call<void*>(kOperatorNewHeapAddr, Size, heap, Align);
    if (self == nullptr)
        return nullptr;
    auto* base = static_cast<u8*>(self);
    (runCtorExtraStep<Steps>(base, a0, 0u, 0u, 0u), ...);
    return self;
}

} // namespace

BOTW_EXPORT(0x031889ac, (&construct1<236u, CtorExtraStep{CtorExtraOp::StoreArgU32, 0, 1u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x3f800000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x3f800000u},
                                     CtorExtraStep{CtorExtraOp::CallArg, 12, 0x031899bcu, 1u},
                                     CtorExtraStep{CtorExtraOp::CallArg, 184, 0x03185a38u, 1u}>));
BOTW_EXPORT(0x03192504, (&construct0<36u, CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x1028c0f0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x10263910u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x1028c16cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u}>));
BOTW_EXPORT(0x031a0838, (&construct0<40u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03ad417cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x1028c840u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x1028c790u}>));
BOTW_EXPORT(0x031bba2c, (&construct0<32u, CtorExtraStep{CtorExtraOp::StoreSelfPtr, 4, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 0, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 24, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 25, 0x00000001u}>));
BOTW_EXPORT(0x031f6898, (&construct0<24u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x0378dca0u},
                                     CtorExtraStep{CtorExtraOp::Call0, 12, 0x0378c550u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 21, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 20, 0x00000000u}>));
BOTW_EXPORT(0x031f9818,
            (&construct0<196u, CtorExtraStep{CtorExtraOp::StoreU16, 0, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU16, 2, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::Call1Const, 4, 0x04211384u, 0x000000c0u}>));
BOTW_EXPORT(0x031fe718, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x10263910u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x1029605du},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x102961fcu}>));
BOTW_EXPORT(0x031fe8cc, (&construct0<32u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x10263910u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x10296061u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x102965f0u}>));
BOTW_EXPORT(0x032f186c, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x10263910u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x033796d4, (&construct0<24u, CtorExtraStep{CtorExtraOp::StoreSelfPtr, 4, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 0, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(0x0340ecd4, (&construct0<28u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03a4d9f4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x102c0d90u}>));
BOTW_EXPORT(0x0340ed28, (&construct0<28u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03a4d9f4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x102c0da0u}>));
BOTW_EXPORT(0x0341acc4, (&construct0<20u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x10263910u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x102c0e67u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x102c1454u}>));
BOTW_EXPORT(0x0341d860, (&construct0<20u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x461c4000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x42c80000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0xc16b3334u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(0x03421870,
            (&construct0<112u, CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102c31dcu},
                         CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::Call1Const, 40, 0x04211384u, 0x00000020u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 76, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102c31ecu},
                         CtorExtraStep{CtorExtraOp::StoreU8, 108, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 84, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 92, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 100, 0x3f800000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 104, 0x3f800000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 96, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU8, 109, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU8, 110, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 80, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 88, 0x00000000u}>));
BOTW_EXPORT(0x03443784, (&construct0<16u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03acfe58u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x102c6c2cu}>));
BOTW_EXPORT(0x03443a30, (&construct0<24u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03acfe58u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x102c6cbcu}>));
BOTW_EXPORT(0x03461780, (&construct0<24u, CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x102c8a0cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x102c8a2cu}>));
BOTW_EXPORT(0x03462b48, (&construct0<60u, CtorExtraStep{CtorExtraOp::StoreU32, 8, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x102c8b5cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::Call0, 12, 0x039886b4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 56, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 48, 0x3f800000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 44, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 52, 0x00000000u}>));
BOTW_EXPORT(0x034eafe0, (&construct0<36u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x037e591cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x102cf698u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x102cf708u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x00000000u}>));
BOTW_EXPORT(0x034ec848, (&construct0<344u, CtorExtraStep{CtorExtraOp::StoreU32, 340, 0x102cf9dcu},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 52, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 56, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 80, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 48, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 60, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 76, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 44, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 64, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 40, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 84, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::Call0, 88, 0x038e8920u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 100, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 96, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 92, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 116, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 112, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 104, 0x102cf878u},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 114, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 108, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 104, 0x102cf890u},
                                     CtorExtraStep{CtorExtraOp::Call0, 120, 0x038e8630u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 152, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 156, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::Call0, 160, 0x037e5ec0u},
                                     CtorExtraStep{CtorExtraOp::Call3Const, 208, 0x03626e60u,
                                                   0x00000000u, 0x00000002u, 0x00000001ull},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 272, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 276, 0x00000001u},
                                     CtorExtraStep{CtorExtraOp::Call0, 280, 0x030bb49cu},
                                     CtorExtraStep{CtorExtraOp::Call0, 208, 0x03627028u}>));
BOTW_EXPORT(0x034fac10, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x102d0984u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x03559f60, (&construct0<652u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x102e239cu},
                                     CtorExtraStep{CtorExtraOp::Call3Const, 4, 0x0420cbd8u,
                                                   0x00000004u, 0x0000008cu, 0x03559ed4ull},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 564, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 568, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::Call0, 572, 0x030bb49cu},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 640, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 632, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 636, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 644, 0x41a00000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 648, 0x42f00000u}>));
BOTW_EXPORT(0x0355b1a8, (&construct1<1368u, CtorExtraStep{CtorExtraOp::CallArg, 0, 0x03795650u, 1u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 1340, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 1349, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 1356, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 1344, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 240, 0x102e28b8u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 1348, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 128, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 364, 0x037a7cb8u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 356, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 232, 0x102e2408u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 1357, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 268, 0x0000000fu},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 362, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 360, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 1360, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 1352, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 1364, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 236, 0x102e28d0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x102e28a8u}>));
BOTW_EXPORT(0x0355c5bc, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreSelfPtr, 0, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 4, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0xffffffffu}>));
BOTW_EXPORT(0x0355f05c, (&construct0<120u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x102e2c1cu},
                                     CtorExtraStep{CtorExtraOp::Call0, 4, 0x0378c550u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 20, 16u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 16, 16u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 48, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 44, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 52, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 40, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::Call0, 56, 0x030bb49cu},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 116, 0x00000000u}>));
BOTW_EXPORT(0x0355fd7c,
            (&construct0<168u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x102e2f08u},
                         CtorExtraStep{CtorExtraOp::Call1Const, 8, 0x04211384u, 0x00000060u},
                         CtorExtraStep{CtorExtraOp::Call3Const, 8, 0x0420cbd8u, 0x00000002u,
                                       0x00000030u, 0x03565368ull},
                         CtorExtraStep{CtorExtraOp::Call1Const, 104, 0x04211384u, 0x00000030u},
                         CtorExtraStep{CtorExtraOp::Call3Const, 104, 0x0420cbd8u, 0x00000002u,
                                       0x00000018u, 0x03565270ull},
                         CtorExtraStep{CtorExtraOp::StoreU32, 156, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 160, 0x3f800000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 164, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 152, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::Call0, 0, 0x0355fc5cu}>));
BOTW_EXPORT(0x0355fedc,
            (&construct0<120u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x102e2f60u},
                         CtorExtraStep{CtorExtraOp::Call1Const, 8, 0x04211384u, 0x00000060u},
                         CtorExtraStep{CtorExtraOp::Call3Const, 8, 0x0420cbd8u, 0x00000002u,
                                       0x00000030u, 0x03565368ull},
                         CtorExtraStep{CtorExtraOp::StoreU32, 108, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 112, 0x3f800000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 116, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 104, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::Call0, 0, 0x0355fe38u}>));
BOTW_EXPORT(0x035652c0, (&construct0<2616u,
                                     CtorExtraStep{CtorExtraOp::Call3Const, 0, 0x0420cbd8u,
                                                   0x00000040u, 0x00000028u, 0x0355fba0ull},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 2592, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 2584, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 2564, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 2596, 0x42a00000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 2568, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 2588, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 2608, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 2612, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 2576, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 2560, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 2572, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 2580, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 2600, 0x43c80000u}>));
BOTW_EXPORT(0x035659dc,
            (&construct0<120u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x102e33c0u},
                         CtorExtraStep{CtorExtraOp::Call1Const, 8, 0x04211384u, 0x00000060u},
                         CtorExtraStep{CtorExtraOp::Call3Const, 8, 0x0420cbd8u, 0x00000002u,
                                       0x00000030u, 0x0356a670ull},
                         CtorExtraStep{CtorExtraOp::StoreU32, 108, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 112, 0x3f800000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 116, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 104, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::Call0, 0, 0x03565938u}>));
BOTW_EXPORT(0x0356cbc4, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreSelfPtr, 0, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 4, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0xffffffffu}>));
BOTW_EXPORT(0x03570990, (&construct0<24u, CtorExtraStep{CtorExtraOp::StoreSelfPtr, 4, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 0, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(0x03570a4c, (&construct0<24u, CtorExtraStep{CtorExtraOp::StoreSelfPtr, 4, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 0, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(0x0357346c, (&construct1<1320u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x102e4130u},
                                     CtorExtraStep{CtorExtraOp::Call3Const, 4, 0x0420cbd8u,
                                                   0x00000008u, 0x0000009cu, 0x0357625cull},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 1252, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 1256, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 1268, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 1269, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 1264, 0x00000003u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 1260, 0x00000006u},
                                     CtorExtraStep{CtorExtraOp::CallArg, 1272, 0x03596fdcu, 1u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 1316, 0x00000000u}>));
BOTW_EXPORT(0x0357fa0c, (&construct0<12u, CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x102e5364u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x0358f854, (&construct0<28u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x102e66d8u},
                                     CtorExtraStep{CtorExtraOp::Call0, 12, 0x03ba9bc4u},
                                     CtorExtraStep{CtorExtraOp::Call0, 20, 0x03ba9bc4u}>));
BOTW_EXPORT(0x03590398, (&construct0<104u, CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x3f19999au},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x3dcccccdu},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 6, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x3ecccccdu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 44, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 56, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 64, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 76, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 84, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 88, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x102e6a3cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x00000001u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 80, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 93, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 5, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 40, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 48, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 60, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x3f19999au},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 92, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 52, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 96, 0x42c80000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 100, 0x43fa0000u}>));
BOTW_EXPORT(0x035925fc, (&construct0<56u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 52, 0x102e6b84u},
                                     CtorExtraStep{CtorExtraOp::Call0, 4, 0x037e5ec0u}>));
BOTW_EXPORT(0x035bcc98, (&construct0<24u, CtorExtraStep{CtorExtraOp::StoreU16, 2, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 6, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 18, 0x00000000u}>));
BOTW_EXPORT(0x035e0dc8, (&construct0<84u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03acfe58u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x102ef5b8u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x10263910u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x10263a00u},
                                     CtorExtraStep{CtorExtraOp::Call0, 20, 0x03acfe58u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x102ef528u},
                                     CtorExtraStep{CtorExtraOp::Call0, 44, 0x03acfe58u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 52, 0x102ef528u},
                                     CtorExtraStep{CtorExtraOp::Call0, 68, 0x03acfe58u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 76, 0x102ef498u}>));
BOTW_EXPORT(0x035efdec, (&construct0<516u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x0360589cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x102f4c48u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 168, 0x102f5050u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x102f5040u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 164, 0x102f5068u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 448, 0x00000100u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 452, 0x102f4048u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 500, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 512, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 460, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 508, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 468, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 504, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 488, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 464, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 480, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 456, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 476, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 492, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 496, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 484, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 469, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 472, 0x00000000u}>));
BOTW_EXPORT(0x035f27d8, (&construct0<500u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x0360589cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x102f5228u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 168, 0x102f5630u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 448, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 164, 0x102f5648u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x102f5620u},
                                     CtorExtraStep{CtorExtraOp::Call0, 452, 0x03a3c12cu},
                                     CtorExtraStep{CtorExtraOp::Call0, 468, 0x03a3c12cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 484, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 496, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 488, 0x00000001u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 492, 0xffffffffu}>));
BOTW_EXPORT(0x035f6cec, (&construct0<452u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x0360589cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x102f6670u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 448, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 164, 0x102f6698u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 168, 0x102f6680u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x102f6278u}>));
BOTW_EXPORT(0x035f99bc, (&construct0<476u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x0360589cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x102f7100u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 460, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 461, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 462, 0x00000001u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 472, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 168, 0x102f7110u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 448, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 468, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x102f6d08u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 456, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 452, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 464, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 164, 0x102f7128u}>));
BOTW_EXPORT(0x03603b10, (&construct0<164u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03a3e24cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x102f8d20u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x102f8f48u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 160, 0x00000000u}>));
BOTW_EXPORT(0x03626c30, (&construct0<64u, CtorExtraStep{CtorExtraOp::StoreU8, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 60, 0x102fd2b4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::Call0, 8, 0x030de800u}>));
BOTW_EXPORT(0x0362f99c,
            (&construct0<144u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 140, 0x102fe694u},
                         CtorExtraStep{CtorExtraOp::Call0, 4, 0x032a0e7cu},
                         CtorExtraStep{CtorExtraOp::Call1Const, 104, 0x04211384u, 0x0000000cu},
                         CtorExtraStep{CtorExtraOp::StoreU32, 104, 0x102fe480u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 112, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 108, 0x102fe66cu},
                         CtorExtraStep{CtorExtraOp::StoreU32, 116, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 120, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreSelfPtr, 128, 4u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 124, 0x102fe540u},
                         CtorExtraStep{CtorExtraOp::StoreU8, 136, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU8, 137, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 132, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU8, 138, 0x00000000u}>));
BOTW_EXPORT(0x0364cfd8, (&construct0<16u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03acfe58u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x102ff4b4u}>));
BOTW_EXPORT(0x0364d04c, (&construct0<28u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03acfe58u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x102ff5d4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x3f800000u}>));
BOTW_EXPORT(0x0364d30c, (&construct0<16u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03acfe58u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x102ff544u}>));
BOTW_EXPORT(0x0364d9ac, (&construct0<60u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03acfe58u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x102ff544u},
                                     CtorExtraStep{CtorExtraOp::Call0, 16, 0x03acfe58u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x102ff544u},
                                     CtorExtraStep{CtorExtraOp::Call0, 32, 0x03ad4ed0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 56, 0x102ff664u}>));
BOTW_EXPORT(0x0364e654, (&construct0<28u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03670ef0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x10300928u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x10300918u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 27, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 25, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 26, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 24, 0x00000000u}>));
BOTW_EXPORT(0x0365e9fc, (&construct0<308u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03670ef0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x10301af4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x10301b5cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 124, 0x10301608u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 116, 112u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 120, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 112, 112u},
                                     CtorExtraStep{CtorExtraOp::Call0, 128, 0x0365dfb4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 248, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 188, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 156, 0x429d8000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 160, 0xbf800000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 192, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 240, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 212, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 184, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 176, 0x3f800000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 220, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 244, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 168, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 232, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 208, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 216, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 180, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 152, 0x429d8000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 236, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 252, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 256, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 298, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 16, 0x00000001u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 305, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 17, 0x00000001u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 304, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 19, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 303, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 18, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 224, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 306, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 228, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 260, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 196, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 276, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 272, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 280, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 200, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 204, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 268, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 288, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 264, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 299, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 300, 0x000000ffu},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 296, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 292, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 284, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 297, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 164, 0x3c088889u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 301, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 172, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 302, 0x00000000u}>));
BOTW_EXPORT(0x0366fde4, (&construct0<36u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x1030271cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x41a00000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x3f800000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 28, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 29, 0x00000000u}>));
BOTW_EXPORT(0x03670ef0, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x10263910u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x103029ccu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x103029d0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x10302a38u}>));
BOTW_EXPORT(0x03683084,
            (&construct0<24u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x49742400u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x49742400u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x3f800000u},
                         CtorExtraStep{CtorExtraOp::StoreU16, 20, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU8, 22, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU8, 23, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::Call1Const, 0, 0x03683018u, 0x00000000u}>));
BOTW_EXPORT(0x03688e4c, (&construct0<1120u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x0368313cu},
                                     CtorExtraStep{CtorExtraOp::Call3Const, 96, 0x0420cbd8u,
                                                   0x00000019u, 0x00000018u, 0x03688dfcull}>));
BOTW_EXPORT(0x0369434c, (&construct0<24u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 8, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u}>));
BOTW_EXPORT(0x036959fc, (&construct0<24u, CtorExtraStep{CtorExtraOp::StoreSelfPtr, 4, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 0, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(0x0369f0ac, (&construct0<40u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x0369fff8u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 28, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 36, 0x00000affu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x10304664u}>));
BOTW_EXPORT(0x0369f540, (&construct0<148u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 144, 0x00000000u}>));
BOTW_EXPORT(0x036c1a64,
            (&construct0<14900u, CtorExtraStep{CtorExtraOp::Call3Const, 304, 0x0420cbd8u,
                                               0x00000013u, 0x00000300u, 0x036cf564ull}>));
BOTW_EXPORT(0x036ddfe4, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreSelfPtr, 0, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 4, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0xffffffffu}>));
BOTW_EXPORT(0x036de054, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreSelfPtr, 0, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 4, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0xffffffffu}>));
BOTW_EXPORT(0x036de424, (&construct0<40u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 12, 8u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 8, 8u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::Call0, 24, 0x03987f08u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x000002b0u}>));
BOTW_EXPORT(0x036efcc8, (&construct0<384u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03a82f34u}>));
BOTW_EXPORT(0x036efd10, (&construct0<12u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x10263910u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x037026c4, (&construct0<268u, CtorExtraStep{CtorExtraOp::StoreU32, 264, 0x1030a7f8u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000003u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 40, 0x3f800000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x3f800000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x3e23d70au},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x3df5c28fu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 48, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 44, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 60, 0x3d4ccccdu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 52, 0x3dcccccdu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 64, 0x3d4ccccdu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 56, 0x00000000u}>));
BOTW_EXPORT(0x037048f0, (&construct0<44u, CtorExtraStep{CtorExtraOp::StoreU32, 40, 0x1030a984u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000861u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x41a00000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x41a00000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x00000000u}>));
BOTW_EXPORT(0x03707be8, (&construct0<32u, CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x1030aaa8u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x0000000bu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x3f19999au}>));
BOTW_EXPORT(0x0370b660, (&construct0<60u, CtorExtraStep{CtorExtraOp::StoreU8, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::Call0, 16, 0x03a4d9f4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 40, 0x1030acb4u},
                                     CtorExtraStep{CtorExtraOp::Call0, 44, 0x03a4d518u}>));
BOTW_EXPORT(0x0370bfd4, (&construct0<12u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 10, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 9, 0x00000000u}>));
BOTW_EXPORT(0x03713cac, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x10263910u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x03717c08, (&construct0<52u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::Call0, 4, 0x0370be20u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 40, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 50, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 49, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 48, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 44, 0x00000000u}>));
BOTW_EXPORT(0x0378dfe8,
            (&construct0<147536u, CtorExtraStep{CtorExtraOp::Call0, 16, 0x030bb49cu},
                         CtorExtraStep{CtorExtraOp::StoreU32, 76, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::Call1Const, 80, 0x04211384u, 0x00024000u},
                         CtorExtraStep{CtorExtraOp::Call3Const, 80, 0x0420cbd8u, 0x00000800u,
                                       0x00000048u, 0x0378d794ull}>));
BOTW_EXPORT(0x03790c74, (&construct0<12u, CtorExtraStep{CtorExtraOp::StoreSelfPtr, 0, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 4, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(0x03791d6c, (&construct2<20u, CtorExtraStep{CtorExtraOp::StoreArgU32, 8, 1u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreArgU8, 16, 2u},
                                     CtorExtraStep{CtorExtraOp::StoreArgU8, 17, 2u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 19, 0x00000003u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 18, 0x00000003u}>));
BOTW_EXPORT(0x037b4fe0, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x10263910u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x037b7cf0, (&construct1<32u, CtorExtraStep{CtorExtraOp::CallArg, 0, 0x030e9980u, 1u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x1031b5d0u},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 22, 0x0000ffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 20, 0x0000ffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 18, 0x0000ffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 16, 0x0000ffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u}>));
BOTW_EXPORT(0x037caf20, (&construct0<12u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x037cbe2c, (&construct0<164u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x7f7fffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 36, 0xff7fffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x7f7fffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 40, 0xff7fffffu},
                                     CtorExtraStep{CtorExtraOp::Call0, 44, 0x030bc318u}>));
BOTW_EXPORT(0x037d2464, (&construct0<16u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x0308f754u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x1031cd18u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x3f800000u}>));
BOTW_EXPORT(0x037d3774, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 4, 0x00000001u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x1031d06cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x1031d084u}>));
BOTW_EXPORT(0x037d3c28, (&construct0<24u, CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x1031d20cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x037d7818, (&construct1<128u, CtorExtraStep{CtorExtraOp::CallArg, 0, 0x037d7f88u, 1u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 116, 0x00000001u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 112, 0x1031d924u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 124, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 120, 0x00000000u}>));
BOTW_EXPORT(0x037d96d0, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreSelfPtr, 0, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 4, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0xffffffffu}>));
BOTW_EXPORT(0x037d9990, (&construct0<120u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x030cb670u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x1031e048u}>));
BOTW_EXPORT(0x037e591c, (&construct0<32u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x030b70fcu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x1031eeb8u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x1031ef28u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(0x037e5ec0, (&construct0<48u, CtorExtraStep{CtorExtraOp::StoreU32, 44, 0x1031f334u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 0, 0x00000001u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::Call0, 12, 0x036293f8u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 40, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x00000000u}>));
BOTW_EXPORT(0x037fc9a0, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreSelfPtr, 0, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 4, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0xffffffffu}>));
BOTW_EXPORT(0x0382e36c, (&construct0<52u, CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 40, 0xbf800000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 46, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 45, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 44, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 48, 0x00000000u}>));
BOTW_EXPORT(0x0383325c, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x10263910u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x0385bfac,
            (&construct0<2856u, CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU8, 20, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::Call1Const, 40, 0x04211384u, 0x00000b00u}>));
BOTW_EXPORT(0x0385f77c, (&construct0<20u, CtorExtraStep{CtorExtraOp::StoreU16, 2, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x10263910u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x10263a00u}>));
BOTW_EXPORT(0x0385f8ac, (&construct0<28u, CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x10328288u},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 12, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 14, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x103282a8u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 21, 0x00000000u}>));
BOTW_EXPORT(0x03870870, (&construct0<8u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x1032a8c4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x0389ff78, (&construct0<12u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 8, 0x00000000u}>));
BOTW_EXPORT(0x038a22cc, (&construct0<576u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x1032ff48u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000006u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::Call0, 20, 0x03abd324u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 512, 0x00000003u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 508, 0x00000003u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 520, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 516, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 564, 0x43480000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 548, 0x3f800000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 544, 0x3e19999au},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 560, 0x3f800000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 528, 0x00000001u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 536, 0x3fc00000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 552, 0x3a83126fu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 568, 0x3fc00000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 540, 0x3fc00000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 556, 0x3ecccccdu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 532, 0x40800000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 524, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 572, 0x3f333333u}>));
BOTW_EXPORT(0x038a5080, (&construct0<188u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03a7e38cu},
                                     CtorExtraStep{CtorExtraOp::Call0, 160, 0x03a4d9f4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 184, 0x1032fce4u}>));
BOTW_EXPORT(0x038a8138, (&construct0<20u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x10330514u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 13, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x3dcccccdu}>));
BOTW_EXPORT(0x038ad2c4,
            (&construct0<688u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03a7e38cu},
                         CtorExtraStep{CtorExtraOp::Call0, 160, 0x03a82f34u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 540, 0xffffffffu},
                         CtorExtraStep{CtorExtraOp::Call0, 544, 0x038ea9ecu},
                         CtorExtraStep{CtorExtraOp::Call1Const, 644, 0x04211384u, 0x0000000cu},
                         CtorExtraStep{CtorExtraOp::StoreU32, 652, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU8, 660, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 664, 0xffffffffu},
                         CtorExtraStep{CtorExtraOp::StoreU32, 668, 0x103308acu},
                         CtorExtraStep{CtorExtraOp::StoreU32, 672, 0x10263910u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 676, 0xffffffffu},
                         CtorExtraStep{CtorExtraOp::StoreU32, 680, 0x103308acu},
                         CtorExtraStep{CtorExtraOp::StoreU32, 684, 0x10263910u}>));
BOTW_EXPORT(0x038ad3e0, (&construct0<12u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x038b04d0, (&construct0<508u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x103311e0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::Call0, 16, 0x03abd324u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 504, 0x00000000u}>));
BOTW_EXPORT(0x038b3000, (&construct0<508u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x103312e0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000002u},
                                     CtorExtraStep{CtorExtraOp::Call0, 12, 0x03abd324u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 500, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 504, 0x00000000u}>));
BOTW_EXPORT(0x038b5b28, (&construct0<76u, CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x10331ae8u},
                                     CtorExtraStep{CtorExtraOp::Call0, 0, 0x030bb49cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 60, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 64, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 70, 0x0000ffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 68, 0x0000ffffu}>));
BOTW_EXPORT(0x038bf14c, (&construct0<40u, CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x10331fdcu},
                                     CtorExtraStep{CtorExtraOp::Call0, 0, 0x03b24e98u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 32, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 33, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 2, 0x0000ffffu}>));
BOTW_EXPORT(0x038bf378, (&construct0<12u, CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x10332014u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x038cb2b8, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x10263910u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x038d56b0, (&construct0<40u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 8, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 28, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x10332ff0u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 32, 0x00000001u}>));
BOTW_EXPORT(0x038dffbc, (&construct1<20u, CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x10334370u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreArgU32, 12, 1u}>));
BOTW_EXPORT(0x038e4638,
            (&construct0<100u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::Call1Const, 4, 0x04211384u, 0x00000008u},
                         CtorExtraStep{CtorExtraOp::StoreU8, 13, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU8, 14, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 28, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU16, 16, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU16, 18, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU8, 12, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::Call2Const, 40, 0x030bb588u, 0x00000000u,
                                       0x00000002u}>));
BOTW_EXPORT(0x038e6df8, (&construct0<36u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x037e591cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x103345ccu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x1033463cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x00000000u}>));
BOTW_EXPORT(0x038e9fe0, (&construct0<68u, CtorExtraStep{CtorExtraOp::StoreU32, 64, 0x10334b78u},
                                     CtorExtraStep{CtorExtraOp::Call0, 0, 0x037e5ec0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 52, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 48, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 60, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 56, 0x00000000u}>));
BOTW_EXPORT(0x038ef710, (&construct0<24u, CtorExtraStep{CtorExtraOp::StoreSelfPtr, 4, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreSelfPtr, 0, 0u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(0x038ef9e0, (&construct0<884u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x10335588u},
                                     CtorExtraStep{CtorExtraOp::Call3Const, 4, 0x0420cbd8u,
                                                   0x00000006u, 0x00000084u, 0x038ef960ull},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 796, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::Call0, 800, 0x030bb49cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 860, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 864, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 868, 0x41a00000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 872, 0x42f00000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 880, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 876, 0x00000000u}>));
BOTW_EXPORT(0x038f0c5c, (&construct0<40u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x103359dcu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x103359f4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 28, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x10335718u},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 30, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x10335730u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x00000000u}>));
BOTW_EXPORT(0x03905d6c, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x103372c0u},
                                     CtorExtraStep{CtorExtraOp::Call0, 4, 0x03ba9bc4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x10337328u}>));
BOTW_EXPORT(0x03905e0c, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x103372c0u},
                                     CtorExtraStep{CtorExtraOp::Call0, 4, 0x03ba9bc4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x10337390u}>));
BOTW_EXPORT(0x03905eac, (&construct0<16u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x103372c0u},
                                     CtorExtraStep{CtorExtraOp::Call0, 4, 0x03ba9bc4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x103373f8u}>));
BOTW_EXPORT(0x03923b70, (&construct0<20u, CtorExtraStep{CtorExtraOp::StoreU16, 2, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 6, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 12, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 13, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU16, 16, 0x00000000u}>));
BOTW_EXPORT(0x03926314, (&construct0<312u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x039298f4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 40, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x00000010u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x10339690u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 48, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 44, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 56, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 52, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 60, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::Call0, 192, 0x0370b660u},
                                     CtorExtraStep{CtorExtraOp::Call0, 252, 0x0370b660u}>));
BOTW_EXPORT(0x03927098, (&construct0<44u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x03928090u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x10339848u}>));
BOTW_EXPORT(0x03928090, (&construct0<44u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x039298f4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 40, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x1033994cu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x00000000u}>));
BOTW_EXPORT(0x03928f44, (&construct0<44u, CtorExtraStep{CtorExtraOp::Call0, 0, 0x039298f4u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 40, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x10339a10u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x00000000u}>));
BOTW_EXPORT(0x03932d08, (&construct0<68u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x1033b104u},
                                     CtorExtraStep{CtorExtraOp::Call0, 20, 0x037e5ec0u}>));
BOTW_EXPORT(0x03945040, (&construct0<32u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x3f800000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 28, 0xbf800000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x03948520, (&construct0<28u, CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x1033fb80u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU8, 20, 0x00000001u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x03949bfc, (&construct0<20u, CtorExtraStep{CtorExtraOp::StoreU32, 4, 0x10263910u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x1033fb90u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0x1033fbccu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x03949c84,
            (&construct0<24144u, CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                         CtorExtraStep{CtorExtraOp::StoreU32, 24140, 0x1033fbbcu},
                         CtorExtraStep{CtorExtraOp::Call0, 4, 0x030df404u},
                         CtorExtraStep{CtorExtraOp::Call1Const, 136, 0x04211384u, 0x00005dc0u},
                         CtorExtraStep{CtorExtraOp::Call3Const, 136, 0x0420cbd8u, 0x000004b0u,
                                       0x00000014u, 0x03949bfcull},
                         CtorExtraStep{CtorExtraOp::StoreU32, 24136, 0x00000000u}>));
BOTW_EXPORT(0x03973080, (&construct0<212u, CtorExtraStep{CtorExtraOp::StoreU16, 4, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 12, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 8, 0xffffffffu},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 16, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::Call3Const, 20, 0x0420cbd8u,
                                                   0x00000020u, 0x00000004u, 0x03973a6cull},
                                     CtorExtraStep{CtorExtraOp::Call3Const, 148, 0x0420cbd8u,
                                                   0x0000000fu, 0x00000004u, 0x03973a6cull},
                                     CtorExtraStep{CtorExtraOp::StoreU32, 208, 0x00000000u}>));
BOTW_EXPORT(0x03975ea0, (&construct0<32u, CtorExtraStep{CtorExtraOp::StoreU8, 0, 0x00000000u},
                                     CtorExtraStep{CtorExtraOp::Call0, 8, 0x039e3fe8u}>));
BOTW_EXPORT(0x03180024, (&makeHeap2<84u, 4u, CtorExtraStep{CtorExtraOp::StoreU32, 56, 0x1028b658u},
                                    CtorExtraStep{CtorExtraOp::Call0, 0, 0x031780dcu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreArgU32, 28, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 40, 0xffffffffu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 48, 0x3f800000u},
                                    CtorExtraStep{CtorExtraOp::StoreU8, 52, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 44, 0xffffffffu},
                                    CtorExtraStep{CtorExtraOp::StoreU8, 53, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 56, 0x1028b590u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 64, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 80, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 60, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 76, 0x00000000u}>));
BOTW_EXPORT(0x03180240, (&makeHeap2<64u, 4u, CtorExtraStep{CtorExtraOp::StoreU32, 56, 0x1028b658u},
                                    CtorExtraStep{CtorExtraOp::Call0, 0, 0x031780dcu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 24, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 20, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 36, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreArgU32, 28, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 40, 0xffffffffu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 48, 0x3f800000u},
                                    CtorExtraStep{CtorExtraOp::StoreU8, 52, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 44, 0xffffffffu},
                                    CtorExtraStep{CtorExtraOp::StoreU8, 53, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 56, 0x1028b980u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 60, 0x00000000u}>));
BOTW_EXPORT(0x035dc818, (&makeHeap2<108u, 4u, CtorExtraStep{CtorExtraOp::StoreArgU32, 4, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee468u},
                                    CtorExtraStep{CtorExtraOp::Call0, 8, 0x03ad4ed0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x102eda58u},
                                    CtorExtraStep{CtorExtraOp::Call0, 36, 0x03ad417cu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x102eda10u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee4b0u},
                                    CtorExtraStep{CtorExtraOp::Call0, 76, 0x03acfe58u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 84, 0x102ed8f0u},
                                    CtorExtraStep{CtorExtraOp::Call0, 92, 0x03acfe58u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 100, 0x102ed860u}>));
BOTW_EXPORT(0x035dc92c, (&makeHeap2<76u, 4u, CtorExtraStep{CtorExtraOp::StoreArgU32, 4, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee468u},
                                    CtorExtraStep{CtorExtraOp::Call0, 8, 0x03ad4ed0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x102eda58u},
                                    CtorExtraStep{CtorExtraOp::Call0, 36, 0x03ad417cu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x102eda10u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee4f8u}>));
BOTW_EXPORT(0x035dd418, (&makeHeap2<176u, 4u, CtorExtraStep{CtorExtraOp::StoreArgU32, 4, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee468u},
                                    CtorExtraStep{CtorExtraOp::Call0, 8, 0x03ad4ed0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x102eda58u},
                                    CtorExtraStep{CtorExtraOp::Call0, 36, 0x03ad417cu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x102eda10u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee768u},
                                    CtorExtraStep{CtorExtraOp::Call0, 76, 0x035e0dc8u},
                                    CtorExtraStep{CtorExtraOp::Call0, 160, 0x03acfe58u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 168, 0x102ed8f0u}>));
BOTW_EXPORT(0x035dd508, (&makeHeap2<76u, 4u, CtorExtraStep{CtorExtraOp::StoreArgU32, 4, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee468u},
                                    CtorExtraStep{CtorExtraOp::Call0, 8, 0x03ad4ed0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x102eda58u},
                                    CtorExtraStep{CtorExtraOp::Call0, 36, 0x03ad417cu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x102eda10u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee7b0u}>));
BOTW_EXPORT(0x035dd5bc, (&makeHeap2<76u, 4u, CtorExtraStep{CtorExtraOp::StoreArgU32, 4, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee468u},
                                    CtorExtraStep{CtorExtraOp::Call0, 8, 0x03ad4ed0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x102eda58u},
                                    CtorExtraStep{CtorExtraOp::Call0, 36, 0x03ad417cu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x102eda10u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee7f8u}>));
BOTW_EXPORT(0x035dd670, (&makeHeap2<76u, 4u, CtorExtraStep{CtorExtraOp::StoreArgU32, 4, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee468u},
                                    CtorExtraStep{CtorExtraOp::Call0, 8, 0x03ad4ed0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x102eda58u},
                                    CtorExtraStep{CtorExtraOp::Call0, 36, 0x03ad417cu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x102eda10u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee840u}>));
BOTW_EXPORT(0x035dd724, (&makeHeap2<76u, 4u, CtorExtraStep{CtorExtraOp::StoreArgU32, 4, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee468u},
                                    CtorExtraStep{CtorExtraOp::Call0, 8, 0x03ad4ed0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x102eda58u},
                                    CtorExtraStep{CtorExtraOp::Call0, 36, 0x03ad417cu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x102eda10u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee888u}>));
BOTW_EXPORT(0x035dd7d8, (&makeHeap2<76u, 4u, CtorExtraStep{CtorExtraOp::StoreArgU32, 4, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee468u},
                                    CtorExtraStep{CtorExtraOp::Call0, 8, 0x03ad4ed0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x102eda58u},
                                    CtorExtraStep{CtorExtraOp::Call0, 36, 0x03ad417cu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x102eda10u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee8d0u}>));
BOTW_EXPORT(0x035dd88c, (&makeHeap2<76u, 4u, CtorExtraStep{CtorExtraOp::StoreArgU32, 4, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee468u},
                                    CtorExtraStep{CtorExtraOp::Call0, 8, 0x03ad4ed0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x102eda58u},
                                    CtorExtraStep{CtorExtraOp::Call0, 36, 0x03ad417cu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x102eda10u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee918u}>));
BOTW_EXPORT(0x035dd940, (&makeHeap2<76u, 4u, CtorExtraStep{CtorExtraOp::StoreArgU32, 4, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee468u},
                                    CtorExtraStep{CtorExtraOp::Call0, 8, 0x03ad4ed0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x102eda58u},
                                    CtorExtraStep{CtorExtraOp::Call0, 36, 0x03ad417cu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x102eda10u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee960u}>));
BOTW_EXPORT(0x035dd9f4, (&makeHeap2<76u, 4u, CtorExtraStep{CtorExtraOp::StoreArgU32, 4, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee468u},
                                    CtorExtraStep{CtorExtraOp::Call0, 8, 0x03ad4ed0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x102eda58u},
                                    CtorExtraStep{CtorExtraOp::Call0, 36, 0x03ad417cu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x102eda10u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee9a8u}>));
BOTW_EXPORT(0x035ddaa8, (&makeHeap2<76u, 4u, CtorExtraStep{CtorExtraOp::StoreArgU32, 4, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee468u},
                                    CtorExtraStep{CtorExtraOp::Call0, 8, 0x03ad4ed0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x102eda58u},
                                    CtorExtraStep{CtorExtraOp::Call0, 36, 0x03ad417cu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x102eda10u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee9f0u}>));
BOTW_EXPORT(0x035ddb5c, (&makeHeap2<76u, 4u, CtorExtraStep{CtorExtraOp::StoreArgU32, 4, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee468u},
                                    CtorExtraStep{CtorExtraOp::Call0, 8, 0x03ad4ed0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x102eda58u},
                                    CtorExtraStep{CtorExtraOp::Call0, 36, 0x03ad417cu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x102eda10u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102eea38u}>));
BOTW_EXPORT(0x035ddc10, (&makeHeap2<76u, 4u, CtorExtraStep{CtorExtraOp::StoreArgU32, 4, 0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 0, 0x00000000u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102ee468u},
                                    CtorExtraStep{CtorExtraOp::Call0, 8, 0x03ad4ed0u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 32, 0x102eda58u},
                                    CtorExtraStep{CtorExtraOp::Call0, 36, 0x03ad417cu},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 68, 0x102eda10u},
                                    CtorExtraStep{CtorExtraOp::StoreU32, 72, 0x102eea80u}>));

} // namespace ksys

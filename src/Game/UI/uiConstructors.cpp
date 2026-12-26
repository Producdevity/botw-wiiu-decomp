// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace uking::ui {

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

BOTW_EXPORT(0x02022210, (&construct0<16u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x0202e8a8, (&construct0<16u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x0203bbc4, (&construct0<16u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x029f4e60, (&construct0<16u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x02a02410, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x02aa9b78, (&construct1<16u, CtorStep{CtorOp::CallArg, 0, 0x0379468cu, 1u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x101a19dcu}>));
BOTW_EXPORT(0x02af1f1c, (&construct0<76u, CtorStep{CtorOp::StoreU32, 24, 0x00000000u}>));
BOTW_EXPORT(0x02af34e4, (&construct0<12u, CtorStep{CtorOp::StoreU32, 8, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263a00u}>));
BOTW_EXPORT(0x02af379c, (&construct0<192u, CtorStep{CtorOp::Call3Const, 0, 0x0420cbd8u, 0x00000010u,
                                                    0x0000000cu, 0x02af34e4ull}>));
BOTW_EXPORT(
    0x02af9174,
    (&construct1<
        76u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreArgU32, 8, 1u},
        CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x1027fd34u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU8, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 64, 0x00000000u}, CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 68, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 56, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x101a9828u},
        CtorStep{CtorOp::StoreU32, 28, 0x101a9868u}, CtorStep{CtorOp::StoreU32, 60, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 52, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 48, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 44, 0x00000000u}, CtorStep{CtorOp::StoreU8, 72, 0x00000000u}>));
BOTW_EXPORT(0x02afbd18, (&construct0<20u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x101a9b68u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 12, 0x00000000u}>));
BOTW_EXPORT(
    0x02b06db0,
    (&construct1<
        2132u, CtorStep{CtorOp::CallArg, 0, 0x020078f0u, 1u},
        CtorStep{CtorOp::StoreU8, 2104, 0x00000000u}, CtorStep{CtorOp::StoreU32, 2112, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 232, 0x101aa470u}, CtorStep{CtorOp::StoreU32, 2124, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 2108, 0x00000000u}, CtorStep{CtorOp::StoreU32, 240, 0x101aaa08u},
        CtorStep{CtorOp::StoreU32, 236, 0x101aaa20u}, CtorStep{CtorOp::StoreU32, 2116, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 2105, 0x00000001u}, CtorStep{CtorOp::StoreU32, 0, 0x101aa9f8u},
        CtorStep{CtorOp::StoreU32, 2120, 0x00000000u}, CtorStep{CtorOp::StoreU8, 2128, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 268, 0x0000000du}>));
BOTW_EXPORT(0x02b0ff34, (&construct0<16u, CtorStep{CtorOp::Call0, 0, 0x0378dca0u}>));
BOTW_EXPORT(
    0x02b15130,
    (&construct1<
        40u, CtorStep{CtorOp::StoreArgU32, 0, 1u}, CtorStep{CtorOp::StoreU32, 36, 0x101ab760u},
        CtorStep{CtorOp::StoreU32, 28, 0x3f800000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0xbf800000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 8, 0x3f060a92u},
        CtorStep{CtorOp::StoreU32, 12, 0x41200000u}, CtorStep{CtorOp::StoreU8, 32, 0x00000000u}>));
BOTW_EXPORT(0x02b270bc, (&construct0<372u, CtorStep{CtorOp::Call0, 0, 0x031e004cu},
                                     CtorStep{CtorOp::StoreU32, 368, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 364, 0x00000000u}>));
BOTW_EXPORT(
    0x02b2c74c,
    (&construct1<
        32u, CtorStep{CtorOp::Call3Const, 0, 0x0420cbd8u, 0x00000002u, 0x00000008u, 0x02b2d344ull},
        CtorStep{CtorOp::StoreU32, 20, 0x10263910u}, CtorStep{CtorOp::StoreU32, 16, 0x10263a00u},
        CtorStep{CtorOp::StoreArgU32, 24, 1u}, CtorStep{CtorOp::StoreU8, 28, 0x00000000u}>));
BOTW_EXPORT(0x02b30bc8, (&construct0<64u, CtorStep{CtorOp::Call0, 0, 0x039886b4u},
                                     CtorStep{CtorOp::Call0, 32, 0x039886b4u}>));
BOTW_EXPORT(
    0x02b30cf0,
    (&construct0<
        24u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u}, CtorStep{CtorOp::StoreU32, 0, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x02b322f4, (&construct0<16u, CtorStep{CtorOp::StoreU32, 0, 0x101acd28u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU16, 12, 0x00000000u}>));
BOTW_EXPORT(
    0x02b33fc4,
    (&construct0<
        52u, CtorStep{CtorOp::StoreU32, 32, 0x101acf80u}, CtorStep{CtorOp::Call0, 0, 0x0378dca0u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 12, 0xffffffffu},
        CtorStep{CtorOp::StoreU8, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x101acfa8u},
        CtorStep{CtorOp::Call0, 36, 0x02b38f28u}>));
BOTW_EXPORT(
    0x02b37314,
    (&construct0<
        52u, CtorStep{CtorOp::StoreU32, 32, 0x101ad620u}, CtorStep{CtorOp::Call0, 0, 0x0378dca0u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 12, 0xffffffffu},
        CtorStep{CtorOp::StoreU8, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x101ad648u},
        CtorStep{CtorOp::Call0, 36, 0x02b39504u}>));
BOTW_EXPORT(
    0x02b4624c,
    (&construct0<
        528u, CtorStep{CtorOp::Call0, 0, 0x02b4c380u}, CtorStep{CtorOp::StoreU32, 344, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 340, 0x00000000u}, CtorStep{CtorOp::StoreU32, 336, 0x101ae7d0u},
        CtorStep{CtorOp::Call3Const, 348, 0x0420cbd8u, 0x00000009u, 0x00000014u, 0x02b46cb8ull}>));
BOTW_EXPORT(0x02b4ea3c, (&construct0<20u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::Call0, 4, 0x0378dca0u},
                                     CtorStep{CtorOp::StoreU8, 16, 0x00000000u},
                                     CtorStep{CtorOp::Call0, 4, 0x0378da14u}>));
BOTW_EXPORT(0x02b55b40, (&construct0<16u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x02b5a4a8, (&construct0<44u, CtorStep{CtorOp::StoreU8, 24, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 28, 0x00000000u}>));
BOTW_EXPORT(
    0x02b5b700,
    (&construct0<
        96u, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x101af950u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x101af980u},
        CtorStep{CtorOp::StoreU32, 16, 0x10263a00u}, CtorStep{CtorOp::StoreU32, 20, 0x10263910u},
        CtorStep{CtorOp::Call0, 24, 0x039886b4u}, CtorStep{CtorOp::StoreU32, 56, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 60, 0x10263910u}, CtorStep{CtorOp::Call0, 64, 0x039886b4u}>));
BOTW_EXPORT(0x02b614e0, (&construct0<8u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 5, 0x00000000u}>));
BOTW_EXPORT(0x02b619b8, (&construct0<16u, CtorStep{CtorOp::Call0, 0, 0x02b614e0u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x3f800000u}>));
BOTW_EXPORT(
    0x02b61c18,
    (&construct0<
        32u, CtorStep{CtorOp::StoreU32, 28, 0x101afce0u}, CtorStep{CtorOp::StoreSelfPtr, 4, 0u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreSelfPtr, 0, 0u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u}>));
BOTW_EXPORT(
    0x02b7d5b8,
    (&construct0<
        28u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x3f800000u},
        CtorStep{CtorOp::StoreU32, 8, 0x3f800000u}, CtorStep{CtorOp::StoreU32, 12, 0x41a00000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}>));
BOTW_EXPORT(0x02ba1d14, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x02bb5f9c, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x02bca82c, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x02bca88c, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x02bef798, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x02bfdb64, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x02bfdbc4, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x02bffb2c, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x02bffb8c, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x02c0e7b0, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x02c0e810, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x02d795b0, (&construct0<16u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x02dccff4, (&construct2<20u, CtorStep{CtorOp::StoreArgU32, 0, 2u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x101ec850u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(0x02de1ff0, (&construct0<12u, CtorStep{CtorOp::StoreU32, 8, 0x101ee258u},
                                     CtorStep{CtorOp::StoreU8, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x02de224c, (&construct0<12u, CtorStep{CtorOp::StoreU32, 8, 0x101ee278u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(
    0x02de22d8,
    (&construct0<
        596u, CtorStep{CtorOp::StoreU32, 0, 0x101ee33cu},
        CtorStep{CtorOp::StoreU8, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::Call0, 36, 0x030be71cu}, CtorStep{CtorOp::StoreU32, 340, 0x101e9208u},
        CtorStep{CtorOp::StoreU32, 356, 0x101e9240u},
        CtorStep{CtorOp::CallSelfOff, 536, 0x037d6d5cu, 0u},
        CtorStep{CtorOp::Call0, 580, 0x02db0318u}, CtorStep{CtorOp::Call0, 588, 0x02db07c8u}>));
BOTW_EXPORT(
    0x02de4644,
    (&construct0<
        668u, CtorStep{CtorOp::Call0, 0, 0x02e38674u}, CtorStep{CtorOp::StoreU32, 592, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 584, 0x101ee620u}, CtorStep{CtorOp::StoreU32, 588, 0x101ee648u},
        CtorStep{CtorOp::StoreU32, 596, 0x00000000u}, CtorStep{CtorOp::StoreU32, 636, 0x101ee554u},
        CtorStep{CtorOp::StoreU32, 600, 0x00000000u},
        CtorStep{CtorOp::Call1Const, 604, 0x04211384u, 0x00000020u},
        CtorStep{CtorOp::StoreU32, 640, 0x00000000u}, CtorStep{CtorOp::StoreU32, 636, 0x101ee564u},
        CtorStep{CtorOp::StoreU32, 644, 0x00000000u}, CtorStep{CtorOp::StoreU32, 648, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 652, 0x00000000u}, CtorStep{CtorOp::StoreU32, 660, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 656, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 664, 0x00000000u}>));
BOTW_EXPORT(0x02de59fc, (&construct0<12u, CtorStep{CtorOp::StoreU32, 8, 0x101ee668u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(
    0x02de5b48,
    (&construct0<
        36u, CtorStep{CtorOp::StoreU32, 32, 0x101ee698u}, CtorStep{CtorOp::StoreSelfPtr, 16, 16u},
        CtorStep{CtorOp::StoreSelfPtr, 20, 16u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 28, 0x00000240u}>));
BOTW_EXPORT(0x02e25820, (&construct0<80u, CtorStep{CtorOp::StoreU8, 16, 0x00000001u},
                                     CtorStep{CtorOp::StoreU8, 17, 0x00000001u},
                                     CtorStep{CtorOp::Call0, 20, 0x030bb49cu}>));
BOTW_EXPORT(0x02e28f7c, (&construct0<16u, CtorStep{CtorOp::StoreU32, 0, 0xffffffffu},
                                     CtorStep{CtorOp::Call0, 4, 0x0378dca0u}>));
BOTW_EXPORT(0x02e2b774, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x02e49d0c, (&construct0<48u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 40, 0x10215030u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::Call1Const, 8, 0x04211384u, 0x00000020u},
                                     CtorStep{CtorOp::StoreU32, 44, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 40, 0x10215040u}>));
BOTW_EXPORT(0x02e531a8, (&construct0<20u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x02e557d0, (&construct1<12u, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::CallArg, 0, 0x02e55664u, 1u}>));
BOTW_EXPORT(0x02e56430, (&construct0<20u, CtorStep{CtorOp::Call0, 0, 0x0378dca0u},
                                     CtorStep{CtorOp::StoreU32, 12, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 16, 0x00000000u}>));
BOTW_EXPORT(0x02e57b00, (&construct0<24u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::Call1Const, 4, 0x04211384u, 0x00000014u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(0x02e5f0bc, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(
    0x02e68818,
    (&construct0<
        28u, CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x10216c58u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 20, 0x00000001u}>));
BOTW_EXPORT(0x02e6a93c, (&construct1<168u, CtorStep{CtorOp::CallArg, 0, 0x02f07670u, 1u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x10217084u}>));
BOTW_EXPORT(
    0x02e6bb5c,
    (&construct1<
        44u, CtorStep{CtorOp::StoreArgU32, 0, 1u}, CtorStep{CtorOp::StoreU32, 40, 0x10217484u},
        CtorStep{CtorOp::Call3Const, 4, 0x0420cbd8u, 0x00000002u, 0x00000010u, 0x02e6be40ull},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}>));
BOTW_EXPORT(0x02e716b4, (&construct0<460u, CtorStep{CtorOp::Call0, 0, 0x02e73d2cu},
                                     CtorStep{CtorOp::StoreU32, 44, 0x102179a0u},
                                     CtorStep{CtorOp::Call0, 48, 0x02f27760u},
                                     CtorStep{CtorOp::Call0, 132, 0x0305d6b0u},
                                     CtorStep{CtorOp::StoreU8, 456, 0x00000000u}>));
BOTW_EXPORT(
    0x02e74a54,
    (&construct0<
        40u, CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x102180d8u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u}>));
BOTW_EXPORT(0x02e88de8, (&construct0<720u, CtorStep{CtorOp::Call3Const, 0, 0x0420cbd8u, 0x0000000au,
                                                    0x00000048u, 0x02e866dcull}>));
BOTW_EXPORT(0x02e88fd4, (&construct0<28u, CtorStep{CtorOp::StoreU32, 0, 0x10218768u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(
    0x02e8968c,
    (&construct0<
        96u, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 0, 0x10218820u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU16, 36, 0x00000000u}, CtorStep{CtorOp::StoreU8, 38, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x0000000du}, CtorStep{CtorOp::StoreU32, 44, 0x00000007u},
        CtorStep{CtorOp::StoreU8, 54, 0x00000000u}, CtorStep{CtorOp::StoreU32, 56, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 76, 0x00000000u}, CtorStep{CtorOp::StoreU8, 53, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 68, 0x00000000u}, CtorStep{CtorOp::StoreU32, 60, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 48, 0x00000000u}, CtorStep{CtorOp::StoreU8, 52, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 72, 0x00000000u}, CtorStep{CtorOp::StoreU32, 64, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 77, 0x00000000u}, CtorStep{CtorOp::StoreU8, 78, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 79, 0x00000000u}, CtorStep{CtorOp::StoreU32, 88, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 81, 0x00000000u}, CtorStep{CtorOp::StoreU32, 84, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 80, 0x00000000u}, CtorStep{CtorOp::StoreU16, 92, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 95, 0x00000000u}, CtorStep{CtorOp::StoreU8, 94, 0x00000000u}>));
BOTW_EXPORT(
    0x02e8bd48,
    (&construct0<
        328u, CtorStep{CtorOp::StoreU32, 0, 0x10218850u},
        CtorStep{CtorOp::StoreU8, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 21, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::Call0, 40, 0x037dda70u}, CtorStep{CtorOp::Call0, 88, 0x037dda70u},
        CtorStep{CtorOp::Call0, 136, 0x037dda70u}, CtorStep{CtorOp::StoreU32, 196, 0x00000000u},
        CtorStep{CtorOp::StoreU16, 192, 0x00000000u}, CtorStep{CtorOp::StoreU32, 184, 0x10218860u},
        CtorStep{CtorOp::StoreU16, 194, 0x00000000u}, CtorStep{CtorOp::StoreU32, 188, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 184, 0x10218878u},
        CtorStep{CtorOp::Call1Const, 200, 0x037d7890u, 0x00000002u},
        CtorStep{CtorOp::StoreSelfPtr, 188, 0u}, CtorStep{CtorOp::StoreU16, 194, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 196, 0x02e8cf8cu},
        CtorStep{CtorOp::StoreU16, 192, 0x00000000u}>));
BOTW_EXPORT(0x02e92bdc, (&construct0<76u, CtorStep{CtorOp::Call0, 0, 0x02e91174u},
                                     CtorStep{CtorOp::StoreU32, 72, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x1021a040u},
                                     CtorStep{CtorOp::StoreU32, 64, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 68, 0x00000000u}>));
BOTW_EXPORT(
    0x02e93408,
    (&construct0<
        100u, CtorStep{CtorOp::Call0, 0, 0x02e92bdcu}, CtorStep{CtorOp::StoreU32, 60, 0x1021a148u},
        CtorStep{CtorOp::StoreU32, 80, 0x10263910u}, CtorStep{CtorOp::StoreU32, 76, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 96, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 84, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 92, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 88, 0xffffffffu}>));
BOTW_EXPORT(
    0x02e93fa0,
    (&construct0<
        100u, CtorStep{CtorOp::Call0, 0, 0x02e92bdcu}, CtorStep{CtorOp::StoreU32, 60, 0x1021a250u},
        CtorStep{CtorOp::StoreU32, 80, 0x10263910u}, CtorStep{CtorOp::StoreU32, 76, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 96, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 84, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 92, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 88, 0xffffffffu}>));
BOTW_EXPORT(0x02e94b38, (&construct0<84u, CtorStep{CtorOp::Call0, 0, 0x02e92bdcu},
                                     CtorStep{CtorOp::StoreU8, 76, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x1021a358u},
                                     CtorStep{CtorOp::StoreU32, 80, 0xffffffffu}>));
BOTW_EXPORT(0x02e94ee0, (&construct0<88u, CtorStep{CtorOp::Call0, 0, 0x02e92bdcu},
                                     CtorStep{CtorOp::StoreU32, 60, 0x1021a460u},
                                     CtorStep{CtorOp::StoreU32, 80, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 76, 0x10263a00u},
                                     CtorStep{CtorOp::StoreU32, 84, 0xffffffffu}>));
BOTW_EXPORT(
    0x02e956a8,
    (&construct0<
        108u, CtorStep{CtorOp::Call0, 0, 0x02e92bdcu}, CtorStep{CtorOp::StoreU32, 60, 0x1021a568u},
        CtorStep{CtorOp::Call0, 76, 0x0378dca0u}, CtorStep{CtorOp::StoreU32, 92, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 88, 0x10263a00u}, CtorStep{CtorOp::StoreU32, 96, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 100, 0xffffffffu}, CtorStep{CtorOp::StoreU8, 105, 0x00000001u},
        CtorStep{CtorOp::StoreU8, 104, 0x00000000u}>));
BOTW_EXPORT(0x02e96e04, (&construct0<88u, CtorStep{CtorOp::Call0, 0, 0x02e92bdcu},
                                     CtorStep{CtorOp::StoreU32, 60, 0x1021a670u},
                                     CtorStep{CtorOp::StoreU32, 80, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 76, 0x10263a00u},
                                     CtorStep{CtorOp::StoreU32, 84, 0xffffffffu}>));
BOTW_EXPORT(0x02e975cc, (&construct0<68u, CtorStep{CtorOp::Call0, 0, 0x02e91174u},
                                     CtorStep{CtorOp::StoreU32, 64, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x1021a778u}>));
BOTW_EXPORT(0x02e97a4c, (&construct0<68u, CtorStep{CtorOp::Call0, 0, 0x02e91174u},
                                     CtorStep{CtorOp::StoreU8, 64, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x1021a870u}>));
BOTW_EXPORT(0x02e982a0, (&construct0<64u, CtorStep{CtorOp::Call0, 0, 0x02e91174u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x1021aa40u}>));
BOTW_EXPORT(0x02e98490, (&construct0<64u, CtorStep{CtorOp::Call0, 0, 0x02e91174u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x1021ab28u}>));
BOTW_EXPORT(0x02e987c0, (&construct0<72u, CtorStep{CtorOp::Call0, 0, 0x02e91174u},
                                     CtorStep{CtorOp::StoreU32, 64, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x1021ac10u},
                                     CtorStep{CtorOp::StoreU32, 68, 0xffffffffu}>));
BOTW_EXPORT(
    0x02e98cb0,
    (&construct0<
        80u, CtorStep{CtorOp::Call0, 0, 0x02e91174u}, CtorStep{CtorOp::StoreU32, 64, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 60, 0x1021ad00u}, CtorStep{CtorOp::StoreU32, 68, 0x00000012u},
        CtorStep{CtorOp::StoreU32, 76, 0x00000012u}, CtorStep{CtorOp::StoreU32, 72, 0xffffffffu}>));
BOTW_EXPORT(0x02e991a8, (&construct0<72u, CtorStep{CtorOp::Call0, 0, 0x02e91174u},
                                     CtorStep{CtorOp::StoreU32, 68, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x1021adf0u},
                                     CtorStep{CtorOp::StoreU32, 64, 0x00000000u}>));
BOTW_EXPORT(0x02e997cc, (&construct0<64u, CtorStep{CtorOp::Call0, 0, 0x02e91174u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x1021aee0u}>));
BOTW_EXPORT(0x02e999dc, (&construct0<72u, CtorStep{CtorOp::Call0, 0, 0x02e91174u},
                                     CtorStep{CtorOp::StoreU32, 68, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 60, 0x1021afc8u},
                                     CtorStep{CtorOp::StoreU32, 64, 0xffffffffu}>));
BOTW_EXPORT(
    0x02e9a2a8,
    (&construct0<
        108u, CtorStep{CtorOp::Call0, 0, 0x02e91174u}, CtorStep{CtorOp::StoreU32, 68, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 64, 0x00000000u}, CtorStep{CtorOp::StoreU32, 60, 0x1021b0b0u},
        CtorStep{CtorOp::Call0, 72, 0x0378dca0u}, CtorStep{CtorOp::StoreU8, 84, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 85, 0x00000000u}, CtorStep{CtorOp::StoreU32, 88, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 96, 0x00000000u}, CtorStep{CtorOp::StoreU32, 92, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 104, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 100, 0x00000000u}>));
BOTW_EXPORT(0x02e9bf78, (&construct0<64u, CtorStep{CtorOp::Call0, 0, 0x02e91174u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x1021b198u}>));
BOTW_EXPORT(0x02e9cd58, (&construct0<64u, CtorStep{CtorOp::Call0, 0, 0x02e91174u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x1021b368u}>));
BOTW_EXPORT(0x02e9ce74, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 8, 0x1021b450u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(
    0x02eca460,
    (&construct1<
        188u, CtorStep{CtorOp::CallArg, 0, 0x02f07670u, 1u},
        CtorStep{CtorOp::StoreU32, 168, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x1021c404u},
        CtorStep{CtorOp::StoreU32, 184, 0x00000000u}, CtorStep{CtorOp::StoreU32, 164, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 176, 0x00000000u}, CtorStep{CtorOp::StoreU32, 180, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 172, 0x00000000u}>));
BOTW_EXPORT(
    0x02ecfd50,
    (&construct0<
        72u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 68, 0x1021cfdcu}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::Call0, 20, 0x02f096e8u},
        CtorStep{CtorOp::Call0, 36, 0x02ecfb90u}, CtorStep{CtorOp::Call0, 48, 0x02ed0d8cu}>));
BOTW_EXPORT(
    0x02ed37c4,
    (&construct1<
        368u, CtorStep{CtorOp::CallArg, 0, 0x02f07670u, 1u},
        CtorStep{CtorOp::StoreU32, 168, 0x00000000u}, CtorStep{CtorOp::StoreU32, 180, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 196, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x1021d8f0u},
        CtorStep{CtorOp::StoreU32, 176, 0x00000000u}, CtorStep{CtorOp::StoreU32, 192, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 172, 0x00000000u}, CtorStep{CtorOp::StoreU32, 164, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 184, 0xffffffffu}, CtorStep{CtorOp::StoreU8, 188, 0x00000000u},
        CtorStep{CtorOp::StoreU16, 204, 0x00000000u}, CtorStep{CtorOp::StoreU32, 200, 0x00000000u},
        CtorStep{CtorOp::StoreU16, 206, 0x00000000u}>));
BOTW_EXPORT(0x02ed5464, (&construct1<164u, CtorStep{CtorOp::CallArg, 0, 0x02f07670u, 1u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x1021de64u}>));
BOTW_EXPORT(
    0x02ef7794,
    (&construct0<
        32u, CtorStep{CtorOp::StoreU8, 1, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 28, 0x10221834u},
        CtorStep{CtorOp::StoreU16, 2, 0x00000000u}, CtorStep{CtorOp::StoreU8, 5, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 0, 0xffffffffu}, CtorStep{CtorOp::StoreU8, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU16, 6, 0x00000000u}, CtorStep{CtorOp::StoreU32, 8, 0x7f7fffffu},
        CtorStep{CtorOp::StoreU32, 16, 0xff7fffffu}, CtorStep{CtorOp::StoreU32, 12, 0x7f7fffffu},
        CtorStep{CtorOp::StoreU32, 20, 0xff7fffffu}, CtorStep{CtorOp::StoreU8, 25, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 24, 0x00000000u}, CtorStep{CtorOp::StoreU8, 26, 0x00000000u}>));
BOTW_EXPORT(
    0x02ef7edc,
    (&construct0<
        120u, CtorStep{CtorOp::StoreU32, 0, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 116, 0x10221854u}, CtorStep{CtorOp::Call0, 4, 0x02ef7858u},
        CtorStep{CtorOp::StoreU32, 104, 0xffffffffu}, CtorStep{CtorOp::StoreU8, 103, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 101, 0x00000001u}, CtorStep{CtorOp::StoreU8, 102, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 100, 0x00000001u}, CtorStep{CtorOp::StoreU32, 112, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 108, 0x00000000u}>));
BOTW_EXPORT(0x02f07670, (&construct1<164u, CtorStep{CtorOp::CallArg, 0, 0x036026d0u, 1u},
                                     CtorStep{CtorOp::StoreU32, 160, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x1022212cu}>));
BOTW_EXPORT(
    0x02f07f94,
    (&construct1<
        260u, CtorStep{CtorOp::CallArg, 0, 0x02f07670u, 1u},
        CtorStep{CtorOp::StoreU32, 176, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x102226acu},
        CtorStep{CtorOp::StoreU32, 164, 0x00000000u}, CtorStep{CtorOp::StoreU32, 180, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 168, 0x00000000u}, CtorStep{CtorOp::StoreU32, 172, 0x00000000u},
        CtorStep{CtorOp::Call0, 184, 0x02f0b9e4u}, CtorStep{CtorOp::Call0, 212, 0x02f0a468u},
        CtorStep{CtorOp::StoreU32, 240, 0x00000000u}, CtorStep{CtorOp::StoreU32, 244, 0x00000000u},
        CtorStep{CtorOp::Call0, 248, 0x02f2de78u}>));
BOTW_EXPORT(0x02f09cd8, (&construct1<164u, CtorStep{CtorOp::CallArg, 0, 0x02f07670u, 1u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x10222af0u}>));
BOTW_EXPORT(
    0x02f0a468,
    (&construct0<
        28u, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x10222f70u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u}>));
BOTW_EXPORT(0x02f0b9e4, (&construct0<28u, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x102230a4u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::Call0, 12, 0x02ecfb90u}>));
BOTW_EXPORT(
    0x02f16794,
    (&construct1<
        616u, CtorStep{CtorOp::CallArg, 0, 0x02f07670u, 1u},
        CtorStep{CtorOp::StoreU32, 220, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x1022501cu},
        CtorStep{CtorOp::StoreU32, 236, 0x00000000u}, CtorStep{CtorOp::StoreU32, 216, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 212, 0x00000000u}, CtorStep{CtorOp::StoreU32, 168, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 200, 0x00000000u}, CtorStep{CtorOp::StoreU32, 196, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 172, 0x00000000u}, CtorStep{CtorOp::StoreU32, 228, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 232, 0x00000000u}, CtorStep{CtorOp::StoreU32, 176, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 184, 0x00000000u}, CtorStep{CtorOp::StoreU32, 204, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 192, 0x00000000u}, CtorStep{CtorOp::StoreU32, 208, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 164, 0x00000000u}, CtorStep{CtorOp::StoreU32, 188, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 180, 0x00000000u}, CtorStep{CtorOp::StoreU32, 224, 0x00000000u},
        CtorStep{CtorOp::Call0, 240, 0x030616acu}, CtorStep{CtorOp::StoreU8, 612, 0x00000000u}>));
BOTW_EXPORT(
    0x02f1ac9c,
    (&construct1<
        204u, CtorStep{CtorOp::CallArg, 0, 0x02f07670u, 1u},
        CtorStep{CtorOp::StoreU32, 164, 0x00000000u}, CtorStep{CtorOp::StoreU32, 168, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x1022563cu}, CtorStep{CtorOp::StoreU32, 176, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 172, 0x00000000u}, CtorStep{CtorOp::StoreU32, 180, 0x00000000u},
        CtorStep{CtorOp::Call0, 184, 0x02ecfb90u}, CtorStep{CtorOp::StoreU32, 200, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 196, 0xffffffffu}>));
BOTW_EXPORT(
    0x02f1bd68,
    (&construct1<
        220u, CtorStep{CtorOp::CallArg, 0, 0x02f07670u, 1u},
        CtorStep{CtorOp::StoreU32, 168, 0x00000000u}, CtorStep{CtorOp::StoreU32, 164, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x10225b0cu}, CtorStep{CtorOp::Call0, 172, 0x02ecfb90u},
        CtorStep{CtorOp::Call0, 184, 0x02ecfb90u}, CtorStep{CtorOp::Call0, 196, 0x02ecfb90u},
        CtorStep{CtorOp::StoreU32, 212, 0x00000000u}, CtorStep{CtorOp::StoreU32, 208, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 216, 0xffffffffu}>));
BOTW_EXPORT(
    0x02f24a90,
    (&construct1<
        256u, CtorStep{CtorOp::CallArg, 0, 0x02f07670u, 1u},
        CtorStep{CtorOp::StoreU32, 164, 0x00000000u}, CtorStep{CtorOp::StoreU32, 168, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x1022721cu}, CtorStep{CtorOp::Call0, 172, 0x02f0b040u},
        CtorStep{CtorOp::StoreU32, 196, 0x00000000u}, CtorStep{CtorOp::Call0, 200, 0x02f0b9e4u},
        CtorStep{CtorOp::Call0, 228, 0x02f0a468u}>));
BOTW_EXPORT(0x02f25e6c, (&construct1<172u, CtorStep{CtorOp::CallArg, 0, 0x02f07670u, 1u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x102276c4u},
                                     CtorStep{CtorOp::StoreU32, 168, 0xffffffffu}>));
BOTW_EXPORT(0x02f26c98, (&construct1<168u, CtorStep{CtorOp::CallArg, 0, 0x02f07670u, 1u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x10227ad8u}>));
BOTW_EXPORT(
    0x02f27760,
    (&construct0<
        84u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 80, 0x10227f3cu}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::Call0, 20, 0x02f096e8u},
        CtorStep{CtorOp::Call0, 36, 0x02ecfb90u}, CtorStep{CtorOp::Call0, 48, 0x02ed0d8cu},
        CtorStep{CtorOp::Call0, 68, 0x02e6b6dcu}>));
BOTW_EXPORT(0x02f2d584, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x10228db0u},
                                     CtorStep{CtorOp::Call1Const, 4, 0x04211384u, 0x00000004u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(
    0x02f2e094,
    (&construct1<
        1256u, CtorStep{CtorOp::CallArg, 0, 0x02f07670u, 1u},
        CtorStep{CtorOp::StoreU32, 196, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x102292b0u},
        CtorStep{CtorOp::StoreU32, 204, 0x00000000u}, CtorStep{CtorOp::StoreU32, 192, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 188, 0x00000000u}, CtorStep{CtorOp::StoreU32, 164, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 184, 0x00000000u}, CtorStep{CtorOp::StoreU32, 180, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 200, 0x00000000u}, CtorStep{CtorOp::StoreU32, 176, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 172, 0x00000000u}, CtorStep{CtorOp::StoreU32, 168, 0x00000000u},
        CtorStep{CtorOp::StoreU16, 212, 0x00000000u}, CtorStep{CtorOp::StoreU32, 208, 0x00000000u},
        CtorStep{CtorOp::StoreU16, 214, 0x00000000u}, CtorStep{CtorOp::StoreU16, 380, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 376, 0x00000000u}, CtorStep{CtorOp::StoreU16, 382, 0x00000000u},
        CtorStep{CtorOp::Call0, 544, 0x02f351b4u}, CtorStep{CtorOp::StoreU8, 1245, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 1248, 0x00000000u}, CtorStep{CtorOp::StoreU8, 1244, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 1252, 0x00000000u}>));
BOTW_EXPORT(
    0x02f349a8,
    (&construct0<
        208u, CtorStep{CtorOp::Call0, 0, 0x037e591cu}, CtorStep{CtorOp::StoreU32, 0, 0x1022a210u},
        CtorStep{CtorOp::StoreU32, 24, 0x1022a280u}, CtorStep{CtorOp::StoreU16, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU16, 38, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 204, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 200, 0x00000000u}>));
BOTW_EXPORT(
    0x02f3743c,
    (&construct0<
        372u, CtorStep{CtorOp::Call0, 0, 0x037e591cu}, CtorStep{CtorOp::StoreU32, 0, 0x1022a634u},
        CtorStep{CtorOp::StoreU32, 24, 0x1022a6acu}, CtorStep{CtorOp::StoreU16, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU16, 38, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 200, 0x00000000u}, CtorStep{CtorOp::StoreU16, 208, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 204, 0x00000000u}, CtorStep{CtorOp::StoreU16, 210, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 80, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 252, 0x00000000u}>));
BOTW_EXPORT(
    0x02f37978,
    (&construct0<
        372u, CtorStep{CtorOp::Call0, 0, 0x037e591cu}, CtorStep{CtorOp::StoreU32, 0, 0x1022a744u},
        CtorStep{CtorOp::StoreU32, 24, 0x1022a7b4u}, CtorStep{CtorOp::StoreU8, 33, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 32, 0x00000000u}, CtorStep{CtorOp::StoreU16, 40, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU16, 42, 0x00000000u},
        CtorStep{CtorOp::StoreU16, 208, 0x00000000u}, CtorStep{CtorOp::StoreU32, 204, 0x00000000u},
        CtorStep{CtorOp::StoreU16, 210, 0x00000000u}, CtorStep{CtorOp::StoreU32, 84, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 252, 0x00000000u}>));
BOTW_EXPORT(
    0x02f3830c,
    (&construct0<
        208u, CtorStep{CtorOp::Call0, 0, 0x037e591cu}, CtorStep{CtorOp::StoreU32, 0, 0x1022a818u},
        CtorStep{CtorOp::StoreU32, 24, 0x1022a888u}, CtorStep{CtorOp::StoreU16, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU16, 38, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 204, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 200, 0x00000000u}>));
BOTW_EXPORT(
    0x02f38828,
    (&construct0<
        208u, CtorStep{CtorOp::Call0, 0, 0x037e591cu}, CtorStep{CtorOp::StoreU32, 0, 0x1022a8ecu},
        CtorStep{CtorOp::StoreU32, 24, 0x1022a95cu}, CtorStep{CtorOp::StoreU16, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU16, 38, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 204, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 200, 0x00000000u}>));
BOTW_EXPORT(0x02f3cfcc, (&construct0<712u, CtorStep{CtorOp::Call0, 0, 0x02f351b4u},
                                     CtorStep{CtorOp::StoreU8, 709, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 700, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 708, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 704, 0x00000000u}>));
BOTW_EXPORT(
    0x02f3d028,
    (&construct0<
        788u, CtorStep{CtorOp::Call0, 0, 0x02e73d2cu}, CtorStep{CtorOp::StoreU32, 44, 0x1022c46cu},
        CtorStep{CtorOp::Call0, 48, 0x02f3cfccu}, CtorStep{CtorOp::StoreU32, 780, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 768, 0x00000000u}, CtorStep{CtorOp::StoreU32, 784, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 776, 0x00000000u}, CtorStep{CtorOp::StoreU32, 764, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 760, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 772, 0x00000000u}>));
BOTW_EXPORT(0x02f3d0a4, (&construct0<768u, CtorStep{CtorOp::Call0, 0, 0x02e73d2cu},
                                     CtorStep{CtorOp::StoreU32, 44, 0x1022c524u},
                                     CtorStep{CtorOp::Call0, 48, 0x02f3cfccu},
                                     CtorStep{CtorOp::StoreU32, 764, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 760, 0x00000000u}>));
BOTW_EXPORT(0x02f5d46c, (&construct0<332u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 328, 0x1023029cu},
                                     CtorStep{CtorOp::Call0, 4, 0x0305d6b0u}>));
BOTW_EXPORT(
    0x02f6edd0,
    (&construct0<
        7028u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x10230998u},
        CtorStep{CtorOp::StoreU32, 168, 0x10230e78u}, CtorStep{CtorOp::StoreU32, 16, 0x10230e68u},
        CtorStep{CtorOp::StoreU32, 164, 0x10230e90u}, CtorStep{CtorOp::StoreU8, 7024, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 7025, 0x00000000u}, CtorStep{CtorOp::StoreU32, 7016, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7020, 0x00000000u}>));
BOTW_EXPORT(
    0x02f70190,
    (&construct0<
        764u, CtorStep{CtorOp::Call0, 0, 0x02e73d2cu}, CtorStep{CtorOp::StoreU32, 44, 0x10231c60u},
        CtorStep{CtorOp::Call0, 48, 0x02f351b4u}, CtorStep{CtorOp::StoreU32, 760, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 748, 0x00000000u}, CtorStep{CtorOp::StoreU32, 756, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 752, 0x00000000u}>));
BOTW_EXPORT(
    0x02f7b784,
    (&construct0<
        7024u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x10232550u},
        CtorStep{CtorOp::StoreU32, 168, 0x10232a30u}, CtorStep{CtorOp::StoreU32, 16, 0x10232a20u},
        CtorStep{CtorOp::StoreU32, 164, 0x10232a48u}, CtorStep{CtorOp::StoreU32, 7020, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7016, 0x00000000u}>));
BOTW_EXPORT(0x02f86a24, (&construct0<7020u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x10234ce0u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x102351c0u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x102351b0u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x102351d8u},
                                     CtorStep{CtorOp::StoreU32, 7016, 0x00000000u}>));
BOTW_EXPORT(0x02f8b0fc, (&construct0<7016u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x10236080u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x10236558u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x10236568u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x10236580u}>));
BOTW_EXPORT(0x02f8c90c, (&construct0<7016u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x10236808u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x10236ce0u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x10236cf0u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x10236d08u}>));
BOTW_EXPORT(0x02f8dd48, (&construct0<7020u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x10236ec8u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x102373a8u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x10237398u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x102373c0u},
                                     CtorStep{CtorOp::StoreU32, 7016, 0x00000000u}>));
BOTW_EXPORT(
    0x02f90eb4,
    (&construct0<
        7552u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 16, 0x10238610u},
        CtorStep{CtorOp::StoreU32, 12, 0x10238138u}, CtorStep{CtorOp::StoreU32, 168, 0x10238620u},
        CtorStep{CtorOp::StoreU32, 7016, 0x00000000u}, CtorStep{CtorOp::StoreU32, 164, 0x10238638u},
        CtorStep{CtorOp::Call1Const, 7020, 0x04211384u, 0x000001d4u},
        CtorStep{CtorOp::Call3Const, 7020, 0x0420cbd8u, 0x00000003u, 0x0000009cu, 0x02f93524ull},
        CtorStep{CtorOp::StoreU32, 7532, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7504, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7524, 0x00000001u},
        CtorStep{CtorOp::StoreU32, 7488, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7512, 0x00000000u}, CtorStep{CtorOp::StoreU8, 7544, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7520, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7500, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7496, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7492, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7516, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7536, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7508, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7540, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7528, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7548, 0x00000003u}>));
BOTW_EXPORT(
    0x02f93878,
    (&construct0<
        7076u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x10238af0u},
        CtorStep{CtorOp::StoreU32, 16, 0x10238fc0u}, CtorStep{CtorOp::StoreU32, 168, 0x10238fd0u},
        CtorStep{CtorOp::StoreU32, 164, 0x10238fe8u}, CtorStep{CtorOp::StoreU32, 7016, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7020, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7024, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7028, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7032, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7040, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7036, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7044, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7052, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7048, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7056, 0x00000000u}, CtorStep{CtorOp::Call0, 7060, 0x02f93838u},
        CtorStep{CtorOp::StoreU32, 7072, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 7068, 0xffffffffu}>));
BOTW_EXPORT(0x02f9602c, (&construct0<7016u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x10239188u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x10239658u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x10239668u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x10239680u}>));
BOTW_EXPORT(
    0x02f9b3e4,
    (&construct0<
        7032u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
        CtorStep{CtorOp::StoreU32, 7024, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7028, 0x00000000u}, CtorStep{CtorOp::StoreU32, 168, 0x1023ae38u},
        CtorStep{CtorOp::StoreU32, 164, 0x1023ae50u}, CtorStep{CtorOp::StoreU32, 16, 0x1023ae28u},
        CtorStep{CtorOp::StoreU32, 12, 0x1023a918u}, CtorStep{CtorOp::StoreU8, 7016, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7020, 0x00000007u}>));
BOTW_EXPORT(
    0x02f9cdd0,
    (&construct0<
        7036u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x1023b024u},
        CtorStep{CtorOp::StoreU32, 168, 0x1023b504u}, CtorStep{CtorOp::StoreU32, 16, 0x1023b4f4u},
        CtorStep{CtorOp::StoreU32, 164, 0x1023b51cu}, CtorStep{CtorOp::StoreU8, 7033, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7016, 0x00000000u}, CtorStep{CtorOp::StoreU8, 7032, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7020, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7028, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7024, 0x00000000u}>));
BOTW_EXPORT(0x02f9e5c8, (&construct0<7016u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x1023b6c0u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x1023bb90u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x1023bba0u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x1023bbb8u}>));
BOTW_EXPORT(0x02f9f364, (&construct0<7016u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x1023bd90u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x1023c260u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x1023c270u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x1023c288u}>));
BOTW_EXPORT(
    0x02fa48fc,
    (&construct0<
        7024u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x1023d498u},
        CtorStep{CtorOp::StoreU32, 168, 0x1023d978u}, CtorStep{CtorOp::StoreU32, 16, 0x1023d968u},
        CtorStep{CtorOp::StoreU32, 164, 0x1023d990u}, CtorStep{CtorOp::StoreU8, 7020, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7016, 0x00000000u}>));
BOTW_EXPORT(
    0x02fa57d4,
    (&construct0<
        7024u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x1023dbc0u},
        CtorStep{CtorOp::StoreU32, 168, 0x1023e0b8u}, CtorStep{CtorOp::StoreU32, 16, 0x1023e0a8u},
        CtorStep{CtorOp::StoreU32, 164, 0x1023e0d0u}, CtorStep{CtorOp::StoreU32, 7016, 0x1023e0e8u},
        CtorStep{CtorOp::StoreU32, 7020, 0x00000002u}>));
BOTW_EXPORT(
    0x02fa6cfc,
    (&construct0<
        7024u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x1023e2b0u},
        CtorStep{CtorOp::StoreU32, 168, 0x1023e790u}, CtorStep{CtorOp::StoreU32, 16, 0x1023e780u},
        CtorStep{CtorOp::StoreU32, 164, 0x1023e7a8u}, CtorStep{CtorOp::StoreU32, 7020, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7016, 0x00000000u}>));
BOTW_EXPORT(0x02fa9e38, (&construct0<7016u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x1023f230u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x1023f700u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x1023f710u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x1023f728u}>));
BOTW_EXPORT(0x02faaf54, (&construct0<7016u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x1023f8d0u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x1023fda0u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x1023fdb0u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x1023fdc8u}>));
BOTW_EXPORT(
    0x02fb8670,
    (&construct0<
        28u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreU8, 27, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0xffffffffu}, CtorStep{CtorOp::StoreU8, 25, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 26, 0x00000000u}, CtorStep{CtorOp::StoreU8, 24, 0x00000000u}>));
BOTW_EXPORT(
    0x02fb8928,
    (&construct0<
        7032u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x10241c88u},
        CtorStep{CtorOp::StoreU32, 168, 0x10242168u}, CtorStep{CtorOp::StoreU32, 16, 0x10242158u},
        CtorStep{CtorOp::StoreU32, 164, 0x10242180u}, CtorStep{CtorOp::StoreU32, 7024, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 7028, 0x00000000u}, CtorStep{CtorOp::StoreU32, 7016, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7020, 0x00000000u}>));
BOTW_EXPORT(
    0x02fb9cbc,
    (&construct0<
        7036u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x10242380u},
        CtorStep{CtorOp::StoreU32, 168, 0x10242860u}, CtorStep{CtorOp::StoreU32, 16, 0x10242850u},
        CtorStep{CtorOp::StoreU32, 164, 0x10242878u}, CtorStep{CtorOp::StoreU32, 7020, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7016, 0x00000000u}, CtorStep{CtorOp::StoreU8, 7032, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7028, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7024, 0x00000000u}>));
BOTW_EXPORT(0x02fc7900, (&construct0<92u, CtorStep{CtorOp::Call0, 0, 0x02f27760u},
                                     CtorStep{CtorOp::StoreU32, 84, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 88, 0xffffffffu}>));
BOTW_EXPORT(0x02fd2d64, (&construct0<32u, CtorStep{CtorOp::Call0, 0, 0x02f0b040u}>));
BOTW_EXPORT(0x02fd8c94, (&construct0<7024u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x10247888u},
                                     CtorStep{CtorOp::StoreU32, 7016, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 7020, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x102478b0u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x10247898u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102473b0u}>));
BOTW_EXPORT(0x02fde874, (&construct0<7020u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x10248470u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x10248950u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x10248940u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x10248968u},
                                     CtorStep{CtorOp::StoreU8, 7016, 0x00000000u}>));
BOTW_EXPORT(0x02fdf988, (&construct0<7016u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x10248b18u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x10248fe8u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x10248ff8u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x10249010u}>));
BOTW_EXPORT(
    0x02fe0e80,
    (&construct0<
        28u, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU8, 24, 0x00000000u}>));
BOTW_EXPORT(0x02fec438, (&construct0<40u, CtorStep{CtorOp::Call0, 0, 0x02e72bacu},
                                     CtorStep{CtorOp::StoreU32, 24, 0x1024bc9cu},
                                     CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 36, 0x00000000u}>));
BOTW_EXPORT(
    0x02ff9a40,
    (&construct0<72u, CtorStep{CtorOp::Call0, 0, 0x02ece2b0u},
                 CtorStep{CtorOp::Call0, 12, 0x02e710b8u}, CtorStep{CtorOp::Call0, 40, 0x02e71424u},
                 CtorStep{CtorOp::StoreU32, 68, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 64, 0x00000000u}>));
BOTW_EXPORT(0x02ffdcd4, (&construct0<7016u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x1024c9f8u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x1024cec8u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x1024ced8u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x1024cef0u}>));
BOTW_EXPORT(
    0x0300d2e8,
    (&construct0<
        7024u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x1024f838u},
        CtorStep{CtorOp::StoreU32, 168, 0x1024fd18u}, CtorStep{CtorOp::StoreU32, 16, 0x1024fd08u},
        CtorStep{CtorOp::StoreU32, 164, 0x1024fd30u}, CtorStep{CtorOp::StoreU8, 7020, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7016, 0x00000000u}>));
BOTW_EXPORT(0x0300e258, (&construct0<7016u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x1024fed0u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x102503a0u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x102503b0u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x102503c8u}>));
BOTW_EXPORT(
    0x0300f078,
    (&construct0<
        7340u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x10250668u},
        CtorStep{CtorOp::StoreU32, 168, 0x10250b48u}, CtorStep{CtorOp::StoreU32, 16, 0x10250b38u},
        CtorStep{CtorOp::StoreU32, 164, 0x10250b60u}, CtorStep{CtorOp::Call0, 7016, 0x0305d6b0u}>));
BOTW_EXPORT(0x03010a54, (&construct0<444u, CtorStep{CtorOp::Call0, 0, 0x02e73d2cu},
                                     CtorStep{CtorOp::StoreU32, 44, 0x10250fc0u},
                                     CtorStep{CtorOp::Call0, 48, 0x02ecfd50u},
                                     CtorStep{CtorOp::Call0, 120, 0x0305d6b0u}>));
BOTW_EXPORT(
    0x03010f3c,
    (&construct0<
        7516u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x10251078u},
        CtorStep{CtorOp::StoreU32, 16, 0x10251548u}, CtorStep{CtorOp::StoreU32, 168, 0x10251558u},
        CtorStep{CtorOp::StoreU32, 7016, 0x00000000u}, CtorStep{CtorOp::StoreU32, 164, 0x10251570u},
        CtorStep{CtorOp::Call1Const, 7020, 0x04211384u, 0x000001d4u},
        CtorStep{CtorOp::Call3Const, 7020, 0x0420cbd8u, 0x00000003u, 0x0000009cu, 0x03013afcull},
        CtorStep{CtorOp::StoreU32, 7512, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7496, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7488, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7504, 0x00000000u}, CtorStep{CtorOp::StoreU8, 7508, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7492, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7500, 0x00000000u}>));
BOTW_EXPORT(
    0x03013d18,
    (&construct0<
        400u, CtorStep{CtorOp::Call0, 0, 0x02e73d2cu}, CtorStep{CtorOp::StoreU32, 48, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 44, 0x102519d4u}, CtorStep{CtorOp::StoreU32, 72, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 64, 0x00000000u}, CtorStep{CtorOp::StoreU32, 68, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 60, 0x00000000u}, CtorStep{CtorOp::StoreU32, 52, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 56, 0x00000000u}, CtorStep{CtorOp::Call0, 76, 0x0305d6b0u}>));
BOTW_EXPORT(0x03013d94, (&construct0<816u, CtorStep{CtorOp::Call0, 0, 0x02e7ace8u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x10251a8cu}>));
BOTW_EXPORT(
    0x0301486c,
    (&construct0<
        7032u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x10251b04u},
        CtorStep{CtorOp::StoreU32, 168, 0x10251fe4u}, CtorStep{CtorOp::StoreU32, 16, 0x10251fd4u},
        CtorStep{CtorOp::StoreU32, 164, 0x10251ffcu}, CtorStep{CtorOp::StoreU32, 7024, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 7028, 0x00000000u}, CtorStep{CtorOp::StoreU32, 7016, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7020, 0x00000000u}>));
BOTW_EXPORT(
    0x0302037c,
    (&construct0<
        7024u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x10253710u},
        CtorStep{CtorOp::StoreU32, 168, 0x10253bf0u}, CtorStep{CtorOp::StoreU32, 16, 0x10253be0u},
        CtorStep{CtorOp::StoreU32, 164, 0x10253c08u}, CtorStep{CtorOp::StoreU32, 7016, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7020, 0x0000001eu}>));
BOTW_EXPORT(
    0x03021894,
    (&construct0<
        7320u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
        CtorStep{CtorOp::StoreU32, 7016, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 12, 0x10253f20u},
        CtorStep{CtorOp::StoreU32, 168, 0x10254400u}, CtorStep{CtorOp::StoreU32, 16, 0x102543f0u},
        CtorStep{CtorOp::StoreU32, 164, 0x10254418u}, CtorStep{CtorOp::Call0, 7020, 0x02e6cb1cu}>));
BOTW_EXPORT(0x03029c28, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x03030938, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(
    0x03030a70,
    (&construct0<
        7024u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x10256604u},
        CtorStep{CtorOp::StoreU32, 168, 0x10256ae4u}, CtorStep{CtorOp::StoreU32, 16, 0x10256ad4u},
        CtorStep{CtorOp::StoreU32, 164, 0x10256afcu}, CtorStep{CtorOp::StoreU32, 7020, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7016, 0x00000000u}>));
BOTW_EXPORT(
    0x03031eb8,
    (&construct0<
        7120u, CtorStep{CtorOp::Call0, 0, 0x03008710u}, CtorStep{CtorOp::StoreU32, 12, 0x102570c0u},
        CtorStep{CtorOp::StoreU32, 168, 0x102575b0u}, CtorStep{CtorOp::StoreU8, 7104, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7108, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 164, 0x102575c8u},
        CtorStep{CtorOp::StoreU32, 7020, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7112, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 7116, 0x00000004u}, CtorStep{CtorOp::StoreU32, 16, 0x102575a0u},
        CtorStep{CtorOp::StoreU32, 7032, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7100, 0x00000000u}, CtorStep{CtorOp::StoreU8, 7106, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7016, 0x00000000u}, CtorStep{CtorOp::StoreU8, 7105, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7096, 0x0000000fu},
        CtorStep{CtorOp::StoreU32, 7024, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 7028, 0x00000000u}>));
BOTW_EXPORT(0x03043d4c, (&construct0<7020u, CtorStep{CtorOp::Call0, 0, 0x03008710u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102593f8u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x102598d8u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x102598c8u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x102598f0u},
                                     CtorStep{CtorOp::StoreU32, 7016, 0x00000000u}>));
BOTW_EXPORT(
    0x030461ac,
    (&construct0<
        32u, CtorStep{CtorOp::StoreU32, 28, 0x10259a14u}, CtorStep{CtorOp::StoreU8, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreU32, 8, 0x41c80000u},
        CtorStep{CtorOp::StoreU32, 12, 0x7f7fffffu}, CtorStep{CtorOp::StoreU32, 20, 0xff7fffffu},
        CtorStep{CtorOp::StoreU32, 16, 0x7f7fffffu}, CtorStep{CtorOp::StoreU32, 24, 0xff7fffffu}>));
BOTW_EXPORT(
    0x0305d024,
    (&construct0<
        48u, CtorStep{CtorOp::StoreU32, 4, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x10259e98u}, CtorStep{CtorOp::StoreU32, 0, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU8, 40, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x10259eb8u}, CtorStep{CtorOp::StoreU32, 32, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 44, 0xffffffffu}>));
BOTW_EXPORT(0x0305d180, (&construct0<20u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u}>));

} // namespace uking::ui

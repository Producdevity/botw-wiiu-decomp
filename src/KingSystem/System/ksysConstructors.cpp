// Verified against Wii U v208.
#include <array>
#include <utility>
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace ksys {

namespace {

constexpr u32 kOperatorNewAddr = 0x0308e578u;
constexpr u32 kPtrArraySetBufferAddr = 0x0308ea24u;
constexpr u32 kVecCtorAddr = 0x0420cbd8u;
constexpr u32 kVecNewAddr = 0x0420cd64u;

enum class CtorOp : u8 {
    StoreU32,
    StoreU16,
    StoreU8,
    StoreArgU32,
    StoreArgU16,
    StoreArgU8,
    StoreSelfPtr,
    Call0,
    CallArg,
    /// Passes the first `param_b` constructor arguments, leaving out argument `param_c`.
    CallArgs,
    Call1Const,
    Call2Const,
    CallSelfOff,
    /// Points a pointer array at the inline buffer that follows it.
    PtrArray,
    VecCtor,
    VecNew,
};

struct CtorStep {
    CtorOp op;
    s32 offset;
    u32 param_a = 0;
    u32 param_b = 0;
    u32 param_c = 0;
};

template <u32 LeftOut, size_t N, size_t... I>
void callWithArgs(u32 target, u8* self, const std::array<u32, N>& args, std::index_sequence<I...>) {
    botw::abi::call<void>(target, self, args[LeftOut != 0u && I + 1 >= LeftOut ? I + 1 : I]...);
}

template <CtorStep Step, size_t N> void runCtorStep(u8* self, const std::array<u32, N>& args) {
    [[maybe_unused]] auto pickArg = [&](u32 idx) -> u32 { return args[idx - 1u]; };
    if constexpr (Step.op == CtorOp::StoreU32) {
#if BOTW_GUEST_LAYOUT
        *reinterpret_cast<be<u32>*>(self + Step.offset) = Step.param_a;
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
    } else if constexpr (Step.op == CtorOp::CallArgs) {
        callWithArgs<Step.param_c>(Step.param_a, self + Step.offset, args,
                                   std::make_index_sequence<Step.param_b>{});
    } else if constexpr (Step.op == CtorOp::Call1Const) {
        botw::abi::call<void>(Step.param_a, self + Step.offset, Step.param_b);
    } else if constexpr (Step.op == CtorOp::Call2Const) {
        botw::abi::call<void>(Step.param_a, self + Step.offset, Step.param_b, Step.param_c);
    } else if constexpr (Step.op == CtorOp::CallSelfOff) {
        botw::abi::call<void>(Step.param_a, self + Step.offset,
                              self + static_cast<s32>(Step.param_b));
    } else if constexpr (Step.op == CtorOp::PtrArray) {
        botw::abi::call<void>(kPtrArraySetBufferAddr, self + Step.offset, Step.param_a,
                              self + Step.offset + 0xc);
    } else if constexpr (Step.op == CtorOp::VecCtor) {
        botw::abi::call<void>(kVecCtorAddr, self + Step.offset, Step.param_a, Step.param_b,
                              Step.param_c);
    } else if constexpr (Step.op == CtorOp::VecNew) {
        botw::abi::call<void>(kVecNewAddr, self + Step.offset, Step.param_a, Step.param_b,
                              Step.param_c);
    }
}

template <u32 Size, CtorStep... Steps, size_t N>
void* constructWith(void* self, const std::array<u32, N>& args) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, Size);
        if (self == nullptr)
            return nullptr;
    }
    auto* base = static_cast<u8*>(self);
    (runCtorStep<Steps>(base, args), ...);
    return self;
}

template <u32 Size, CtorStep... Steps> void* construct0(void* self) {
    return constructWith<Size, Steps...>(self, std::array<u32, 0>{});
}

template <u32 Size, CtorStep... Steps> void* construct1(void* self, u32 a1) {
    return constructWith<Size, Steps...>(self, std::array{a1});
}

template <u32 Size, CtorStep... Steps> void* construct2(void* self, u32 a1, u32 a2) {
    return constructWith<Size, Steps...>(self, std::array{a1, a2});
}

template <u32 Size, CtorStep... Steps>
void* construct6(void* self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    return constructWith<Size, Steps...>(self, std::array{a1, a2, a3, a4, a5, a6});
}

template <u32 Size, CtorStep... Steps>
void* construct7(void* self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    return constructWith<Size, Steps...>(self, std::array{a1, a2, a3, a4, a5, a6, a7});
}

/// The base class constructor also takes a constant between the first two arguments.
template <u32 Size, u32 BaseCtorAddr, u32 Value, CtorStep... Steps>
void* constructWithValue(void* self, u32 a1, u32 a2) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, Size);
        if (self == nullptr)
            return nullptr;
    }
    botw::abi::call<void>(BaseCtorAddr, self, a1, Value, a2);
    return constructWith<Size, Steps...>(self, std::array<u32, 0>{});
}

[[maybe_unused]] void* construct_034c9768(void* self, u32 a1, u32 a2, u32 a3) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, 64u);
        if (self == nullptr)
            return nullptr;
    }
    botw::abi::call<void>(0x034ced58u, self, a1, a2, a3, 0u);
    return constructWith<64u, CtorStep{CtorOp::StoreU32, 48, 0x102ccd38u}>(self,
                                                                           std::array<u32, 0>{});
}

[[maybe_unused]] void* construct_035d2b44(void* self, u32 a1, u32 a2, u32 a3) {
    constexpr u32 kSize = 288u;
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, kSize);
        if (self == nullptr)
            return nullptr;
    }
    botw::abi::call<void>(0x030a949cu, self, a1, a2, self, kSize, 1u, a3);
    return constructWith<
        kSize, CtorStep{CtorOp::StoreU32, 12, 0x102ec934u},
        CtorStep{CtorOp::Call0, 148, 0x030bc318u}, CtorStep{CtorOp::StoreSelfPtr, 272, 268u},
        CtorStep{CtorOp::StoreU32, 276, 0x00000000u}, CtorStep{CtorOp::StoreSelfPtr, 268, 268u},
        CtorStep{CtorOp::StoreU32, 280, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 284, 0x00000000u},
        CtorStep{CtorOp::Call0, 148, 0x030bc4e8u}, CtorStep{CtorOp::StoreU32, 280, 0x00000000u},
        CtorStep{CtorOp::Call0, 148, 0x030bc56cu}>(self, std::array<u32, 0>{});
}

[[maybe_unused]] void* construct_0381502c(void* self, u32 a1, u32 a2, u32 a3) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, 148u);
        if (self == nullptr)
            return nullptr;
    }
    botw::abi::call<void>(0x03814e54u, self, a1, a2, 0u, a3);
    return constructWith<148u, CtorStep{CtorOp::StoreU32, 12, 0x10322090u},
                         CtorStep{CtorOp::StoreU32, 16, 0x10322108u}>(self, std::array<u32, 0>{});
}

template <u32 Size, CtorStep... Steps>
[[maybe_unused]] void* construct3(void* self, u32 a1, u32 a2, u32 a3) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, Size);
        if (self == nullptr)
            return nullptr;
    }
    auto* base = static_cast<u8*>(self);
    (runCtorStep<Steps>(base, std::array{a1, a2, a3}), ...);
    return self;
}

} // namespace

BOTW_EXPORT(0x02064ca4, (&construct1<4u, CtorStep{CtorOp::StoreArgU32, 0, 1u}>));
BOTW_EXPORT(0x021f5d2c, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x0248b4a0, (&construct0<16u, CtorStep{CtorOp::StoreU32, 0, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(0x025fd834, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x029bd854, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x029bebb4, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x029bfedc, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x029d9060, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x029f48fc, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x02a020ec, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x02a05418, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x02a17f30, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x02a25fdc, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x02a30334, (&construct0<16u, CtorStep{CtorOp::StoreU32, 0, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(0x02a38354, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x02b1d3ac, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x02b2d344, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x02b3b99c, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x02b55924, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x02bc3410, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x02c4f010, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x02daa364, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x02dabe30, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x02daca34, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x02dafa70, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x02dafd7c, (&construct0<16u, CtorStep{CtorOp::StoreU32, 0, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(0x02ece0a8, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x02f04dd4, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x02f6ea3c, (&construct0<8u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0xffffffffu}>));
BOTW_EXPORT(0x02fec71c, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x0306ed30, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x030de0e0, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x03109b94, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x0313c6cc, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x0314883c, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x0314adb8, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x03170b58, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x031850a0, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x03191988, (&construct0<444u, CtorStep{CtorOp::StoreU32, 0, 0x1028c050u},
                                     CtorStep{CtorOp::Call1Const, 20, 0x0386ce8cu, 0x00000000u},
                                     CtorStep{CtorOp::Call1Const, 232, 0x0386ce8cu, 0x00000001u}>));
BOTW_EXPORT(0x031a1780, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x031a71b0, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x031a71f8, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(
    0x031a9314,
    (&construct0<
        212u, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 0, 0x1028d6a0u},
        CtorStep{CtorOp::Call0, 28, 0x031a8374u}, CtorStep{CtorOp::Call0, 116, 0x03870870u},
        CtorStep{CtorOp::StoreU32, 128, 0x1028d678u}, CtorStep{CtorOp::StoreU32, 124, 0x00000000u},
        CtorStep{CtorOp::StoreSelfPtr, 136, 132u}, CtorStep{CtorOp::StoreU32, 140, 0x00000000u},
        CtorStep{CtorOp::StoreSelfPtr, 132, 132u}, CtorStep{CtorOp::StoreU32, 144, 0xffffffffu},
        CtorStep{CtorOp::Call0, 148, 0x030bb49cu}, CtorStep{CtorOp::StoreU32, 208, 0x00000000u}>));
BOTW_EXPORT(
    0x031ac28c,
    (&construct1<
        120u, CtorStep{CtorOp::CallArg, 0, 0x0379468cu, 1u},
        CtorStep{CtorOp::StoreU32, 12, 0x1028e108u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 44, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 56, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 60, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 48, 0x00000000u}, CtorStep{CtorOp::StoreU32, 52, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 64, 0x00000000u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 68, 0x10263a00u}, CtorStep{CtorOp::StoreU32, 72, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 76, 0x10263a00u}, CtorStep{CtorOp::StoreU32, 80, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 84, 0x10263a00u}, CtorStep{CtorOp::StoreU32, 88, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 92, 0x10263a00u}, CtorStep{CtorOp::StoreU32, 96, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 100, 0x00000000u}, CtorStep{CtorOp::StoreU32, 108, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 112, 0x00000000u}, CtorStep{CtorOp::StoreU32, 104, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 116,
                 0x00000000u}>)); // ksys::eft::EmitEffectLoopAction::EmitEffectLoopAction
BOTW_EXPORT(0x031c5b50, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x031c759c, (&construct0<76u, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 72, 0x10290b48u},
                                     CtorStep{CtorOp::Call0, 20, 0x037e5ec0u},
                                     CtorStep{CtorOp::StoreU32, 68, 0x00000000u}>));
BOTW_EXPORT(0x031d0740, (&construct1<24u, CtorStep{CtorOp::StoreU32, 20, 0x10291a18u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreArgU32, 0, 1u}>));
BOTW_EXPORT(0x031f5ef4, (&construct0<384u, CtorStep{CtorOp::VecCtor, 0, 3u, 24u, 0x031f6898u},
                                     CtorStep{CtorOp::VecCtor, 72, 3u, 104u, 0x031f6908u}>));
BOTW_EXPORT(0x031f6908, (&construct0<104u, CtorStep{CtorOp::VecCtor, 0, 4u, 24u, 0x031f6898u},
                                     CtorStep{CtorOp::StoreU32, 100, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 96, 0x10263a00u}>));
BOTW_EXPORT(
    0x031fa100,
    (&construct1<
        1000u, CtorStep{CtorOp::CallArg, 0, 0x0309b964u, 1u},
        CtorStep{CtorOp::StoreU32, 0, 0x10295e78u}, CtorStep{CtorOp::StoreU32, 896, 0x10295fe0u},
        CtorStep{CtorOp::Call0, 904, 0x031faf58u}, CtorStep{CtorOp::StoreU32, 976, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 980, 0x00000000u}, CtorStep{CtorOp::StoreU32, 972, 0x00000002u},
        CtorStep{CtorOp::StoreU32, 968, 0x00000002u}, CtorStep{CtorOp::StoreU8, 985, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 984, 0x00000000u}, CtorStep{CtorOp::StoreU32, 988, 0x10295de8u},
        CtorStep{CtorOp::StoreU32, 992, 0x00000000u}>));
BOTW_EXPORT(0x031feac4, (&construct0<184u, CtorStep{CtorOp::VecCtor, 16, 2u, 80u, 0x031ff930u},
                                     CtorStep{CtorOp::StoreU8, 176, 0x00000000u}>));
BOTW_EXPORT(0x032003c8, (&construct0<84u, CtorStep{CtorOp::VecCtor, 0, 1u, 84u, 0x031ffca8u}>));
BOTW_EXPORT(0x03205db0, (&construct0<16u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x0322e520, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x0324d12c, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x032a9fb0, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x032f0f2c, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0xffffffffu}>));
BOTW_EXPORT(0x032f0f68, (&construct0<16u, CtorStep{CtorOp::StoreU32, 0, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(0x03300118, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x03377bc8, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x033abbac, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x033c1974, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x033d2a20, (&construct1<4u, CtorStep{CtorOp::StoreArgU32, 0, 1u}>));
BOTW_EXPORT(0x033d2b24, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x033dea00, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x033f8c14, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(
    0x0340ba68,
    (&construct0<
        32u, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x0340bcc4, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x0340c294, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x0341a864, (&construct0<112u, CtorStep{CtorOp::Call0, 0, 0x030defd8u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x102c1394u},
                                     CtorStep{CtorOp::Call1Const, 0, 0x030df228u, 0x00000001u}>));
BOTW_EXPORT(0x0341a8c4, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x0341b83c, (&construct1<4u, CtorStep{CtorOp::StoreArgU32, 0, 1u}>));
BOTW_EXPORT(0x03420860, (&construct0<8u, CtorStep{CtorOp::Call0, 0, 0x0396bd98u}>));
BOTW_EXPORT(0x034208a8, (&construct1<8u, CtorStep{CtorOp::CallArg, 0, 0x0396bdd8u, 1u}>));
BOTW_EXPORT(0x03424b9c, (&construct0<32u, CtorStep{CtorOp::StoreU8, 28, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x102c360cu},
                                     CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x00000000u}>));
BOTW_EXPORT(0x0342a19c, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x0342bb50, (&construct0<76u, CtorStep{CtorOp::StoreU8, 73, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 72, 0x00000000u}>));
BOTW_EXPORT(0x034300b4, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x03430524, (&construct0<16u, CtorStep{CtorOp::Call0, 0, 0x03acfe58u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x102c4ae4u}>));
BOTW_EXPORT(
    0x03430d58,
    (&construct0<140u, CtorStep{CtorOp::StoreU32, 0, 0x102c5b34u},
                 CtorStep{CtorOp::Call0, 20, 0x037e05d0u}, CtorStep{CtorOp::Call0, 36, 0x037e5ec0u},
                 CtorStep{CtorOp::Call0, 84, 0x037e5ec0u},
                 CtorStep{CtorOp::StoreU32, 136, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 132, 0x00000000u}>));
BOTW_EXPORT(0x034433e4, (&construct0<28u, CtorStep{CtorOp::Call0, 0, 0x03ad4ed0u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x102c6d4cu}>));
BOTW_EXPORT(0x0344372c, (&construct0<360u, CtorStep{CtorOp::VecCtor, 0, 5u, 72u, 0x0344363cu}>));
BOTW_EXPORT(0x034437f8, (&construct0<32u, CtorStep{CtorOp::VecCtor, 0, 2u, 16u, 0x03443784u}>));
BOTW_EXPORT(0x03443980, (&construct0<384u, CtorStep{CtorOp::VecCtor, 0, 4u, 96u, 0x03443850u}>));
BOTW_EXPORT(0x034439d8, (&construct0<1536u, CtorStep{CtorOp::VecCtor, 0, 4u, 384u, 0x03443980u}>));
BOTW_EXPORT(0x0345b508, (&construct0<12u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x102c85f8u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x0345dee0, (&construct1<16u, CtorStep{CtorOp::CallArg, 0, 0x034619f0u, 1u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102c8768u}>));
BOTW_EXPORT(0x0345fd30, (&construct1<16u, CtorStep{CtorOp::CallArg, 0, 0x034619f0u, 1u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102c8928u}>));
BOTW_EXPORT(0x034619f0, (&construct1<16u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102c8a5cu},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x03462124, (&construct1<16u, CtorStep{CtorOp::CallArg, 0, 0x034619f0u, 1u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102c8aecu}>));
BOTW_EXPORT(0x03463c90, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x03473130, (&construct0<12u, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x03490ea0, (&construct6<144u, CtorStep{CtorOp::CallArgs, 0, 0x034930b4u, 5u, 2u},
                                     CtorStep{CtorOp::StoreArgU32, 140, 2u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x102c9d8cu},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102c9d04u}>));
BOTW_EXPORT(0x0349151c, (&construct6<144u, CtorStep{CtorOp::CallArgs, 0, 0x034930b4u, 5u, 2u},
                                     CtorStep{CtorOp::StoreArgU32, 140, 2u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x102c9f20u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102c9e98u}>));
BOTW_EXPORT(0x034917c8, (&construct6<144u, CtorStep{CtorOp::CallArgs, 0, 0x034930b4u, 5u, 2u},
                                     CtorStep{CtorOp::StoreArgU32, 140, 2u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x102c9fe8u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102c9f60u}>));
BOTW_EXPORT(0x03491b70, (&construct6<144u, CtorStep{CtorOp::CallArgs, 0, 0x034930b4u, 5u, 2u},
                                     CtorStep{CtorOp::StoreArgU32, 140, 2u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x102ca0b0u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102ca028u}>));
BOTW_EXPORT(0x0349bcac, (&construct0<824u, CtorStep{CtorOp::Call0, 0, 0x03ad417cu},
                                     CtorStep{CtorOp::StoreU32, 32, 0x102cae44u},
                                     CtorStep{CtorOp::Call0, 36, 0x0349ac08u},
                                     CtorStep{CtorOp::StoreU32, 820, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 816, 0x00000000u}>));
BOTW_EXPORT(0x0349e9f8, (&construct6<144u, CtorStep{CtorOp::CallArgs, 0, 0x034930b4u, 5u, 2u},
                                     CtorStep{CtorOp::StoreArgU32, 140, 2u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x102caf8cu},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102caf04u}>));
BOTW_EXPORT(0x0349ebac, (&construct1<16u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102cafacu},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x034a6764, (&construct1<4u, CtorStep{CtorOp::StoreArgU32, 0, 1u}>));
BOTW_EXPORT(0x034a8edc, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x034a8f24, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x034a8f6c, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x034a8fb4, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x034a8ffc, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x034aa838, (&construct6<144u, CtorStep{CtorOp::CallArgs, 0, 0x034930b4u, 5u, 2u},
                                     CtorStep{CtorOp::StoreArgU32, 140, 2u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x102cb6a0u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102cb618u}>));
BOTW_EXPORT(0x034aae34, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x102cb6c8u}>));
BOTW_EXPORT(
    0x034ad1a0,
    (&construct1<20u, CtorStep{CtorOp::StoreU32, 0, 0x102cb938u},
                 CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreArgU32, 12, 1u},
                 CtorStep{CtorOp::StoreU32, 16, 0x00000001u}>));
BOTW_EXPORT(0x034b8b10, (&construct0<16u, CtorStep{CtorOp::Call0, 0, 0x03acfe58u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x102cbf44u}>));
BOTW_EXPORT(0x034b8c1c, (&construct0<440u, CtorStep{CtorOp::Call0, 0, 0x03ad348cu},
                                     CtorStep{CtorOp::Call0, 396, 0x03ad417cu},
                                     CtorStep{CtorOp::StoreU32, 428, 0x102cbfd4u},
                                     CtorStep{CtorOp::StoreU32, 436, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 432, 0x00000000u}>));
BOTW_EXPORT(0x034ba450,
            (&constructWithValue<112u, 0x034d7d84u, 0u, CtorStep{CtorOp::StoreU32, 0, 0x102cc268u},
                                 CtorStep{CtorOp::StoreU32, 4, 0x102cc2e8u}>));
BOTW_EXPORT(0x034c83b8, (&construct0<20u, CtorStep{CtorOp::Call0, 0, 0x03acfe58u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x102cc7ccu}>));
BOTW_EXPORT(0x034c883c, (&construct0<748u, CtorStep{CtorOp::Call0, 0, 0x03ad4ed0u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x102cc934u},
                                     CtorStep{CtorOp::VecCtor, 28, 36u, 20u, 0x034c83b8u}>));
BOTW_EXPORT(0x034c88a8, (&construct0<704u, CtorStep{CtorOp::Call0, 0, 0x03ad4ed0u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x102cc97cu},
                                     CtorStep{CtorOp::VecCtor, 28, 12u, 56u, 0x034c8450u}>));
BOTW_EXPORT(0x034c9768, &construct_034c9768);
BOTW_EXPORT(0x034cc1b8, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x034cecbc, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x034cf37c, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x034d1614, (&construct3<68u, CtorStep{CtorOp::CallArgs, 0, 0x034d1090u, 3u},
                                     CtorStep{CtorOp::StoreU32, 64, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x102cd310u}>));
BOTW_EXPORT(
    0x034d3ef0,
    (&construct0<
        336u, CtorStep{CtorOp::StoreU32, 0, 0x102cd7a4u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::PtrArray, 4, 64u},
        CtorStep{CtorOp::Call0, 272, 0x030bb49cu}, CtorStep{CtorOp::StoreU32, 332, 0x00000000u}>));
BOTW_EXPORT(0x034d6b90, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x034d93c8, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x034d9418,
            (&construct3<
                16u, CtorStep{CtorOp::StoreArgU32, 4, 1u}, CtorStep{CtorOp::StoreArgU8, 12, 3u},
                CtorStep{CtorOp::StoreU32, 0, 0x102cda18u}, CtorStep{CtorOp::StoreArgU32, 8, 2u}>));
BOTW_EXPORT(0x034d98f8, (&construct1<12u, CtorStep{CtorOp::StoreArgU32, 4, 1u},
                                     CtorStep{CtorOp::StoreU8, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x102cda58u}>));
BOTW_EXPORT(0x034d9c98, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 4, 1u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x102cda98u}>));
BOTW_EXPORT(
    0x034da890,
    (&construct0<
        32u, CtorStep{CtorOp::StoreU32, 0, 0x102cdbb8u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 30, 0x00000000u}, CtorStep{CtorOp::StoreU8, 31, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 29, 0x00000000u}, CtorStep{CtorOp::StoreU8, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}>));
BOTW_EXPORT(0x034ddeec, (&construct0<32u, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x102ce108u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 24, 0x00000000u}>));
BOTW_EXPORT(0x034de380, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(
    0x034eb214,
    (&construct0<
        44u, CtorStep{CtorOp::Call0, 0, 0x037e591cu}, CtorStep{CtorOp::StoreU32, 0, 0x102cf76cu},
        CtorStep{CtorOp::StoreU32, 24, 0x102cf7dcu}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x00000000u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u}>));
BOTW_EXPORT(
    0x034eb744,
    (&construct0<
        28u, CtorStep{CtorOp::StoreU32, 24, 0x102cf7f0u},
        CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u}>));
BOTW_EXPORT(
    0x034ebb70,
    (&construct0<
        32u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x10263910u}, CtorStep{CtorOp::StoreU32, 24, 0x10263a00u}>));
BOTW_EXPORT(
    0x034ebc10,
    (&construct0<
        28u, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x102cf824u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x10263910u}, CtorStep{CtorOp::StoreU32, 16, 0x10263a00u}>));
BOTW_EXPORT(0x034efce4, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(
    0x034fab58,
    (&construct0<
        28u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}, CtorStep{CtorOp::StoreU8, 1, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 2, 0x00000001u}, CtorStep{CtorOp::StoreU32, 24, 0x102d095cu},
        CtorStep{CtorOp::StoreU32, 8, 0x10263910u}, CtorStep{CtorOp::StoreU32, 4, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(0x034fc358, (&construct0<16u, CtorStep{CtorOp::StoreU32, 8, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102d09d4u},
                                     CtorStep{CtorOp::StoreU32, 0, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 4, 0xffffffffu}>));
BOTW_EXPORT(0x03552dfc, (&construct0<40u, CtorStep{CtorOp::VecCtor, 0, 2u, 20u, 0x0355233cu}>));
BOTW_EXPORT(0x0355624c, (&construct0<60u, CtorStep{CtorOp::VecCtor, 0, 3u, 20u, 0x03556240u}>));
BOTW_EXPORT(0x03557ce4, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(
    0x03558780,
    (&construct0<
        120u, CtorStep{CtorOp::StoreU32, 0, 0x102e1f64u}, CtorStep{CtorOp::Call0, 4, 0x0378c550u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::Call0, 16, 0x030bb49cu},
        CtorStep{CtorOp::StoreU32, 80, 0x00000000u}, CtorStep{CtorOp::StoreU32, 76, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 84, 0x00000000u},
        CtorStep{CtorOp::VecCtor, 88, 4u, 8u, 0x03559e8cu}>));
BOTW_EXPORT(0x0355ff74, (&construct0<120u, CtorStep{CtorOp::Call0, 0, 0x0357fedcu},
                                     CtorStep{CtorOp::StoreU32, 116, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 108, 0x102e2fc8u},
                                     CtorStep{CtorOp::StoreU32, 112, 0x00000000u}>));
BOTW_EXPORT(0x03565270, (&construct0<24u, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x03565368, (&construct0<48u, CtorStep{CtorOp::VecCtor, 0, 2u, 24u, 0x03565270u}>));
BOTW_EXPORT(0x0356a50c, (&construct0<24u, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x0356a670, (&construct0<48u, CtorStep{CtorOp::VecCtor, 0, 2u, 24u, 0x0356a50cu}>));
BOTW_EXPORT(0x0356cc34, (&construct0<240u, CtorStep{CtorOp::VecCtor, 0, 15u, 16u, 0x0356cbc4u}>));
BOTW_EXPORT(0x03576600, (&construct0<72u, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 68, 0x102e4360u},
                                     CtorStep{CtorOp::Call0, 20, 0x037e5ec0u}>));
BOTW_EXPORT(0x0357791c, (&construct0<20u, CtorStep{CtorOp::StoreU32, 0, 0x102e4f88u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x0357f4bc, (&construct0<80u, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 76, 0x102e5324u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::Call0, 16, 0x030bb49cu}>));
BOTW_EXPORT(0x0358a434, (&construct0<64u, CtorStep{CtorOp::Call0, 0, 0x03bb472cu},
                                     CtorStep{CtorOp::StoreU32, 4, 0x102e5ef0u},
                                     CtorStep{CtorOp::Call0, 0, 0x03bb47a0u}>));
BOTW_EXPORT(
    0x035967e0,
    (&construct0<80u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u},
                 CtorStep{CtorOp::StoreSelfPtr, 8, 4u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                 CtorStep{CtorOp::StoreSelfPtr, 4, 4u}, CtorStep{CtorOp::StoreU32, 16, 0xffffffffu},
                 CtorStep{CtorOp::Call0, 20, 0x030bb49cu}>));
BOTW_EXPORT(
    0x03596b2c,
    (&construct1<
        1340u, CtorStep{CtorOp::CallArg, 0, 0x03795650u, 1u},
        CtorStep{CtorOp::StoreU32, 232, 0x102e7808u}, CtorStep{CtorOp::StoreU32, 0, 0x102e7ca8u},
        CtorStep{CtorOp::StoreU32, 240, 0x102e7cb8u}, CtorStep{CtorOp::StoreU32, 236, 0x102e7cd0u},
        CtorStep{CtorOp::StoreU32, 268, 0x0000000fu}, CtorStep{CtorOp::StoreU32, 124, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 128, 0x00000000u}>));
BOTW_EXPORT(
    0x035a1880,
    (&construct0<
        176u, CtorStep{CtorOp::StoreU32, 172, 0x102e92f0u}, CtorStep{CtorOp::Call0, 0, 0x030bb49cu},
        CtorStep{CtorOp::Call0, 60, 0x03a83618u}, CtorStep{CtorOp::Call0, 104, 0x03a83618u},
        CtorStep{CtorOp::StoreU32, 148, 0x00000000u}, CtorStep{CtorOp::StoreU32, 156, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 152, 0x00000000u}, CtorStep{CtorOp::StoreU32, 168, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 164, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 160, 0x00000000u}>));
BOTW_EXPORT(0x035bc6d4, (&construct1<4u, CtorStep{CtorOp::StoreArgU32, 0, 1u}>));
BOTW_EXPORT(0x035bcd28, (&construct0<1128u, CtorStep{CtorOp::VecCtor, 0, 47u, 24u, 0x035bcc98u}>));
BOTW_EXPORT(0x035bcd80, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x035bcf3c, (&construct0<3008u, CtorStep{CtorOp::VecCtor, 0, 47u, 64u, 0x035bcdbcu}>));
BOTW_EXPORT(0x035bcf94, (&construct0<4u, CtorStep{CtorOp::StoreU8, 2, 0x00000000u}>));
BOTW_EXPORT(0x035bcfd0, (&construct0<188u, CtorStep{CtorOp::VecCtor, 0, 47u, 4u, 0x035bcf94u}>));
BOTW_EXPORT(0x035bf4f4, (&construct0<2536u, CtorStep{CtorOp::StoreU32, 2532, 0x102e9954u},
                                     CtorStep{CtorOp::VecCtor, 0, 3u, 840u, 0x035bf3b4u},
                                     CtorStep{CtorOp::StoreU32, 2520, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 2528, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 2524, 0xffffffffu}>));
BOTW_EXPORT(
    0x035c60fc,
    (&construct1<
        48u, CtorStep{CtorOp::StoreArgU32, 4, 1u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 0, 0x102e9b98u}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 44, 0x00000000u}>));
BOTW_EXPORT(
    0x035c619c,
    (&construct2<12u, CtorStep{CtorOp::StoreArgU32, 8, 2u}, CtorStep{CtorOp::StoreArgU32, 4, 1u},
                 CtorStep{CtorOp::StoreU32, 0, 0x102e9ba8u}>));
BOTW_EXPORT(
    0x035c61fc,
    (&construct2<12u, CtorStep{CtorOp::StoreArgU32, 8, 2u}, CtorStep{CtorOp::StoreArgU32, 4, 1u},
                 CtorStep{CtorOp::StoreU32, 0, 0x102e9bb8u}>));
BOTW_EXPORT(
    0x035c625c,
    (&construct2<12u, CtorStep{CtorOp::StoreArgU32, 8, 2u}, CtorStep{CtorOp::StoreArgU32, 4, 1u},
                 CtorStep{CtorOp::StoreU32, 0, 0x102e9bc8u}>));
BOTW_EXPORT(0x035c62bc,
            (&construct3<
                16u, CtorStep{CtorOp::StoreArgU32, 4, 1u}, CtorStep{CtorOp::StoreArgU32, 12, 3u},
                CtorStep{CtorOp::StoreU32, 0, 0x102e9bd8u}, CtorStep{CtorOp::StoreArgU32, 8, 2u}>));
BOTW_EXPORT(
    0x035c632c,
    (&construct2<12u, CtorStep{CtorOp::StoreArgU32, 8, 2u}, CtorStep{CtorOp::StoreArgU32, 4, 1u},
                 CtorStep{CtorOp::StoreU32, 0, 0x102e9be8u}>));
BOTW_EXPORT(0x035cf308, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x035cfbf8, (&construct0<3296u, CtorStep{CtorOp::VecCtor, 0, 8u, 412u, 0x035cf94cu}>));
BOTW_EXPORT(0x035cfc50, (&construct0<4544u, CtorStep{CtorOp::VecCtor, 0, 8u, 568u, 0x035cfaccu}>));
BOTW_EXPORT(0x035d2b44, &construct_035d2b44);
BOTW_EXPORT(0x035d5cdc, (&construct0<24u, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x102ed448u}>));
BOTW_EXPORT(0x035ebbcc, (&construct0<20u, CtorStep{CtorOp::Call0, 0, 0x03a3c554u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x102f2a1cu}>));
BOTW_EXPORT(0x035ec7f4, (&construct0<452u, CtorStep{CtorOp::Call0, 0, 0x0360589cu},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102f2c28u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x102f3030u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x102f3020u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x102f3048u},
                                     CtorStep{CtorOp::StoreU32, 448, 0x00000000u}>));
BOTW_EXPORT(0x035ed638, (&construct0<448u, CtorStep{CtorOp::Call0, 0, 0x0360589cu},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102f31e0u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x102f35d8u},
                                     CtorStep{CtorOp::StoreU32, 168, 0x102f35e8u},
                                     CtorStep{CtorOp::StoreU32, 164, 0x102f3600u}>));
BOTW_EXPORT(0x035ee368, (&construct0<36u, CtorStep{CtorOp::StoreU8, 20, 0x00000001u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x102f3650u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 32, 0x00000000u}>));
BOTW_EXPORT(0x03600178, (&construct0<72u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 68, 0x102f7d68u},
                                     CtorStep{CtorOp::Call1Const, 8, 0x04211384u, 0x00000030u},
                                     CtorStep{CtorOp::VecCtor, 8, 4u, 12u, 0x036011b0u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 64, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 56, 0x00000000u}>));
BOTW_EXPORT(0x036011b0, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(
    0x036012a8,
    (&construct0<
        548u, CtorStep{CtorOp::Call0, 0, 0x0360589cu}, CtorStep{CtorOp::StoreU32, 12, 0x102f7f48u},
        CtorStep{CtorOp::StoreU32, 16, 0x102f8340u}, CtorStep{CtorOp::StoreU32, 168, 0x102f8350u},
        CtorStep{CtorOp::StoreU32, 164, 0x102f8368u}, CtorStep{CtorOp::StoreU8, 456, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 448, 0x00000000u}, CtorStep{CtorOp::StoreU32, 452, 0x00000000u},
        CtorStep{CtorOp::Call0, 460, 0x03600178u}, CtorStep{CtorOp::StoreU32, 544, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 532, 0x0000001du}, CtorStep{CtorOp::StoreU32, 540, 0x00000003u},
        CtorStep{CtorOp::StoreU32, 536, 0x0000001du}>));
BOTW_EXPORT(0x03604b14, (&construct0<8u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0xffffffffu}>));
BOTW_EXPORT(0x0360c47c, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x102fa198u}>));
BOTW_EXPORT(0x03618044, (&construct0<80u, CtorStep{CtorOp::StoreU8, 16, 0x00000001u},
                                     CtorStep{CtorOp::Call0, 20, 0x030bb49cu}>));
BOTW_EXPORT(0x0361a3f4, (&construct0<28u, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(
    0x0361ccdc,
    (&construct0<
        768u, CtorStep{CtorOp::StoreU8, 22, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 21, 0x00000000u}, CtorStep{CtorOp::StoreU32, 0, 0x102fc26cu},
        CtorStep{CtorOp::StoreU8, 20, 0x00000000u}, CtorStep{CtorOp::Call0, 24, 0x03a7e38cu},
        CtorStep{CtorOp::Call0, 184, 0x03a75964u}, CtorStep{CtorOp::Call0, 248, 0x03a7732cu},
        CtorStep{CtorOp::Call0, 592, 0x030c0928u}, CtorStep{CtorOp::StoreU32, 744, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 752, 0x00000000u}, CtorStep{CtorOp::StoreU32, 748, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 756, 0x00000000u}, CtorStep{CtorOp::StoreU8, 764, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 760, 0x00000000u}>));
BOTW_EXPORT(
    0x0361dd24,
    (&construct0<
        48u, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 0, 0x102fc3ecu}, CtorStep{CtorOp::StoreU32, 28, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 44, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0xffffffffu}>));
BOTW_EXPORT(0x03621ae0, (&construct0<16u, CtorStep{CtorOp::StoreU32, 0, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(0x03621bd4, (&construct0<304u, CtorStep{CtorOp::VecCtor, 0, 4u, 76u, 0x0361f348u}>));
BOTW_EXPORT(
    0x03622ef0,
    (&construct0<
        292u, CtorStep{CtorOp::StoreU8, 19, 0x00000001u},
        CtorStep{CtorOp::StoreU8, 16, 0x00000001u}, CtorStep{CtorOp::StoreU8, 18, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x102fcb18u}, CtorStep{CtorOp::StoreU8, 17, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::PtrArray, 24, 16u},
        CtorStep{CtorOp::VecCtor, 100, 16u, 12u, 0x03623e0cu}>));
BOTW_EXPORT(0x03623e0c, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x102fcb18u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x102fcb18u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x102fcb18u}>));
BOTW_EXPORT(0x03623fc4, (&construct7<168u, CtorStep{CtorOp::CallArgs, 0, 0x030a8440u, 6u, 3u},
                                     CtorStep{CtorOp::StoreArgU32, 156, 3u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102fcdd0u},
                                     CtorStep{CtorOp::StoreU8, 164, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 160, 0x00000000u}>));
BOTW_EXPORT(0x03624dc0, (&construct7<196u, CtorStep{CtorOp::CallArgs, 0, 0x030a5b2cu, 6u, 3u},
                                     CtorStep{CtorOp::StoreArgU32, 184, 3u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x102fcf0cu},
                                     CtorStep{CtorOp::StoreU8, 192, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 188, 0x00000000u}>));
BOTW_EXPORT(
    0x03625898,
    (&construct0<
        60u, CtorStep{CtorOp::StoreU32, 0, 0x102fcff4u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 8, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 4, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 20, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 48, 0x00000000u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 56, 0x00000001u}, CtorStep{CtorOp::StoreU32, 44, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 40, 0x00000000u}, CtorStep{CtorOp::StoreU32, 52, 0x00000000u}>));
BOTW_EXPORT(0x03625fa0, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x102fd0ccu}>));
BOTW_EXPORT(0x036260c8, (&construct0<28u, CtorStep{CtorOp::Call0, 0, 0x03625ca4u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x102fd164u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x00000000u}>));
BOTW_EXPORT(0x03626504, (&construct1<32u, CtorStep{CtorOp::Call0, 0, 0x036260c8u},
                                     CtorStep{CtorOp::StoreArgU32, 28, 1u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x102fd1c4u}>));
BOTW_EXPORT(0x03626cb0, (&construct1<64u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x102fd2b4u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::CallArg, 8, 0x030de860u, 1u}>));
BOTW_EXPORT(0x03626d40, (&construct1<64u, CtorStep{CtorOp::StoreArgU8, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x102fd2b4u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::CallArg, 8, 0x030de8e4u, 1u}>));
BOTW_EXPORT(0x03626dc8, (&construct2<64u, CtorStep{CtorOp::StoreArgU8, 0, 2u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x102fd2b4u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::CallArgs, 8, 0x030de95cu, 2u}>));
BOTW_EXPORT(0x03626e60, (&construct3<64u, CtorStep{CtorOp::StoreArgU8, 0, 3u},
                                     CtorStep{CtorOp::StoreU32, 60, 0x102fd2b4u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::CallArgs, 8, 0x030de9e8u, 3u}>));
BOTW_EXPORT(
    0x036270dc,
    (&construct3<12u, CtorStep{CtorOp::StoreArgU32, 4, 1u}, CtorStep{CtorOp::StoreArgU8, 0, 3u},
                 CtorStep{CtorOp::StoreArgU32, 8, 2u}>));
BOTW_EXPORT(0x03629268, (&construct0<8u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x102fd3e4u}>));
BOTW_EXPORT(0x0362937c, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x102fd404u}>));
BOTW_EXPORT(0x036293f8, (&construct0<24u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x102fd414u},
                                     CtorStep{CtorOp::StoreU8, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(
    0x0365ce08,
    (&construct0<
        124u, CtorStep{CtorOp::Call0, 0, 0x03670ef0u}, CtorStep{CtorOp::StoreU32, 8, 0x1030155cu},
        CtorStep{CtorOp::StoreU32, 12, 0x103015c4u}, CtorStep{CtorOp::Call0, 20, 0x03793f2cu},
        CtorStep{CtorOp::Call0, 56, 0x03793f2cu}, CtorStep{CtorOp::Call0, 0, 0x0365cd68u}>));
BOTW_EXPORT(
    0x0365dfb4,
    (&construct0<
        24u, CtorStep{CtorOp::StoreU32, 0, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU8, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 4, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x0367acf4, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x0367bdd8, (&construct0<16u, CtorStep{CtorOp::Call0, 0, 0x03acfe58u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x10302fb0u}>));
BOTW_EXPORT(0x0369f328, (&construct0<28u, CtorStep{CtorOp::Call0, 0, 0x0369fff8u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x0000000au},
                                     CtorStep{CtorOp::StoreU32, 16, 0x103046fcu},
                                     CtorStep{CtorOp::StoreU8, 24, 0x00000000u}>));
BOTW_EXPORT(0x0369fe9c, (&construct0<20u, CtorStep{CtorOp::Call0, 0, 0x0369fff8u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x103047a8u}>));
BOTW_EXPORT(0x036a0504, (&construct0<24u, CtorStep{CtorOp::Call0, 0, 0x0369fff8u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x0000000au},
                                     CtorStep{CtorOp::StoreU32, 16, 0x103048ccu}>));
BOTW_EXPORT(0x036b791c, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x036cf360, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x036cf3fc, (&construct0<96u, CtorStep{CtorOp::VecCtor, 0, 6u, 16u, 0x036cf39cu}>));
BOTW_EXPORT(0x036cf454, (&construct0<264u, CtorStep{CtorOp::VecCtor, 0, 6u, 44u, 0x03a83618u}>));
BOTW_EXPORT(0x036cf4b8, (&construct0<12u, CtorStep{CtorOp::Call0, 0, 0x03b24510u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x10305d3cu}>));
BOTW_EXPORT(0x036cf50c, (&construct0<48u, CtorStep{CtorOp::VecCtor, 0, 4u, 12u, 0x036cf4b8u}>));
BOTW_EXPORT(0x036cf564, (&construct0<768u, CtorStep{CtorOp::VecCtor, 0, 16u, 48u, 0x036cf50cu}>));
BOTW_EXPORT(0x036dd14c, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x036e6d24, (&construct0<6152u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::VecCtor, 4, 512u, 12u, 0x036efd10u},
                                     CtorStep{CtorOp::StoreU32, 6148, 0x00000000u}>));
BOTW_EXPORT(0x036ef550, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(
    0x03713670,
    (&construct2<12u, CtorStep{CtorOp::StoreArgU32, 0, 1u}, CtorStep{CtorOp::StoreArgU32, 4, 2u},
                 CtorStep{CtorOp::StoreU32, 8, 0xffffffffu}>));
BOTW_EXPORT(0x03719cc4, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x1030b4b8u}>));
BOTW_EXPORT(0x0371b588, (&construct0<20u, CtorStep{CtorOp::Call0, 0, 0x03acfe58u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x1030b754u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x10263a00u}>));
BOTW_EXPORT(0x03722a58, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x037718a0, (&construct0<20u, CtorStep{CtorOp::Call0, 0, 0x03acfe58u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x1030f028u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x10263a00u}>));
BOTW_EXPORT(0x0377a040, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x0378888c, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x037888c8, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x03788910, (&construct0<128u, CtorStep{CtorOp::StoreU8, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x03788e30, (&construct0<12u, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x0378c550, (&construct0<8u, CtorStep{CtorOp::StoreU8, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x0378cbfc, (&construct0<604u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::Call1Const, 12, 0x0394798cu, 0x00000000u},
                                     CtorStep{CtorOp::Call0, 544, 0x030bb49cu}>));
BOTW_EXPORT(0x0378d794, (&construct0<72u, CtorStep{CtorOp::Call0, 0, 0x030bb49cu},
                                     CtorStep{CtorOp::StoreU32, 60, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 64, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 68, 0x00000000u}>));
BOTW_EXPORT(0x0378dca0, (&construct0<12u, CtorStep{CtorOp::StoreU8, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x03790cdc, (&construct0<24u, CtorStep{CtorOp::Call1Const, 0, 0x04211384u, 0x00000018u},
                                     CtorStep{CtorOp::VecCtor, 0, 2u, 12u, 0x03790c74u}>));
BOTW_EXPORT(0x037921c4, (&construct0<28u, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x10319d00u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(0x0379468c, (&construct1<16u, CtorStep{CtorOp::CallArg, 0, 0x030e9980u, 1u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x10319db0u}>));
BOTW_EXPORT(0x037b37ac, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x037b3974, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x037b4f54, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x10263a00u}>));
BOTW_EXPORT(0x037b9d80, (&construct0<68u, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::Call0, 20, 0x037e5ec0u}>));
BOTW_EXPORT(0x037c9b7c, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x037d4c50, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x1031d634u}>));
BOTW_EXPORT(0x037d688c, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x1031d65cu}>));
BOTW_EXPORT(
    0x037d6ef4,
    (&construct7<
        304u, CtorStep{CtorOp::CallArgs, 0, 0x030bbb3cu, 7u},
        CtorStep{CtorOp::StoreU32, 12, 0x1031d85cu}, CtorStep{CtorOp::StoreU8, 152, 0x00000006u},
        CtorStep{CtorOp::StoreU32, 164, 0x00000000u}, CtorStep{CtorOp::StoreU32, 156, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 160, 0x00000000u}, CtorStep{CtorOp::StoreU32, 168, 0x00000003u},
        CtorStep{CtorOp::CallArg, 172, 0x03626cb0u, 2u},
        CtorStep{CtorOp::CallArg, 236, 0x03626cb0u, 2u},
        CtorStep{CtorOp::StoreU32, 300, 0x00000000u}>));
BOTW_EXPORT(0x037d7cf0, (&construct7<312u, CtorStep{CtorOp::CallArgs, 0, 0x037d6ef4u, 7u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x1031d9bcu},
                                     CtorStep{CtorOp::StoreU8, 304, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 308, 0xffffffffu}>));
BOTW_EXPORT(0x037d7f24, (&construct0<8u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x1031dad4u}>));
BOTW_EXPORT(0x037da610, (&construct0<32u, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 28, 0x1031e4e4u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(0x037dda70, (&construct0<48u, CtorStep{CtorOp::Call0, 0, 0x037e5ec0u},
                                     CtorStep{CtorOp::StoreU32, 44, 0x1031e554u}>));
BOTW_EXPORT(
    0x037e05d0,
    (&construct0<
        16u, CtorStep{CtorOp::StoreU8, 7, 0x00000001u}, CtorStep{CtorOp::StoreU8, 6, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 4, 0x00000001u}, CtorStep{CtorOp::StoreU32, 0, 0x1031e7d0u},
        CtorStep{CtorOp::StoreU8, 5, 0x00000001u}, CtorStep{CtorOp::StoreU32, 12, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 8, 0x10263a00u}>));
BOTW_EXPORT(0x037e5b5c, (&construct0<20u, CtorStep{CtorOp::StoreU32, 4, 0x00000001u},
                                     CtorStep{CtorOp::StoreU8, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x1031f314u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x10263a00u}>));
BOTW_EXPORT(
    0x037e5bfc,
    (&construct0<
        80u, CtorStep{CtorOp::Call0, 0, 0x037e5b5cu}, CtorStep{CtorOp::StoreU32, 60, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 64, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x1031ef48u},
        CtorStep{CtorOp::StoreU8, 22, 0x00000000u}, CtorStep{CtorOp::StoreU8, 28, 0x00000001u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU8, 27, 0x00000001u},
        CtorStep{CtorOp::StoreU8, 20, 0x00000000u}, CtorStep{CtorOp::StoreU8, 26, 0x00000001u},
        CtorStep{CtorOp::StoreU8, 24, 0x00000000u}, CtorStep{CtorOp::StoreU8, 25, 0x00000001u},
        CtorStep{CtorOp::StoreU32, 44, 0x00000000u}, CtorStep{CtorOp::StoreU8, 23, 0x00000001u},
        CtorStep{CtorOp::StoreU32, 68, 0x00000000u}, CtorStep{CtorOp::StoreU32, 52, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 21, 0x00000000u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 56, 0x00000000u}, CtorStep{CtorOp::StoreU32, 48, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x00000000u}, CtorStep{CtorOp::StoreU32, 76, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 72, 0x10263a00u}>));
BOTW_EXPORT(
    0x037e5cd4,
    (&construct3<
        80u, CtorStep{CtorOp::Call0, 0, 0x037e5b5cu}, CtorStep{CtorOp::StoreArgU8, 20, 3u},
        CtorStep{CtorOp::StoreU8, 24, 0x00000000u}, CtorStep{CtorOp::StoreU8, 23, 0x00000001u},
        CtorStep{CtorOp::StoreU32, 16, 0x1031ef48u}, CtorStep{CtorOp::StoreU8, 27, 0x00000001u},
        CtorStep{CtorOp::StoreU8, 22, 0x00000000u}, CtorStep{CtorOp::StoreU32, 48, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 68, 0x00000000u}, CtorStep{CtorOp::StoreU32, 56, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 21, 0x00000000u}, CtorStep{CtorOp::StoreU8, 28, 0x00000001u},
        CtorStep{CtorOp::StoreU8, 26, 0x00000001u}, CtorStep{CtorOp::StoreU32, 44, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 60, 0x00000000u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 64, 0x00000000u}, CtorStep{CtorOp::StoreArgU32, 32, 1u},
        CtorStep{CtorOp::StoreU32, 40, 0x00000000u}, CtorStep{CtorOp::StoreU32, 52, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 25, 0x00000001u}, CtorStep{CtorOp::StoreU32, 76, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 72, 0x10263a00u}, CtorStep{CtorOp::StoreArgU32, 4, 2u}>));
BOTW_EXPORT(0x037e5dd4, (&construct0<32u, CtorStep{CtorOp::Call0, 0, 0x037e5b5cu},
                                     CtorStep{CtorOp::StoreU32, 16, 0x1031ef78u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x10263a00u},
                                     CtorStep{CtorOp::StoreU32, 28, 0x00000000u}>));
BOTW_EXPORT(0x037e5e60, (&construct0<28u, CtorStep{CtorOp::Call0, 0, 0x037e5b5cu},
                                     CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x1031ef98u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(0x037e7e50, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x1031f4c4u},
                                     CtorStep{CtorOp::StoreU8, 4, 0x00000002u},
                                     CtorStep{CtorOp::Call1Const, 8, 0x04211384u, 0x00000004u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(0x037fc164, (&construct0<60u, CtorStep{CtorOp::Call0, 0, 0x04214a10u},
                                     CtorStep{CtorOp::StoreU32, 52, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x1032064cu},
                                     CtorStep{CtorOp::StoreU32, 56, 0x103206c4u}>));
BOTW_EXPORT(0x03809424, (&construct1<4u, CtorStep{CtorOp::StoreArgU32, 0, 1u}>));
BOTW_EXPORT(0x0380c9ec, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x0380ca5c, (&construct0<16u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x03814e08, (&construct0<12u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x10321ff8u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x0381502c, &construct_0381502c);
BOTW_EXPORT(
    0x0381f004,
    (&construct0<72u, CtorStep{CtorOp::StoreU32, 0, 0x10322ff4u},
                 CtorStep{CtorOp::Call0, 4, 0x03823044u}, CtorStep{CtorOp::Call0, 20, 0x0381f36cu},
                 CtorStep{CtorOp::StoreU32, 68, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 64, 0x00000000u}>));
BOTW_EXPORT(0x03823044, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103231f4u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(
    0x0382cbc8,
    (&construct0<
        40u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 8, 0x10263910u}, CtorStep{CtorOp::StoreU32, 12, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 16, 0x10263910u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u}>));
BOTW_EXPORT(0x0382cc8c, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x0382d418, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x038348bc, (&construct0<72u, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 68, 0x10324758u},
                                     CtorStep{CtorOp::Call0, 20, 0x037e5ec0u}>));
BOTW_EXPORT(0x038384c0, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x03839618, (&construct1<16u, CtorStep{CtorOp::StoreArgU32, 4, 1u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10325038u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(0x038400fc, (&construct0<32u, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10325ae4u},
                                     CtorStep{CtorOp::StoreU8, 24, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 28, 0x00000000u}>));
BOTW_EXPORT(
    0x03840420,
    (&construct0<
        24u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x10325c98u}, CtorStep{CtorOp::StoreU32, 12, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 8, 0x10263a00u}, CtorStep{CtorOp::StoreU32, 16, 0xffffffffu}>));
BOTW_EXPORT(0x0384b154, (&construct0<360u, CtorStep{CtorOp::VecCtor, 0, 9u, 40u, 0x0384b104u}>));
BOTW_EXPORT(0x0384ba98, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x0384be44, (&construct0<16u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::Call0, 4, 0x0378c550u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x03852f04, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x03859bf0, (&construct0<528u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 524, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 520, 0x00000000u}>));
BOTW_EXPORT(
    0x0385bcec,
    (&construct0<
        28u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 24, 0x00000000u}>));
BOTW_EXPORT(0x0385bd84, (&construct1<32u, CtorStep{CtorOp::CallArg, 0, 0x037b7cf0u, 1u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x103280f8u}>));
BOTW_EXPORT(0x0385f6b4, (&construct0<20u, CtorStep{CtorOp::StoreU32, 12, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x10263a00u}>));
BOTW_EXPORT(0x0385f724, (&construct0<324u, CtorStep{CtorOp::VecCtor, 0, 16u, 20u, 0x0385f6b4u}>));
BOTW_EXPORT(0x03865d10, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03961f08u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10328978u}>));
BOTW_EXPORT(0x0386621c, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03961f08u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10328b20u}>));
BOTW_EXPORT(0x03866908, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x039461dcu, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10328cd4u}>));
BOTW_EXPORT(0x03867d48, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x039461dcu, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10328e50u}>));
BOTW_EXPORT(0x0386c790, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x0386ce8c, (&construct1<212u, CtorStep{CtorOp::StoreU32, 4, 0xffffffffu},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103297b4u},
                                     CtorStep{CtorOp::Call0, 8, 0x030c174cu},
                                     CtorStep{CtorOp::CallArg, 192, 0x0396ae5cu, 1u}>));
BOTW_EXPORT(0x0386f460, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x0387f95c, (&construct0<72u, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 68, 0x1032b7e0u},
                                     CtorStep{CtorOp::Call0, 20, 0x037e5ec0u}>));
BOTW_EXPORT(0x0388e40c, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10263910u}>));
BOTW_EXPORT(0x0388e594, (&construct1<4u, CtorStep{CtorOp::StoreArgU32, 0, 1u}>));
BOTW_EXPORT(0x03890a40, (&construct0<12u, CtorStep{CtorOp::StoreU8, 9, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x038917d8, (&construct0<28u, CtorStep{CtorOp::StoreU32, 24, 0x1032dde0u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x00000000u}>));
BOTW_EXPORT(0x038920c8, (&construct0<16u, CtorStep{CtorOp::StoreU32, 0, 0x80000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x80000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000012u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(
    0x038922bc,
    (&construct0<
        24u, CtorStep{CtorOp::StoreU32, 0, 0x80000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u}>));
BOTW_EXPORT(0x03892720, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(
    0x0389c830,
    (&construct0<
        44u, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 0, 0x1032f910u}, CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u}>));
BOTW_EXPORT(0x038a04cc, (&construct0<16u, CtorStep{CtorOp::StoreU8, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x038a50fc, (&construct0<864u, CtorStep{CtorOp::VecCtor, 0, 4u, 188u, 0x038a5080u},
                                     CtorStep{CtorOp::StoreU8, 860, 0x00000000u}>));
BOTW_EXPORT(0x038ad250, (&construct0<656u, CtorStep{CtorOp::Call0, 0, 0x03a7e38cu},
                                     CtorStep{CtorOp::Call0, 160, 0x03a82f34u},
                                     CtorStep{CtorOp::StoreU32, 540, 0xffffffffu},
                                     CtorStep{CtorOp::Call0, 544, 0x038ea9ecu},
                                     CtorStep{CtorOp::Call1Const, 644, 0x04211384u, 0x0000000cu},
                                     CtorStep{CtorOp::StoreU32, 652, 0x00000000u}>));
BOTW_EXPORT(0x038b0428, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x10330dc4u}>));
BOTW_EXPORT(0x038b2f88, (&construct0<1652u, CtorStep{CtorOp::VecCtor, 0, 3u, 344u, 0x03a7732cu},
                                     CtorStep{CtorOp::VecCtor, 1032, 3u, 160u, 0x03a7e38cu},
                                     CtorStep{CtorOp::Call0, 1512, 0x03a75964u}>));
BOTW_EXPORT(0x038bf8d8, (&construct0<512u, CtorStep{CtorOp::StoreU32, 0, 0x10332194u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x0000007fu},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::Call0, 16, 0x03abd324u},
                                     CtorStep{CtorOp::StoreU32, 504, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 508, 0x00000003u}>));
BOTW_EXPORT(0x038c360c, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x038d0cf8, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x038d0d40, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x038d0d88, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x038d0dd0, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x038d0e18, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x038d1744, (&construct0<40u, CtorStep{CtorOp::Call0, 0, 0x037e591cu},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103328fcu},
                                     CtorStep{CtorOp::StoreU32, 24, 0x1033296cu},
                                     CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 32, 0x00000000u}>));
BOTW_EXPORT(0x038d3e30, (&construct0<40u, CtorStep{CtorOp::Call0, 0, 0x037e591cu},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10332e3cu},
                                     CtorStep{CtorOp::StoreU32, 24, 0x10332eacu},
                                     CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 32, 0x00000000u}>));
BOTW_EXPORT(0x038d497c, (&construct0<80u, CtorStep{CtorOp::StoreU32, 76, 0x10332ebcu},
                                     CtorStep{CtorOp::Call0, 0, 0x038d4ba4u},
                                     CtorStep{CtorOp::Call0, 16, 0x030bb49cu}>));
BOTW_EXPORT(0x038d4ba4, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x038d4df4, (&construct0<20u, CtorStep{CtorOp::Call0, 0, 0x030b70fcu},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10332eecu}>));
BOTW_EXPORT(0x038d5ad4, (&construct0<44u, CtorStep{CtorOp::Call0, 0, 0x03ad417cu},
                                     CtorStep{CtorOp::StoreU32, 32, 0x103331dcu},
                                     CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 36, 0x00000000u}>));
BOTW_EXPORT(0x038d97c8, (&construct0<20u, CtorStep{CtorOp::Call0, 0, 0x030b70fcu},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10333284u}>));
BOTW_EXPORT(
    0x038d9938,
    (&construct2<36u, CtorStep{CtorOp::CallArg, 0, 0x034aa034u, 1u},
                 CtorStep{CtorOp::StoreArgU32, 24, 2u}, CtorStep{CtorOp::StoreU32, 0, 0x10333398u},
                 CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 28, 0x00000000u}>));
BOTW_EXPORT(0x038da288, (&construct1<24u, CtorStep{CtorOp::CallArg, 0, 0x034aa034u, 1u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10333450u}>));
BOTW_EXPORT(0x038dbfbc,
            (&constructWithValue<112u, 0x034d7d84u, 1u, CtorStep{CtorOp::StoreU32, 0, 0x10333a48u},
                                 CtorStep{CtorOp::StoreU32, 4, 0x10333ac8u}>));
BOTW_EXPORT(0x038dd8bc, (&construct0<16u, CtorStep{CtorOp::Call0, 0, 0x03acfe58u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x10333b9cu}>));
BOTW_EXPORT(0x038dd954, (&construct0<16u, CtorStep{CtorOp::Call0, 0, 0x03acfe58u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x10333c2cu}>));
BOTW_EXPORT(0x038dda64, (&construct0<552u, CtorStep{CtorOp::Call0, 0, 0x03ad4ed0u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x10333f68u},
                                     CtorStep{CtorOp::VecCtor, 28, 32u, 16u, 0x038dd8bcu},
                                     CtorStep{CtorOp::StoreU32, 544, 0x00000000u}>));
BOTW_EXPORT(0x038ddb54, (&construct0<604u, CtorStep{CtorOp::Call0, 0, 0x03ad4ed0u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x10333d04u},
                                     CtorStep{CtorOp::VecCtor, 28, 36u, 16u, 0x038dd954u}>));
BOTW_EXPORT(
    0x038ddc90,
    (&construct1<
        96u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 92, 0x10333fe4u}, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::Call0, 20, 0x030bb49cu},
        CtorStep{CtorOp::StoreU32, 80, 0x00000000u}, CtorStep{CtorOp::StoreU32, 84, 0x00000000u},
        CtorStep{CtorOp::StoreArgU32, 88, 1u}>));
BOTW_EXPORT(
    0x038e4d08,
    (&construct0<
        80u, CtorStep{CtorOp::StoreU32, 76, 0x103343bcu},
        CtorStep{CtorOp::Call2Const, 0, 0x030bb588u, 0x00000000u, 0x00000002u},
        CtorStep{CtorOp::StoreU32, 72, 0x00000000u}, CtorStep{CtorOp::StoreU32, 60, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 68, 0x00000000u}, CtorStep{CtorOp::StoreU32, 64, 0x00000000u}>));
BOTW_EXPORT(0x038e8920, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x10334a68u}>));
BOTW_EXPORT(0x038e9ee0, (&construct0<12u, CtorStep{CtorOp::StoreU8, 0, 0x00000001u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x10334ae0u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(
    0x038ea9ec,
    (&construct0<
        100u, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreU32, 96, 0x10334c00u},
        CtorStep{CtorOp::StoreU8, 0, 0x00000000u}, CtorStep{CtorOp::Call0, 12, 0x034fc358u},
        CtorStep{CtorOp::StoreSelfPtr, 28, 0u}, CtorStep{CtorOp::StoreU32, 24, 0x10334bd8u},
        CtorStep{CtorOp::Call0, 32, 0x034fb9f4u}, CtorStep{CtorOp::StoreU32, 92, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 88, 0x00000000u}>));
BOTW_EXPORT(
    0x038eaddc,
    (&construct1<80u, CtorStep{CtorOp::StoreU32, 76, 0x10334c20u},
                 CtorStep{CtorOp::CallArg, 0, 0x030bb508u, 1u},
                 CtorStep{CtorOp::StoreSelfPtr, 60, 60u}, CtorStep{CtorOp::StoreSelfPtr, 64, 60u},
                 CtorStep{CtorOp::StoreU32, 68, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 72, 0xffffffffu}>));
BOTW_EXPORT(0x038ebb80, (&construct0<144u, CtorStep{CtorOp::VecCtor, 0, 4u, 36u, 0x038ebb48u}>));
BOTW_EXPORT(0x038ee138, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x038ef7ac, (&construct0<300u, CtorStep{CtorOp::VecCtor, 0, 9u, 24u, 0x038ef710u}>));
BOTW_EXPORT(0x038ef860, (&construct0<512u, CtorStep{CtorOp::VecCtor, 0, 32u, 16u, 0x038ef804u}>));
BOTW_EXPORT(
    0x038f1f20,
    (&construct0<
        96u, CtorStep{CtorOp::StoreU32, 0, 0x10335a30u}, CtorStep{CtorOp::StoreU32, 4, 0x10335a50u},
        CtorStep{CtorOp::StoreU32, 8, 0x00000000u}, CtorStep{CtorOp::StoreSelfPtr, 16, 12u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreSelfPtr, 12, 12u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::Call0, 36, 0x030bb49cu}>));
BOTW_EXPORT(0x038f30b4, (&construct0<12u, CtorStep{CtorOp::StoreU8, 5, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x10335db4u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 4, 0x00000000u}>));
BOTW_EXPORT(0x038f94e8, (&construct0<644u, CtorStep{CtorOp::StoreU32, 0, 0x1033678cu},
                                     CtorStep{CtorOp::StoreU8, 4, 0x00000000u},
                                     CtorStep{CtorOp::VecCtor, 8, 11u, 52u, 0x038fab70u},
                                     CtorStep{CtorOp::Call0, 580, 0x030bb49cu},
                                     CtorStep{CtorOp::StoreU32, 640, 0x00000000u}>));
BOTW_EXPORT(0x038fdffc, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x038fe39c, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x038ff794, (&construct1<12u, CtorStep{CtorOp::StoreArgU32, 0, 1u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10336ca4u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u}>));
BOTW_EXPORT(0x038ff7ec, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x10336cd4u}>));
BOTW_EXPORT(0x039011ec, (&construct0<16u, CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x03901d14, (&construct0<8u, CtorStep{CtorOp::StoreU32, 0, 0x10336ff0u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x10337030u}>));
BOTW_EXPORT(0x03905f34, (&construct0<16u, CtorStep{CtorOp::StoreU32, 0, 0x10337460u},
                                     CtorStep{CtorOp::Call0, 4, 0x03ba9bc4u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x03906114, (&construct0<12u, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10337788u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x0391089c, (&construct0<8u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x039108dc, (&construct0<32u, CtorStep{CtorOp::VecCtor, 0, 4u, 8u, 0x0391089cu}>));
BOTW_EXPORT(0x039238ac, (&construct0<4u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 3, 0x000000ffu},
                                     CtorStep{CtorOp::StoreU8, 2, 0x00000000u},
                                     CtorStep{CtorOp::StoreU8, 1, 0x00000000u}>));
BOTW_EXPORT(0x03923c00, (&construct0<1180u, CtorStep{CtorOp::VecCtor, 0, 59u, 20u, 0x03923b70u}>));
BOTW_EXPORT(0x03923c58, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x03923df0, (&construct0<3776u, CtorStep{CtorOp::VecCtor, 0, 59u, 64u, 0x03923c94u}>));
BOTW_EXPORT(0x03923e48, (&construct0<4u, CtorStep{CtorOp::StoreU8, 2, 0x00000000u}>));
BOTW_EXPORT(0x03923e84, (&construct0<236u, CtorStep{CtorOp::VecCtor, 0, 59u, 4u, 0x03923e48u}>));
BOTW_EXPORT(0x039265c4, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x03926724, (&construct0<48u, CtorStep{CtorOp::Call0, 0, 0x039298f4u},
                                     CtorStep{CtorOp::StoreU32, 44, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 32, 0x1033971cu},
                                     CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 40, 0x00000000u}>));
BOTW_EXPORT(0x0393ebbc, (&construct1<8u, CtorStep{CtorOp::StoreArgU32, 4, 1u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x1033ec1cu}>));
BOTW_EXPORT(0x0393efb0, (&construct1<172u, CtorStep{CtorOp::CallArg, 0, 0x03627140u, 1u},
                                     CtorStep{CtorOp::StoreU32, 108, 0x1033ec44u},
                                     CtorStep{CtorOp::CallArg, 112, 0x030bb508u, 1u}>));
BOTW_EXPORT(0x03946024, (&construct0<4u, CtorStep{CtorOp::Call0, 0, 0x03719cc4u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x1033f634u}>));
BOTW_EXPORT(0x039461dc, (&construct0<12u, CtorStep{CtorOp::Call0, 0, 0x03719cc4u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x1033f7acu},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x0394b018, (&construct1<100u, CtorStep{CtorOp::CallArg, 0, 0x03099524u, 1u},
                                     CtorStep{CtorOp::StoreU32, 96, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 80, 0x1033fd48u},
                                     CtorStep{CtorOp::StoreU32, 28, 0x1033fe40u},
                                     CtorStep{CtorOp::StoreU32, 92, 0x1033fe50u},
                                     CtorStep{CtorOp::StoreU32, 88, 0x00000000u}>));
BOTW_EXPORT(
    0x0394c1a0,
    (&construct0<
        32u, CtorStep{CtorOp::StoreU32, 0, 0x10340068u}, CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 4, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 12, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x10263910u}, CtorStep{CtorOp::StoreU32, 24, 0x10263a00u}>));
BOTW_EXPORT(0x0394d6ac, (&construct0<188u, CtorStep{CtorOp::Call0, 0, 0x0394d0e0u},
                                     CtorStep{CtorOp::StoreU32, 24, 0x10340350u}>));
BOTW_EXPORT(0x03961c38, (&construct3<4u, CtorStep{CtorOp::CallArgs, 0, 0x03946024u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x1034371cu}>));
BOTW_EXPORT(0x03961f08, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x039461dcu, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103438c8u}>));
BOTW_EXPORT(0x03964478, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03961f08u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10343a4cu}>));
BOTW_EXPORT(0x039646ac, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03961f08u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10343be0u}>));
BOTW_EXPORT(0x03964774, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03961f08u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10343d20u}>));
BOTW_EXPORT(0x03964afc, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03961f08u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10343eacu}>));
BOTW_EXPORT(0x03964d34, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03961f08u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10344038u}>));
BOTW_EXPORT(0x03964f6c, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03961f08u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103441c4u}>));
BOTW_EXPORT(0x039651a4, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x039461dcu, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x1034435cu}>));
BOTW_EXPORT(0x03965bcc, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x039651a4u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103444f0u}>));
BOTW_EXPORT(0x03966704, (&construct3<20u, CtorStep{CtorOp::CallArgs, 0, 0x03969dccu, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103448a4u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x03966e3c, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03969784u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10344a40u}>));
BOTW_EXPORT(0x039670b8, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03969784u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10344becu}>));
BOTW_EXPORT(0x03967180, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03969784u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10344d34u}>));
BOTW_EXPORT(0x03967594, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x039651a4u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10344ec0u}>));
BOTW_EXPORT(0x03967808, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03969784u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10345074u}>));
BOTW_EXPORT(0x03967de4, (&construct3<20u, CtorStep{CtorOp::CallArgs, 0, 0x039651a4u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10345294u},
                                     CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u}>));
BOTW_EXPORT(0x03968c18, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03969dccu, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10345428u}>));
BOTW_EXPORT(0x03968e94, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03969784u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103455f0u}>));
BOTW_EXPORT(0x03969024, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03968e94u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10345738u}>));
BOTW_EXPORT(0x03969784, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x039651a4u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103458d4u}>));
BOTW_EXPORT(0x03969b4c, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03969784u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10345a78u}>));
BOTW_EXPORT(0x03969dcc, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x039651a4u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10345c14u}>));
BOTW_EXPORT(0x0396a1a4, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03969dccu, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10345e7cu}>));
BOTW_EXPORT(0x0396a8e0, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03969dccu, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10346024u}>));
BOTW_EXPORT(0x0396abdc, (&construct3<12u, CtorStep{CtorOp::CallArgs, 0, 0x03969784u, 3u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103461c8u}>));
BOTW_EXPORT(0x0396dd90, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10346790u}>));
BOTW_EXPORT(0x0396de34, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103467a4u}>));
BOTW_EXPORT(0x0396ded8, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103467b0u}>));
BOTW_EXPORT(0x0396df24, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x103467c4u}>));
BOTW_EXPORT(
    0x039719ac,
    (&construct0<
        488u, CtorStep{CtorOp::StoreU32, 0, 0x10347968u}, CtorStep{CtorOp::Call0, 16, 0x039e1ef4u},
        CtorStep{CtorOp::Call0, 188, 0x0399d688u}, CtorStep{CtorOp::StoreU32, 356, 0x00000000u},
        CtorStep{CtorOp::Call0, 376, 0x03bf6194u}, CtorStep{CtorOp::StoreU32, 416, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 404, 0x00000000u}, CtorStep{CtorOp::StoreU32, 412, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 408, 0x00000000u}, CtorStep{CtorOp::StoreU32, 424, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 420, 0x00000000u}, CtorStep{CtorOp::StoreU32, 428, 0x00000000u},
        CtorStep{CtorOp::Call0, 432, 0x03a83618u}, CtorStep{CtorOp::StoreU32, 484, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 480, 0x00000000u}>));
BOTW_EXPORT(0x03972178, (&construct0<724u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10347a70u},
                                     CtorStep{CtorOp::Call0, 20, 0x0398f998u},
                                     CtorStep{CtorOp::StoreU32, 712, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 720, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 716, 0x00000000u}>));
BOTW_EXPORT(0x03973a6c, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0xffffffffu}>));
BOTW_EXPORT(0x0397616c, (&construct0<384u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::Call0, 4, 0x03a82f34u}>));
BOTW_EXPORT(0x03979024, (&construct0<2348u, CtorStep{CtorOp::VecCtor, 0, 5u, 384u, 0x0397616cu},
                                     CtorStep{CtorOp::StoreU32, 1920, 0x00000000u},
                                     CtorStep{CtorOp::Call0, 1924, 0x03a75964u},
                                     CtorStep{CtorOp::Call0, 1988, 0x03a777d8u}>));
BOTW_EXPORT(
    0x0397b38c,
    (&construct0<
        1700u, CtorStep{CtorOp::Call0, 0, 0x0397aeecu},
        CtorStep{CtorOp::StoreU32, 788, 0x00000000u}, CtorStep{CtorOp::StoreU8, 793, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 784, 0x103487bcu}, CtorStep{CtorOp::StoreU32, 12, 0x103487acu},
        CtorStep{CtorOp::StoreU8, 792, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 800, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 796, 0x00000000u}, CtorStep{CtorOp::StoreU32, 804, 0x00000000u},
        CtorStep{CtorOp::Call0, 808, 0x03a82f34u}, CtorStep{CtorOp::Call0, 1188, 0x030c3ef8u},
        CtorStep{CtorOp::Call0, 1212, 0x03abd324u}>));
BOTW_EXPORT(0x0398203c, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x0399b870, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0xffffffffu}>));
BOTW_EXPORT(0x039f5b44, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x10263910u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x10263a00u}>));
BOTW_EXPORT(0x039fe544, (&construct0<8u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x03a38bf4, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x03a418a4, (&construct0<8u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0xffffffffu}>));
BOTW_EXPORT(0x03b3e108, (&construct0<1u, CtorStep{CtorOp::StoreU8, 0, 0x00000000u}>));
BOTW_EXPORT(0x03b500c4, (&construct0<8u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x03b93c34, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x03b95270, (&construct0<8u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0xffffffffu}>));
BOTW_EXPORT(0x03ba0cc0, (&construct0<12u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x03ba9bc4, (&construct0<8u, CtorStep{CtorOp::StoreU32, 4, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x03bab7a0, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x03bab7dc, (&construct0<4u, CtorStep{CtorOp::StoreU32, 0, 0x00000000u}>));
BOTW_EXPORT(0x03bb00c0, (&construct0<24u, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));
BOTW_EXPORT(0x03bd8dbc, (&construct0<24u, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 0, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 8, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 12, 0x00000000u},
                                     CtorStep{CtorOp::StoreU32, 4, 0x00000000u}>));

} // namespace ksys

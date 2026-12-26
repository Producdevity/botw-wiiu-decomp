// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace uking::ui {

namespace {

constexpr u32 kOperatorDeleteAddr = 0x0308e6d0u;
constexpr u32 kVecDeleteAddr = 0x0420cbd8u;

enum class DtorOp : u8 {
    StoreU32,
    StoreU16,
    StoreU8,
    Call1,
    Call2,
    VecDelete,
    FreePtr,
    VirtualDelete,
};

struct DtorStep {
    DtorOp op;
    s32 offset;
    u32 param_a = 0;
    u32 param_b = 0;
    u32 param_c = 0;
    s32 extra = -1;
};

template <DtorStep Step> inline void runDtorStep(u8* self) {
    if constexpr (Step.op == DtorOp::StoreU32) {
#if BOTW_GUEST_LAYOUT
        *reinterpret_cast<be<u32>*>(self + Step.offset) = Step.param_a;
#else
        (void)self;
#endif
    } else if constexpr (Step.op == DtorOp::StoreU16) {
        *reinterpret_cast<be<u16>*>(self + Step.offset) = static_cast<u16>(Step.param_a);
    } else if constexpr (Step.op == DtorOp::StoreU8) {
        *(self + Step.offset) = static_cast<u8>(Step.param_a);
    } else if constexpr (Step.op == DtorOp::Call1) {
        botw::abi::call<void>(Step.param_a, self + Step.offset);
    } else if constexpr (Step.op == DtorOp::Call2) {
        botw::abi::call<void>(Step.param_a, self + Step.offset, static_cast<s32>(Step.param_b));
    } else if constexpr (Step.op == DtorOp::VecDelete) {
        botw::abi::call<void>(kVecDeleteAddr, self + Step.offset, Step.param_a, Step.param_b,
                              Step.param_c);
    } else if constexpr (Step.op == DtorOp::FreePtr) {
        auto* slot = reinterpret_cast<gptr<void>*>(self + Step.offset);
        if (void* ptr = *slot) {
            botw::abi::call<void>(Step.param_a, ptr);
            if constexpr (Step.param_b != 0xffffffffu)
                *reinterpret_cast<be<u32>*>(self + static_cast<s32>(Step.param_b)) = 0u;
            if constexpr (Step.extra >= 0)
                *reinterpret_cast<be<u32>*>(self + Step.extra) = 0u;
        }
    } else if constexpr (Step.op == DtorOp::VirtualDelete) {
#if BOTW_GUEST_LAYOUT
        auto* slot = reinterpret_cast<gptr<u8>*>(self + Step.offset);
        if (u8* ptr = *slot) {
            const u32 vtbl = *reinterpret_cast<const be<u32>*>(ptr);
            const u32 dtor_fn = *botw::guest_to_host<const be<u32>>(vtbl + Step.param_a);
            botw::abi::call<void>(dtor_fn, ptr, static_cast<s32>(Step.param_b));
            if constexpr (Step.param_c != 0u)
                *slot = nullptr;
        }
#else
        (void)self;
#endif
    }
}

template <DtorStep... Steps> [[maybe_unused]] void destroyKsysObject(void* self, s32 flags) {
    if (self == nullptr)
        return;
    auto* base = static_cast<u8*>(self);
    (runDtorStep<Steps>(base), ...);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDeleteAddr, self);
}

} // namespace

BOTW_EXPORT(0x020164b8, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02016508, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x020215ec, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x0202163c, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x0202e310, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x0202f594, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02033c94, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02033ce4, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02039240, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x020392e4, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x0204ddcc, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x0204de70, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x0204e91c, (&destroyKsysObject<DtorStep{DtorOp::Call1, 16, 0x0378da14u}>));
BOTW_EXPORT(0x020954a8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0312a6d0u, 0u}>));
BOTW_EXPORT(0x020eba44, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x020f51a0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x0215d118, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x021a4620, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x021aabd8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x022acf6c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x022df2f0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x0239b230, (&destroyKsysObject<DtorStep{DtorOp::Call1, 16, 0x0378da14u}>));
BOTW_EXPORT(0x023e9364, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x0240c6c8, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378c734u}>));
BOTW_EXPORT(0x0240e9c8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x02438e6c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x02479008, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02479058, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x024835b8, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02483608, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x0248b68c, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x0248b6dc, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02490d04, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02490d54, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x024bc3c0, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x024bc410, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02a02128, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378c734u}>));
BOTW_EXPORT(0x02a06678, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02a075f8, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02a0c018, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378c734u}>));
BOTW_EXPORT(0x02a16968, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378c734u}>));
BOTW_EXPORT(0x02a18dbc, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02a2134c, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378c734u}>));
BOTW_EXPORT(0x02a213c8, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02a25ed4, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02a2b78c, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02a2b9d8, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02a2ba8c, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02a303f4, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02aa9d50, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x02adbf54, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 20, 0x101a7e34u},
                                            DtorStep{DtorOp::Call1, 0, 0x037b59a0u}>));
BOTW_EXPORT(0x02af37f4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 16u}>));
BOTW_EXPORT(0x02af385c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 12, 0x0420cd64u, 7u}>));
BOTW_EXPORT(0x02afb26c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 32, 0x0420cd64u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03305138u, 0u}>));
BOTW_EXPORT(0x02afbe18, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x101a9b68u},
                                            DtorStep{DtorOp::Call1, 0, 0x02afbda0u}>));
BOTW_EXPORT(0x02afc9e0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 132, 0x101a9ac0u},
                                            DtorStep{DtorOp::Call1, 0, 0x03177798u},
                                            DtorStep{DtorOp::Call2, 16, 0x03176280u, 2u}>));
BOTW_EXPORT(0x02b04c9c, (&destroyKsysObject<DtorStep{DtorOp::Call1, 72, 0x0378da14u},
                                            DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02b05224, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02b06ec8, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x101aa9f8u},
                                            DtorStep{DtorOp::StoreU32, 240, 0x101aaa08u},
                                            DtorStep{DtorOp::StoreU32, 236, 0x101aaa20u},
                                            DtorStep{DtorOp::Call2, 0, 0x02007998u, 0u}>));
BOTW_EXPORT(0x02b0fee0, (&destroyKsysObject<DtorStep{DtorOp::Call1, 16, 0x0378da14u}>));
BOTW_EXPORT(0x02b0ff90, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02b12214, (&destroyKsysObject<DtorStep{DtorOp::Call2, 100, 0x039883bcu, 2u}>));
BOTW_EXPORT(0x02b14c94, (&destroyKsysObject<DtorStep{DtorOp::Call1, 4, 0x0378da14u}>));
BOTW_EXPORT(0x02b1ae2c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x101abaecu},
                                            DtorStep{DtorOp::Call1, 0, 0x02b19880u},
                                            DtorStep{DtorOp::Call2, 28, 0x02b84674u, 2u}>));
BOTW_EXPORT(0x02b1b04c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02b151f8u, 0u}>));
BOTW_EXPORT(0x02b1c7fc, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 224, 0x101abdacu},
                                            DtorStep{DtorOp::Call2, 36, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call1, 20, 0x0378da14u}>));
BOTW_EXPORT(0x02b2c6e4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 3u}>));
BOTW_EXPORT(0x02b2c7ec, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 2u}>));
BOTW_EXPORT(0x02b30c18, (&destroyKsysObject<DtorStep{DtorOp::Call2, 32, 0x039883bcu, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x039883bcu, 2u}>));
BOTW_EXPORT(0x02b30d94, (&destroyKsysObject<DtorStep{DtorOp::Call1, 16, 0x0378da14u}>));
BOTW_EXPORT(0x02b43358, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 8u}>));
BOTW_EXPORT(0x02b462c8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02b4c610u, 0u}>));
BOTW_EXPORT(0x02b47010, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02b4c610u, 0u}>));
BOTW_EXPORT(0x02b4eab4, (&destroyKsysObject<DtorStep{DtorOp::Call1, 4, 0x0378da14u},
                                            DtorStep{DtorOp::Call1, 4, 0x0378da14u}>));
BOTW_EXPORT(0x02b52bd8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0312a6d0u, 0u}>));
BOTW_EXPORT(0x02b551d8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 32, 0x0420cd64u, 2u}>));
BOTW_EXPORT(0x02b61a14, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02b61568u, 2u}>));
BOTW_EXPORT(0x02bc32b8, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02c0d2b8, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02d784d0, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x02dc0e44, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 1036, 0x101eb420u},
                                            DtorStep{DtorOp::Call2, 0, 0x031b8c48u, 0u}>));
BOTW_EXPORT(0x02dc45d0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 380, 0x101eb888u},
                                            DtorStep{DtorOp::Call1, 0, 0x02dc40c8u},
                                            DtorStep{DtorOp::Call2, 0, 0x031bc274u, 0u}>));
BOTW_EXPORT(
    0x02dc6ba8,
    (&destroyKsysObject<
        DtorStep{DtorOp::StoreU32, 4, 0x101ebdbcu}, DtorStep{DtorOp::Call2, 152, 0x030bb614u, 2u},
        DtorStep{DtorOp::Call1, 116, 0x0378da14u}, DtorStep{DtorOp::Call2, 68, 0x036267e8u, 2u},
        DtorStep{DtorOp::Call2, 60, 0x02db0810u, 2u}, DtorStep{DtorOp::StoreU32, 4, 0x101eb9e8u}>));
BOTW_EXPORT(0x02dcd0c8, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 4, 0x101ec850u},
                                            DtorStep{DtorOp::Call1, 0, 0x02dcd078u}>));
BOTW_EXPORT(0x02de1be4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 1424, 0x101ee248u},
                                            DtorStep{DtorOp::Call2, 1412, 0x030a5ab4u, 0u},
                                            DtorStep{DtorOp::Call2, 0, 0x03619dccu, 0u}>));
BOTW_EXPORT(0x02de3778, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x101ee44cu},
                                            DtorStep{DtorOp::StoreU32, 308, 0x101ee474u},
                                            DtorStep{DtorOp::Call2, 456, 0x02de5ab8u, 2u},
                                            DtorStep{DtorOp::Call2, 444, 0x02de5ab8u, 2u},
                                            DtorStep{DtorOp::Call2, 4, 0x02de6728u, 0u}>));
BOTW_EXPORT(0x02de6180, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x101ee8b4u},
                                            DtorStep{DtorOp::Call2, 2948, 0x03ae44f4u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x039794d0u, 0u}>));
BOTW_EXPORT(0x02de6728, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x031a7810u, 0u}>));
BOTW_EXPORT(0x02e25908, (&destroyKsysObject<DtorStep{DtorOp::Call2, 20, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x02e28b04, (&destroyKsysObject<DtorStep{DtorOp::Call1, 4, 0x0378da14u}>));
BOTW_EXPORT(0x02e28b68, (&destroyKsysObject<DtorStep{DtorOp::Call1, 276, 0x0378da14u}>));
BOTW_EXPORT(0x02e32fe4, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378c734u}>));
BOTW_EXPORT(
    0x02e33034,
    (&destroyKsysObject<
        DtorStep{DtorOp::StoreU32, 0, 0x102134d0u}, DtorStep{DtorOp::StoreU32, 4, 0x10213508u},
        DtorStep{DtorOp::StoreU32, 8, 0x102134f0u}, DtorStep{DtorOp::Call1, 0, 0x02e2ba54u},
        DtorStep{DtorOp::Call2, 272, 0x037d6a30u, 2u},
        DtorStep{DtorOp::Call2, 264, 0x02db0810u, 2u},
        DtorStep{DtorOp::Call2, 220, 0x037d6e44u, 2u}, DtorStep{DtorOp::Call2, 56, 0x0420cd64u, 3u},
        DtorStep{DtorOp::Call1, 44, 0x0378da14u}, DtorStep{DtorOp::Call1, 28, 0x0378da14u},
        DtorStep{DtorOp::StoreU32, 8, 0x102130e4u}>));
BOTW_EXPORT(0x02e33108, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 3u}>));
BOTW_EXPORT(0x02e379a0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10213d94u},
                                            DtorStep{DtorOp::Call2, 2952, 0x03ae44f4u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x039794d0u, 0u}>));
BOTW_EXPORT(0x02e37db8, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10213ea4u},
                                            DtorStep{DtorOp::Call2, 0, 0x0397a7ccu, 0u}>));
BOTW_EXPORT(0x02e37ea8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x034cc278u, 2u}>));
BOTW_EXPORT(0x02e49da0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 28, 0x1025f814u},
                                            DtorStep{DtorOp::Call2, 0, 0x03096a5cu, 0u}>));
BOTW_EXPORT(0x02e4e0c8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 5136, 0x037e6024u, 2u},
                                            DtorStep{DtorOp::Call2, 4704, 0x0420cd64u, 9u},
                                            DtorStep{DtorOp::Call2, 4268, 0x0420cd64u, 9u},
                                            DtorStep{DtorOp::Call2, 4220, 0x037e6024u, 2u}>));
BOTW_EXPORT(0x02e6a8c4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x0420cd64u, 5u}>));
BOTW_EXPORT(0x02e6bbd8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x0420cd64u, 2u}>));
BOTW_EXPORT(0x02e71720, (&destroyKsysObject<DtorStep{DtorOp::Call2, 132, 0x0305d994u, 2u},
                                            DtorStep{DtorOp::Call2, 48, 0x02f277e4u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x02e73dd8u, 0u}>));
BOTW_EXPORT(0x02e71de0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 832, 0x02e7147cu, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x02e7b27cu, 0u}>));
BOTW_EXPORT(0x02e72fd4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 104, 0x10217b18u},
                                            DtorStep{DtorOp::Call1, 4, 0x0308ead0u}>));
BOTW_EXPORT(0x02e7b20c, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x02e7b138u},
                                            DtorStep{DtorOp::Call2, 160, 0x0420cd64u, 4u}>));
BOTW_EXPORT(0x02e834f8, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 116, 0x1021837cu},
                                            DtorStep{DtorOp::Call1, 44, 0x0308ead0u}>));
BOTW_EXPORT(0x02e88cd4, (&destroyKsysObject<DtorStep{DtorOp::Call1, 40, 0x0378da14u}>));
BOTW_EXPORT(0x02e88d24, (&destroyKsysObject<DtorStep{DtorOp::Call1, 32, 0x0378da14u}>));
BOTW_EXPORT(0x02e88e40, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 10u}>));
BOTW_EXPORT(0x02e8de0c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 3u}>));
BOTW_EXPORT(0x02e8de74, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x10218850u},
                                            DtorStep{DtorOp::Call1, 0, 0x02e8c31cu},
                                            DtorStep{DtorOp::Call2, 200, 0x037d790cu, 2u},
                                            DtorStep{DtorOp::Call2, 136, 0x037ddac4u, 2u},
                                            DtorStep{DtorOp::Call2, 88, 0x037ddac4u, 2u},
                                            DtorStep{DtorOp::Call2, 40, 0x037ddac4u, 2u}>));
BOTW_EXPORT(0x02e92c40, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 72, 0x00000000u},
                                            DtorStep{DtorOp::StoreU32, 68, 0x00000000u},
                                            DtorStep{DtorOp::StoreU32, 60, 0x1021a040u},
                                            DtorStep{DtorOp::StoreU32, 64, 0x00000000u},
                                            DtorStep{DtorOp::Call2, 0, 0x02e91254u, 0u}>));
BOTW_EXPORT(0x02e94b9c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 80, 0xffffffffu},
                                            DtorStep{DtorOp::StoreU8, 76, 0x00000000u},
                                            DtorStep{DtorOp::StoreU32, 60, 0x1021a358u},
                                            DtorStep{DtorOp::Call2, 0, 0x02e92c40u, 0u}>));
BOTW_EXPORT(0x02e97628, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 64, 0x00000000u},
                                            DtorStep{DtorOp::StoreU32, 60, 0x1021a778u},
                                            DtorStep{DtorOp::Call2, 0, 0x02e91254u, 0u}>));
BOTW_EXPORT(0x02e97aa8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02e91254u, 0u}>));
BOTW_EXPORT(0x02e980a0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02e91254u, 0u}>));
BOTW_EXPORT(0x02e982f4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02e91254u, 0u}>));
BOTW_EXPORT(0x02e984e4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02e91254u, 0u}>));
BOTW_EXPORT(0x02e98824, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 68, 0xffffffffu},
                                            DtorStep{DtorOp::StoreU32, 64, 0x00000000u},
                                            DtorStep{DtorOp::StoreU32, 60, 0x1021ac10u},
                                            DtorStep{DtorOp::Call2, 0, 0x02e91254u, 0u}>));
BOTW_EXPORT(0x02e98d1c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02e91254u, 0u}>));
BOTW_EXPORT(0x02e99208, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 64, 0x00000000u},
                                            DtorStep{DtorOp::StoreU32, 68, 0x00000000u},
                                            DtorStep{DtorOp::StoreU32, 60, 0x1021adf0u},
                                            DtorStep{DtorOp::Call2, 0, 0x02e91254u, 0u}>));
BOTW_EXPORT(0x02e99820, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02e91254u, 0u}>));
BOTW_EXPORT(0x02e99a3c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 68, 0xffffffffu},
                                            DtorStep{DtorOp::StoreU32, 64, 0xffffffffu},
                                            DtorStep{DtorOp::StoreU32, 60, 0x1021afc8u},
                                            DtorStep{DtorOp::Call2, 0, 0x02e91254u, 0u}>));
BOTW_EXPORT(0x02e9bfcc, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02e91254u, 0u}>));
BOTW_EXPORT(0x02e9cdac, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02e91254u, 0u}>));
BOTW_EXPORT(0x02e9d558, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 12u}>));
BOTW_EXPORT(0x02e9eb38, (&destroyKsysObject<DtorStep{DtorOp::Call2, 2720, 0x0420cd64u, 5u},
                                            DtorStep{DtorOp::Call2, 1760, 0x0420cd64u, 12u},
                                            DtorStep{DtorOp::Call2, 1540, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 24, 0x0420cd64u, 15u}>));
BOTW_EXPORT(0x02ec2a9c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 4, 0x1021c03cu},
                                            DtorStep{DtorOp::Call2, 268, 0x037d6a30u, 2u},
                                            DtorStep{DtorOp::Call1, 256, 0x0378da14u}>));
BOTW_EXPORT(0x02ecfdcc, (&destroyKsysObject<DtorStep{DtorOp::Call2, 48, 0x02ed0de0u, 2u},
                                            DtorStep{DtorOp::Call2, 36, 0x02ecfbdcu, 2u},
                                            DtorStep{DtorOp::Call2, 20, 0x02f09738u, 2u}>));
BOTW_EXPORT(0x02ee9edc, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 28, 0x00000000u},
                                            DtorStep{DtorOp::StoreU32, 24, 0x102206bcu},
                                            DtorStep{DtorOp::Call2, 0, 0x02ed64b0u, 0u}>));
BOTW_EXPORT(0x02ef7f64, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x02ef798cu, 2u}>));
BOTW_EXPORT(0x02ef8c20, (&destroyKsysObject<DtorStep{DtorOp::Call2, 3860, 0x0420cd64u, 240u}>));
BOTW_EXPORT(0x02f0ba48, (&destroyKsysObject<DtorStep{DtorOp::Call2, 12, 0x02ecfbdcu, 2u}>));
BOTW_EXPORT(0x02f0cf3c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02e73dd8u, 0u}>));
BOTW_EXPORT(0x02f277e4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 68, 0x02e6b728u, 2u},
                                            DtorStep{DtorOp::Call2, 48, 0x02ed0de0u, 2u},
                                            DtorStep{DtorOp::Call2, 36, 0x02ecfbdcu, 2u},
                                            DtorStep{DtorOp::Call2, 20, 0x02f09738u, 2u}>));
BOTW_EXPORT(0x02f34948, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x1022a280u},
                                            DtorStep{DtorOp::Call2, 0, 0x037e58bcu, 0u}>));
BOTW_EXPORT(0x02f35438, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x1022a4b0u},
                                            DtorStep{DtorOp::Call1, 0, 0x02f353c0u}>));
BOTW_EXPORT(0x02f372a4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x1022a634u},
                                            DtorStep{DtorOp::StoreU32, 24, 0x1022a6acu},
                                            DtorStep{DtorOp::Call1, 0, 0x02f37210u},
                                            DtorStep{DtorOp::Call1, 0, 0x02f37260u},
                                            DtorStep{DtorOp::Call2, 0, 0x037e58bcu, 0u}>));
BOTW_EXPORT(0x02f373c0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x1022a744u},
                                            DtorStep{DtorOp::StoreU32, 24, 0x1022a7b4u},
                                            DtorStep{DtorOp::Call1, 0, 0x02f37320u},
                                            DtorStep{DtorOp::Call1, 0, 0x02f37370u},
                                            DtorStep{DtorOp::Call2, 0, 0x037e58bcu, 0u}>));
BOTW_EXPORT(0x02f37ef4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x1022a734u},
                                            DtorStep{DtorOp::Call2, 0, 0x02f372a4u, 0u}>));
BOTW_EXPORT(0x02f382ac, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x1022a888u},
                                            DtorStep{DtorOp::Call2, 0, 0x037e58bcu, 0u}>));
BOTW_EXPORT(0x02f387c8, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x1022a95cu},
                                            DtorStep{DtorOp::Call2, 0, 0x037e58bcu, 0u}>));
BOTW_EXPORT(0x02f38f3c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1022b1c0u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1022b1d0u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1022b1e8u},
                                            DtorStep{DtorOp::Call2, 7056, 0x02e6bf5cu, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f3ade0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1022b9c0u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1022b9d0u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1022b9e8u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f3d10c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02f3556cu, 2u}>));
BOTW_EXPORT(0x02f3d5f8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 48, 0x02f3d10cu, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x02e73dd8u, 0u}>));
BOTW_EXPORT(0x02f3e7e8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 48, 0x02f3d10cu, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x02e73dd8u, 0u}>));
BOTW_EXPORT(0x02f5d354, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x0305d994u, 2u}>));
BOTW_EXPORT(0x02f6ea94, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 84, 0x1022f5e0u},
                                            DtorStep{DtorOp::Call2, 0, 0x03b9505cu, 0u},
                                            DtorStep{DtorOp::Call2, 0, 0x03b94ce0u, 0u}>));
BOTW_EXPORT(0x02f6eb04, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 5u}>));
BOTW_EXPORT(0x02f6ed50, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10230e68u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10230e78u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10230e90u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f702e8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 48, 0x02f3556cu, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x02e73dd8u, 0u}>));
BOTW_EXPORT(0x02f715b8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 48, 0x02f3556cu, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x02e73dd8u, 0u}>));
BOTW_EXPORT(0x02f79878, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 500u}>));
BOTW_EXPORT(0x02f798e0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 16u}>));
BOTW_EXPORT(0x02f79948, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 2u}>));
BOTW_EXPORT(0x02f79cb8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 2u}>));
BOTW_EXPORT(0x02f7b704, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10232a20u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10232a30u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10232a48u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f7cae4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102331d8u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102331e8u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10233200u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f84258, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102343c0u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102343d0u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102343e8u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f85244, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10234b00u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10234b10u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10234b28u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f869a4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102351b0u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102351c0u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102351d8u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f87f00, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10235bccu},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10235bdcu},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10235bf4u},
                                            DtorStep{DtorOp::Call2, 7028, 0x0420cd64u, 3u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f8ac58, (&destroyKsysObject<DtorStep{DtorOp::Call2, 48, 0x03600208u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x02e73dd8u, 0u}>));
BOTW_EXPORT(0x02f8b07c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10236558u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10236568u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10236580u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f8c88c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10236ce0u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10236cf0u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10236d08u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f8dcc8, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10237398u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102373a8u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102373c0u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f8edb4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10237c90u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10237ca0u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10237cb8u},
                                            DtorStep{DtorOp::Call2, 7060, 0x02e6bf5cu, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f90e14, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10238610u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10238620u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10238638u},
                                            DtorStep{DtorOp::Call2, 7020, 0x0420cd64u, 3u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(
    0x02f9379c,
    (&destroyKsysObject<
        DtorStep{DtorOp::StoreU32, 12, 0x10238af0u}, DtorStep{DtorOp::StoreU32, 168, 0x10238fd0u},
        DtorStep{DtorOp::StoreU32, 16, 0x10238fc0u}, DtorStep{DtorOp::StoreU32, 164, 0x10238fe8u},
        DtorStep{DtorOp::Call1, 7036, 0x0308ead0u}, DtorStep{DtorOp::Call1, 7048, 0x0308ead0u},
        DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f95fac, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10239658u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10239668u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10239680u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f96f88, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102398a0u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102398b0u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102398c8u},
                                            DtorStep{DtorOp::Call2, 7172, 0x030c18dcu, 2u},
                                            DtorStep{DtorOp::Call2, 7020, 0x02ece85cu, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f9b364, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1023ae28u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1023ae38u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1023ae50u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f9cd50, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1023b4f4u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1023b504u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1023b51cu},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f9e310, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 5u}>));
BOTW_EXPORT(0x02f9e548, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1023bb90u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1023bba0u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1023bbb8u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02f9f2e4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1023c260u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1023c270u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1023c288u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fa02f4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1023d2b8u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1023d2c8u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1023d2e0u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fa487c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1023d968u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1023d978u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1023d990u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fa6c7c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1023e780u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1023e790u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1023e7a8u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fa7f04, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1023f030u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1023f040u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1023f058u},
                                            DtorStep{DtorOp::Call2, 7056, 0x02e6bf5cu, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fa9db8, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1023f700u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1023f710u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1023f728u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02faaed4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1023fda0u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1023fdb0u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1023fdc8u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fabcc8, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10240440u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10240450u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10240468u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02facb98, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10240bfcu},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10240c0cu},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10240c24u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fb88a8, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10242158u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10242168u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10242180u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fb9c3c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10242850u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10242860u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10242878u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fbbc88, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102438a4u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102438b4u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102438ccu},
                                            DtorStep{DtorOp::Call2, 8464, 0x02fbbc04u, 2u},
                                            DtorStep{DtorOp::Call2, 7196, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 7072, 0x02e70148u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fccc2c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10244d00u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10244d10u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10244d28u},
                                            DtorStep{DtorOp::Call2, 7088, 0x02e6bbd8u, 2u},
                                            DtorStep{DtorOp::Call2, 7052, 0x02e6bf5cu, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fd1f90, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02f0b098u, 2u}>));
BOTW_EXPORT(0x02fd2e44, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10245ec8u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10245ed8u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10245ef0u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fd44a4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10246868u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10246878u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10246890u},
                                            DtorStep{DtorOp::Call2, 7020, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fd5fc4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102471d4u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102471e4u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102471fcu},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fd8c14, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10247888u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10247898u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102478b0u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fd9ab4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 68, 0x02e72c1cu, 2u}>));
BOTW_EXPORT(0x02fde7f4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10248940u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10248950u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10248968u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fdf908, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10248fe8u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10248ff8u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10249010u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02fe8914, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1024a218u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1024a228u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1024a240u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02ff9228, (&destroyKsysObject<DtorStep{DtorOp::Call2, 40, 0x02e7147cu, 2u},
                                            DtorStep{DtorOp::Call2, 12, 0x02e7111cu, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x02ece2fcu, 2u}>));
BOTW_EXPORT(0x02ffdc54, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1024cec8u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1024ced8u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1024cef0u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x02ffee14, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1024d7b8u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1024d7c8u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1024d7e0u},
                                            DtorStep{DtorOp::Call2, 7136, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 7092, 0x02e6bbd8u, 2u},
                                            DtorStep{DtorOp::Call2, 7056, 0x02e6bf5cu, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x030011b4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x1024e578u},
                                            DtorStep{DtorOp::StoreU32, 16, 0x1024ef68u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1024ef78u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1024ef90u},
                                            DtorStep{DtorOp::Call2, 7076, 0x02e44bf4u, 1u},
                                            DtorStep{DtorOp::Call2, 7116, 0x02e4600cu, 1u},
                                            DtorStep{DtorOp::Call2, 7200, 0x02e4933cu, 2u},
                                            DtorStep{DtorOp::Call2, 7160, 0x02e46438u, 2u},
                                            DtorStep{DtorOp::Call2, 7116, 0x02e45ff8u, 2u},
                                            DtorStep{DtorOp::Call2, 7076, 0x02e44be0u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x03008534, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1024f660u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1024f670u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1024f688u},
                                            DtorStep{DtorOp::Call2, 472, 0x02e688a4u, 2u},
                                            DtorStep{DtorOp::Call2, 464, 0x02db0618u, 2u},
                                            DtorStep{DtorOp::Call2, 456, 0x02db0810u, 2u},
                                            DtorStep{DtorOp::Call2, 448, 0x02db0360u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03605650u, 0u}>));
BOTW_EXPORT(0x0300d268, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1024fd08u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1024fd18u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1024fd30u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x0300e1d8, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102503a0u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102503b0u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102503c8u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x0300efec, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10250b38u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10250b48u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10250b60u},
                                            DtorStep{DtorOp::Call2, 7016, 0x0305d994u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x030109b4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10251548u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10251558u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10251570u},
                                            DtorStep{DtorOp::Call2, 7020, 0x0420cd64u, 3u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x03010ab8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 120, 0x0305d994u, 2u},
                                            DtorStep{DtorOp::Call2, 48, 0x02ecfdccu, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x02e73dd8u, 0u}>));
BOTW_EXPORT(0x03013c98, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10251fd4u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10251fe4u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10251ffcu},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x03013de8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 76, 0x0305d994u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x02e73dd8u, 0u}>));
BOTW_EXPORT(0x0301480c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x02e7b27cu, 0u}>));
BOTW_EXPORT(0x0301674c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10252accu},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10252adcu},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10252af4u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(
    0x0301c0bc,
    (&destroyKsysObject<
        DtorStep{DtorOp::StoreU32, 12, 0x10253014u}, DtorStep{DtorOp::StoreU32, 168, 0x102534f4u},
        DtorStep{DtorOp::StoreU32, 16, 0x102534e4u}, DtorStep{DtorOp::StoreU32, 164, 0x1025350cu},
        DtorStep{DtorOp::Call1, 7052, 0x0308ead0u}, DtorStep{DtorOp::Call2, 7088, 0x0305d994u, 2u},
        DtorStep{DtorOp::Call2, 7072, 0x02f2dec4u, 2u},
        DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x030202fc, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10253be0u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10253bf0u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10253c08u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x03021808, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102543f0u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10254400u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10254418u},
                                            DtorStep{DtorOp::Call2, 7020, 0x02e6cc74u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x03029994, (&destroyKsysObject<DtorStep{DtorOp::Call2, 28, 0x0420cd64u, 3u},
                                            DtorStep{DtorOp::Call2, 0, 0x03023ec0u, 0u}>));
BOTW_EXPORT(0x030306a4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 28, 0x0420cd64u, 3u},
                                            DtorStep{DtorOp::Call2, 0, 0x0302a870u, 0u}>));
BOTW_EXPORT(0x030309f0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10256ad4u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10256ae4u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10256afcu},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x03031e38, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102575a0u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102575b0u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102575c8u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x03039b68, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10257f98u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10257fa8u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x10257fc0u},
                                            DtorStep{DtorOp::Call2, 11696, 0x02e72fd4u, 2u},
                                            DtorStep{DtorOp::Call2, 11528, 0x0420cd64u, 6u},
                                            DtorStep{DtorOp::Call2, 7328, 0x0420cd64u, 6u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x0303e574, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102586a8u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102586b8u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102586d0u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x0303f9a0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10259204u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x10259214u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1025922cu},
                                            DtorStep{DtorOp::Call2, 7080, 0x03061c14u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x03043ccc, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102598c8u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102598d8u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102598f0u},
                                            DtorStep{DtorOp::Call2, 0, 0x03008534u, 0u}>));
BOTW_EXPORT(0x0304502c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 1040, 0x030463a0u, 2u},
                                            DtorStep{DtorOp::Call2, 1008, 0x03046268u, 2u},
                                            DtorStep{DtorOp::Call2, 952, 0x03046190u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x02de6728u, 0u}>));
BOTW_EXPORT(0x03060234, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1025acbcu},
                                            DtorStep{DtorOp::StoreU32, 168, 0x1025acccu},
                                            DtorStep{DtorOp::StoreU32, 164, 0x1025ace4u},
                                            DtorStep{DtorOp::Call2, 0, 0x03605650u, 0u}>));

} // namespace uking::ui

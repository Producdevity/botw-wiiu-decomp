// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace ksys {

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

BOTW_EXPORT(0x02106f70, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x021072d8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x0214bb48, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x0215314c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x0215c38c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x02185210, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x02189010, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x021c6bec, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x021e0540, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x021ec7f0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x021f5e78, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x021fd2dc, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x0220d0bc, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x0221d998, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x02296800, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x022fc7a8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x022ffa0c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x02363080, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x023a3c14, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x023b91f0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x024020cc, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x02a179cc, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x037e6024u, 2u}>));
BOTW_EXPORT(0x02a932ec, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x02c1dd44, (&destroyKsysObject<DtorStep{DtorOp::Call2, 16, 0x031cf8d0u, 2u},
                                            DtorStep{DtorOp::Call1, 4, 0x0378da14u}>));
BOTW_EXPORT(0x03125f68, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x0314c274, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x0314c2e0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x0317611c, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x03191a8c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 232, 0x0386cf00u, 2u},
                                            DtorStep{DtorOp::Call2, 20, 0x0386cf00u, 2u}>));
BOTW_EXPORT(
    0x031aed94,
    (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu,
                                 2u}>)); // ksys::eft::EmitEffectLoopAction::~EmitEffectLoopAction
BOTW_EXPORT(0x031b013c,
            (&destroyKsysObject<DtorStep{
                 DtorOp::Call2, 4, 0x030eb73cu,
                 2u}>)); // ksys::eft::OneTimeEffectLocaterAction::~OneTimeEffectLocaterAction
BOTW_EXPORT(0x031bc274, (&destroyKsysObject<DtorStep{DtorOp::Call1, 12, 0x0378c734u},
                                            DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(
    0x031c7e14,
    (&destroyKsysObject<
        DtorStep{DtorOp::StoreU32, 0, 0x102913ecu}, DtorStep{DtorOp::StoreU32, 4, 0x10291424u},
        DtorStep{DtorOp::StoreU32, 8, 0x1029140cu}, DtorStep{DtorOp::Call1, 0, 0x031c7dc8u},
        DtorStep{DtorOp::Call2, 95420, 0x030bb614u, 2u},
        DtorStep{DtorOp::Call2, 76, 0x030bb614u, 2u}, DtorStep{DtorOp::Call2, 28, 0x036267e8u, 2u},
        DtorStep{DtorOp::StoreU32, 8, 0x10290cd8u}>));
BOTW_EXPORT(0x031cf8d0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 276, 0x102917f4u},
                                            DtorStep{DtorOp::Call1, 0, 0x031cf880u}>));
BOTW_EXPORT(0x031d09a0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 20, 0x10291a18u},
                                            DtorStep{DtorOp::Call1, 0, 0x031d07d0u}>));
BOTW_EXPORT(0x031e0f98, (&destroyKsysObject<DtorStep{DtorOp::Call2, 16, 0x031cf8d0u, 2u},
                                            DtorStep{DtorOp::Call1, 4, 0x0378da14u}>));
BOTW_EXPORT(0x031f5b74, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x10295258u},
                                            DtorStep{DtorOp::StoreU32, 240, 0x10295268u},
                                            DtorStep{DtorOp::StoreU32, 236, 0x10295280u},
                                            DtorStep{DtorOp::Call2, 0, 0x03796418u, 0u}>));
BOTW_EXPORT(0x031f9d70, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x031f9d20u}>));
BOTW_EXPORT(0x031fdbb4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fdc4c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fdcc0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fdd58, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fdde0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fde40, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fdea0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fe008, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fe0b0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fe108, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fe294, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fe310, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fe664, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fe6bc, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fe7b4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fe81c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x031fe948, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x03208950, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 1u}>));
BOTW_EXPORT(0x0322e9bc, (&destroyKsysObject<DtorStep{DtorOp::Call2, 156, 0x0420cd64u, 1u}>));
BOTW_EXPORT(0x03293c70, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378c734u}>));
BOTW_EXPORT(0x03293cc0, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x032d17a0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x0331a3d8, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x0338b85c, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x033be0e0, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x0340bd14, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x102bfe20u},
                                            DtorStep{DtorOp::StoreU32, 16, 0x102bfe30u},
                                            DtorStep{DtorOp::Call1, 0, 0x03abdcd4u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a5ab4u, 0u}>));
BOTW_EXPORT(0x0341a204, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x0341a668, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x102c1244u},
                                            DtorStep{DtorOp::Call2, 0, 0x037e58bcu, 0u}>));
BOTW_EXPORT(0x0341aa04, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x0341aa6c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x0341aad0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x0341ab48, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x0341abb0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x0341ac58, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x0341ad90, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x0341ae04, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030dfefcu, 0u}>));
BOTW_EXPORT(0x034207b8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 8u}>));
BOTW_EXPORT(0x034241c4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x102c31ccu},
                                            DtorStep{DtorOp::Call2, 0, 0x030bbd6cu, 0u}>));
BOTW_EXPORT(0x03424224, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x102c31ccu},
                                            DtorStep{DtorOp::Call2, 0, 0x030bbd6cu, 0u}>));
BOTW_EXPORT(0x0342ffd4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 108, 0x0420cd64u, 4u}>));
BOTW_EXPORT(0x03430338, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 4u}>));
BOTW_EXPORT(0x0343efc8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 6u}>));
BOTW_EXPORT(0x0343f030, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 3u}>));
BOTW_EXPORT(0x0343f098, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 2u}>));
BOTW_EXPORT(0x0343f100, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 27u}>));
BOTW_EXPORT(0x0343f168, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 8u}>));
BOTW_EXPORT(0x03442870, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 6u}>));
BOTW_EXPORT(0x034428d8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 2u}>));
BOTW_EXPORT(0x03442940, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 5u}>));
BOTW_EXPORT(0x034429a8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 4u}>));
BOTW_EXPORT(0x03443acc, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 4u}>));
BOTW_EXPORT(0x03443b34, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 4u}>));
BOTW_EXPORT(0x03443bb0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 2u}>));
BOTW_EXPORT(0x03443c2c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 5u}>));
BOTW_EXPORT(0x03443c94, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 396, 0x102c6804u},
                                            DtorStep{DtorOp::Call2, 17188, 0x0420cd64u, 5u},
                                            DtorStep{DtorOp::Call2, 13824, 0x0420cd64u, 139u},
                                            DtorStep{DtorOp::Call2, 3044, 0x0420cd64u, 7u},
                                            DtorStep{DtorOp::Call2, 2784, 0x0420cd64u, 2u},
                                            DtorStep{DtorOp::Call2, 568, 0x0420cd64u, 6u}>));
BOTW_EXPORT(0x03447e78, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 11u}>));
BOTW_EXPORT(0x03447ee0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 4u}>));
BOTW_EXPORT(0x03447f48, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 14u}>));
BOTW_EXPORT(0x03447fb0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 9u}>));
BOTW_EXPORT(0x03448018, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 6u}>));
BOTW_EXPORT(0x03448080, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 3u}>));
BOTW_EXPORT(0x034480e8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 1u}>));
BOTW_EXPORT(0x03448150, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 8u}>));
BOTW_EXPORT(0x034481b8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 5u}>));
BOTW_EXPORT(0x03448220, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 2u}>));
BOTW_EXPORT(0x0344ff3c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102c7efcu},
                                            DtorStep{DtorOp::Call2, 0, 0x03485a50u, 0u}>));
BOTW_EXPORT(0x03453d54, (&destroyKsysObject<DtorStep{DtorOp::Call2, 28, 0x0333bcecu, 2u},
                                            DtorStep{DtorOp::Call2, 16, 0x0333bcecu, 2u}>));
BOTW_EXPORT(0x03454b20, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03453f70u, 0u}>));
BOTW_EXPORT(0x0345a1c8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03459400u, 0u}>));
BOTW_EXPORT(0x0345b2dc, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03459400u, 0u}>));
BOTW_EXPORT(0x0345c20c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03459400u, 0u}>));
BOTW_EXPORT(0x0345cc60, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03459400u, 0u}>));
BOTW_EXPORT(0x0345d7c8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03459400u, 0u}>));
BOTW_EXPORT(0x0345e448, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03459400u, 0u}>));
BOTW_EXPORT(0x0345e93c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03461a4cu, 0u}>));
BOTW_EXPORT(0x0345f53c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03459400u, 0u}>));
BOTW_EXPORT(0x03460444, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03459400u, 0u}>));
BOTW_EXPORT(0x034606c8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03461a4cu, 0u}>));
BOTW_EXPORT(0x03461198, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03459400u, 0u}>));
BOTW_EXPORT(0x034616b4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03459400u, 0u}>));
BOTW_EXPORT(0x0346268c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03459400u, 0u}>));
BOTW_EXPORT(0x03462a78, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03461a4cu, 0u}>));
BOTW_EXPORT(0x03462fd4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 12, 0x039883bcu, 2u}>));
BOTW_EXPORT(0x03465ec8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 84, 0x039883bcu, 2u},
                                            DtorStep{DtorOp::Call2, 52, 0x039883bcu, 2u},
                                            DtorStep{DtorOp::Call2, 20, 0x039883bcu, 2u}>));
BOTW_EXPORT(0x03466878, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102c8ce8u},
                                            DtorStep{DtorOp::Call1, 0, 0x0346670cu},
                                            DtorStep{DtorOp::Call2, 408, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 52, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::StoreU32, 36, 0x102c8facu}>));
BOTW_EXPORT(0x03481ff4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x102c9854u},
                                            DtorStep{DtorOp::Call2, 0, 0x030bbd6cu, 0u}>));
BOTW_EXPORT(0x034823d0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102c9a30u},
                                            DtorStep{DtorOp::Call1, 0, 0x034821e0u},
                                            DtorStep{DtorOp::Call2, 280, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x03491054, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x102c9dd0u},
                                            DtorStep{DtorOp::StoreU32, 16, 0x102c9e58u},
                                            DtorStep{DtorOp::VirtualDelete, 140, 0x2cu, 3u, 0u},
                                            DtorStep{DtorOp::Call2, 0, 0x03492800u, 0u}>));
BOTW_EXPORT(0x034a41e4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x102cb380u},
                                            DtorStep{DtorOp::Call1, 0, 0x034a3fe8u},
                                            DtorStep{DtorOp::Call2, 0, 0x0349ec08u, 0u}>));
BOTW_EXPORT(0x034ab5dc, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102cb708u},
                                            DtorStep{DtorOp::FreePtr, 44, 0x0308e6d0u, 44u, 0u, -1},
                                            DtorStep{DtorOp::FreePtr, 60, 0x0308e6d0u, 60u, 0u, -1},
                                            DtorStep{DtorOp::Call2, 48, 0x0333bcecu, 2u}>));
BOTW_EXPORT(0x034ac108, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102cb83cu},
                                            DtorStep{DtorOp::FreePtr, 44, 0x0308e6d0u, 44u, 0u, -1},
                                            DtorStep{DtorOp::Call2, 48, 0x0333bcecu, 2u}>));
BOTW_EXPORT(0x034acdd4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102cb8c0u},
                                            DtorStep{DtorOp::FreePtr, 48, 0x0308e6d0u, 48u, 0u, -1},
                                            DtorStep{DtorOp::Call2, 36, 0x0333bcecu, 2u}>));
BOTW_EXPORT(0x034af7c0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102cb9b8u},
                                            DtorStep{DtorOp::FreePtr, 48, 0x0308e6d0u, 48u, 0u, -1},
                                            DtorStep{DtorOp::Call2, 36, 0x0333bcecu, 2u}>));
BOTW_EXPORT(0x034b00b0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102cbbc4u},
                                            DtorStep{DtorOp::FreePtr, 20, 0x0308e6d0u, 20u, 0u, -1},
                                            DtorStep{DtorOp::Call2, 4, 0x0333bcecu, 2u}>));
BOTW_EXPORT(0x034b391c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102cbd08u},
                                            DtorStep{DtorOp::FreePtr, 8, 0x0308e6d0u, 8u, 0u, -1},
                                            DtorStep{DtorOp::FreePtr, 40, 0x0308e6d0u, 40u, 0u, -1},
                                            DtorStep{DtorOp::Call2, 28, 0x0333bcecu, 2u}>));
BOTW_EXPORT(0x034b8cb0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 44, 0x0420cd64u, 32u}>));
BOTW_EXPORT(0x034c8914, (&destroyKsysObject<DtorStep{DtorOp::Call2, 28, 0x0420cd64u, 12u}>));
BOTW_EXPORT(0x034c897c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 28, 0x0420cd64u, 36u}>));
BOTW_EXPORT(0x034cec54, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 68, 0x102cd008u},
                                            DtorStep{DtorOp::Call1, 80, 0x0308e9e8u},
                                            DtorStep{DtorOp::Call2, 8, 0x030bb79cu, 2u}>));
BOTW_EXPORT(0x034d3ff0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102cd7a4u},
                                            DtorStep{DtorOp::Call1, 0, 0x034d3fa8u},
                                            DtorStep{DtorOp::Call2, 272, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x034de760, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 48, 0x102ce68cu},
                                            DtorStep{DtorOp::Call1, 0, 0x034de634u}>));
BOTW_EXPORT(0x034e08d8, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x034e4774, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102cf184u},
                                            DtorStep{DtorOp::Call1, 0, 0x034e46b4u}>));
BOTW_EXPORT(0x034eaf80, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x102cf708u},
                                            DtorStep{DtorOp::Call2, 0, 0x037e58bcu, 0u}>));
BOTW_EXPORT(0x034eb1b4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x102cf7dcu},
                                            DtorStep{DtorOp::Call2, 0, 0x037e58bcu, 0u}>));
BOTW_EXPORT(0x034eb8d0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x102cf7f0u},
                                            DtorStep{DtorOp::Call1, 0, 0x034eb7ecu}>));
BOTW_EXPORT(0x034ebf38, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x102cf824u},
                                            DtorStep{DtorOp::Call1, 0, 0x034ebca0u}>));
BOTW_EXPORT(0x034f2930, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 228, 0x102d020cu},
                                            DtorStep{DtorOp::Call1, 0, 0x034f28c0u},
                                            DtorStep{DtorOp::Call2, 172, 0x037e6024u, 2u}>));
BOTW_EXPORT(0x034fda60,
            (&destroyKsysObject<DtorStep{
                 DtorOp::Call2, 4, 0x030eb73cu,
                 2u}>)); // ksys::snd::CustomDuckingStartAction::~CustomDuckingStartAction
BOTW_EXPORT(0x034fe854,
            (&destroyKsysObject<DtorStep{
                 DtorOp::Call2, 4, 0x030eb73cu,
                 2u}>)); // ksys::snd::EnvSeEmitPointBirdPlayAction::~EnvSeEmitPointBirdPlayAction
BOTW_EXPORT(0x03527134, (&destroyKsysObject<DtorStep{DtorOp::Call2, 20, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x03547860, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102dfcd8u},
                                            DtorStep{DtorOp::VirtualDelete, 4, 0xcu, 3u, 1u},
                                            DtorStep{DtorOp::Call2, 28, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x035486b0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102dfd84u},
                                            DtorStep{DtorOp::Call2, 0, 0x0354e69cu, 0u}>));
BOTW_EXPORT(0x0354fd5c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x102e09f4u},
                                            DtorStep{DtorOp::Call2, 12, 0x035486b0u, 0u}>));
BOTW_EXPORT(0x035514dc, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x102e0d70u},
                                            DtorStep{DtorOp::Call2, 12, 0x035486b0u, 0u}>));
BOTW_EXPORT(0x03552348,
            (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102e1404u},
                                DtorStep{DtorOp::StoreU32, 4, 0x102e1424u},
                                DtorStep{DtorOp::StoreU32, 300, 0xdeadca11u},
                                DtorStep{DtorOp::FreePtr, 448, 0x03be1738u, 448u, 0u, -1},
                                DtorStep{DtorOp::Call2, 4, 0x035486b0u, 0u}>));
BOTW_EXPORT(0x035583a4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x102e1adcu},
                                            DtorStep{DtorOp::Call2, 12, 0x035486b0u, 0u}>));
BOTW_EXPORT(0x035588e8, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102e1f64u},
                                            DtorStep{DtorOp::Call1, 0, 0x03558840u},
                                            DtorStep{DtorOp::Call2, 16, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call1, 4, 0x0378c734u}>));
BOTW_EXPORT(0x0355a03c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03580150u, 0u}>));
BOTW_EXPORT(0x0355a090, (&destroyKsysObject<DtorStep{DtorOp::Call2, 572, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 4, 0x0420cd64u, 4u}>));
BOTW_EXPORT(0x0355b2d0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102e28a8u},
                                            DtorStep{DtorOp::StoreU32, 240, 0x102e28b8u},
                                            DtorStep{DtorOp::StoreU32, 236, 0x102e28d0u},
                                            DtorStep{DtorOp::Call2, 0, 0x03796418u, 0u}>));
BOTW_EXPORT(0x0355f20c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102e2c1cu},
                                            DtorStep{DtorOp::Call1, 0, 0x0355f134u},
                                            DtorStep{DtorOp::Call2, 56, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call1, 4, 0x0378c734u}>));
BOTW_EXPORT(0x035604a8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03580150u, 0u}>));
BOTW_EXPORT(0x035604fc, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102e2fb8u},
                                            DtorStep{DtorOp::Call1, 0, 0x03560330u},
                                            DtorStep{DtorOp::Call2, 29156, 0x035604a8u, 2u},
                                            DtorStep{DtorOp::Call2, 29148, 0x030bc668u, 2u},
                                            DtorStep{DtorOp::Call2, 26456, 0x0420cd64u, 64u},
                                            DtorStep{DtorOp::Call2, 4400, 0x0420cd64u, 5u},
                                            DtorStep{DtorOp::Call1, 4, 0x0378c734u}>));
BOTW_EXPORT(0x035653e0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 64u}>));
BOTW_EXPORT(0x03565868, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102e33b0u},
                                            DtorStep{DtorOp::Call1, 0, 0x0356573cu},
                                            DtorStep{DtorOp::Call2, 4032, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 2968, 0x0420cd64u, 32u},
                                            DtorStep{DtorOp::Call2, 1128, 0x0420cd64u, 32u},
                                            DtorStep{DtorOp::Call2, 16, 0x0420cd64u, 32u},
                                            DtorStep{DtorOp::Call1, 4, 0x0378c734u}>));
BOTW_EXPORT(0x0356e0bc, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102e38a4u},
                                            DtorStep{DtorOp::Call1, 0, 0x0356de58u},
                                            DtorStep{DtorOp::Call2, 428, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 368, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 308, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call1, 4, 0x0378c734u}>));
BOTW_EXPORT(0x0357351c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 1272, 0x035970dcu, 2u},
                                            DtorStep{DtorOp::Call2, 4, 0x0420cd64u, 8u}>));
BOTW_EXPORT(0x03576f30, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102e4f50u},
                                            DtorStep{DtorOp::StoreU32, 4, 0x102e4f78u},
                                            DtorStep{DtorOp::Call1, 84, 0x03bc27f0u},
                                            DtorStep{DtorOp::Call2, 84, 0x03bc27fcu, 2u}>));
BOTW_EXPORT(0x0357f5cc, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 76, 0x102e5324u},
                                            DtorStep{DtorOp::Call1, 0, 0x0357f588u},
                                            DtorStep{DtorOp::Call2, 16, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x0357fb74, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 8, 0x102e5364u},
                                            DtorStep{DtorOp::Call1, 0, 0x0357fa7cu}>));
BOTW_EXPORT(0x03580150, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 108, 0x102e5334u},
                                            DtorStep{DtorOp::Call1, 0, 0x03580108u}>));
BOTW_EXPORT(0x03580d48, (&destroyKsysObject<DtorStep{DtorOp::Call2, 556, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x03581804, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x03585fd8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 124, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x03590534, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102e6a3cu},
                                            DtorStep{DtorOp::Call1, 0, 0x035904a4u}>));
BOTW_EXPORT(0x03596890, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x03596884u},
                                            DtorStep{DtorOp::Call2, 20, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x03596c10, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x102e7ca8u},
                                            DtorStep{DtorOp::StoreU32, 240, 0x102e7cb8u},
                                            DtorStep{DtorOp::StoreU32, 236, 0x102e7cd0u},
                                            DtorStep{DtorOp::Call2, 0, 0x03796418u, 0u}>));
BOTW_EXPORT(0x035ada5c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x102e909cu},
                                            DtorStep{DtorOp::StoreU32, 16, 0x102e90acu},
                                            DtorStep{DtorOp::Call1, 0, 0x03abdcd4u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a5ab4u, 0u}>));
BOTW_EXPORT(0x035addd4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 660, 0x03a774c4u, 2u},
                                            DtorStep{DtorOp::Call2, 596, 0x03a75b14u, 2u}>));
BOTW_EXPORT(0x035bc914, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x102e9380u},
                                            DtorStep{DtorOp::StoreU32, 16, 0x102e9390u},
                                            DtorStep{DtorOp::Call1, 0, 0x03abdcd4u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a5ab4u, 0u}>));
BOTW_EXPORT(0x035bcc48, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378c734u}>));
BOTW_EXPORT(0x035bf68c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 3u}>));
BOTW_EXPORT(0x035c1f58, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x03a83798u, 2u}>));
BOTW_EXPORT(0x035c84f8, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x035c8434u},
                                            DtorStep{DtorOp::Call2, 28, 0x035d3ed4u, 2u}>));
BOTW_EXPORT(0x035cabd4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 32988, 0x0420cd64u, 10u}>));
BOTW_EXPORT(0x035cfba4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 524, 0x03a83798u, 2u}>));
BOTW_EXPORT(0x035cfca8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 8u}>));
BOTW_EXPORT(0x035d267c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03929990u, 0u}>));
BOTW_EXPORT(0x035d27f0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 76, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03929990u, 0u}>));
BOTW_EXPORT(0x035d2960, (&destroyKsysObject<DtorStep{DtorOp::Call2, 76, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03929990u, 0u}>));
BOTW_EXPORT(0x035d2ad0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 76, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03929990u, 0u}>));
BOTW_EXPORT(0x035d3628, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x102ec934u},
                                            DtorStep{DtorOp::StoreU32, 24, 0x102ec8f4u},
                                            DtorStep{DtorOp::Call1, 0, 0x035d2e2cu},
                                            DtorStep{DtorOp::Call2, 148, 0x030bc3b4u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a96a8u, 0u}>));
BOTW_EXPORT(0x035d5db8,
            (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 20, 0x102ed448u},
                                DtorStep{DtorOp::FreePtr, 16, 0x0308e6d0u, 0xffffffffu, 0u, -1},
                                DtorStep{DtorOp::StoreU32, 16, 0x00000000u}>));
BOTW_EXPORT(0x035ec74c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102f3020u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102f3030u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102f3048u},
                                            DtorStep{DtorOp::Call2, 0, 0x03605650u, 0u}>));
BOTW_EXPORT(0x035ed730, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102f35d8u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102f35e8u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102f3600u},
                                            DtorStep{DtorOp::Call2, 0, 0x03605650u, 0u}>));
BOTW_EXPORT(0x035eefd4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102f3c50u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102f3c60u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102f3c78u},
                                            DtorStep{DtorOp::Call2, 0, 0x03605650u, 0u}>));
BOTW_EXPORT(0x035f182c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102f5040u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102f5050u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102f5068u},
                                            DtorStep{DtorOp::Call2, 0, 0x03605650u, 0u}>));
BOTW_EXPORT(0x035f2f3c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102f5620u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102f5630u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102f5648u},
                                            DtorStep{DtorOp::Call2, 468, 0x03a3c398u, 2u},
                                            DtorStep{DtorOp::Call2, 452, 0x03a3c398u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03605650u, 0u}>));
BOTW_EXPORT(0x035f5c34, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102f60b4u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102f60c4u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102f60dcu},
                                            DtorStep{DtorOp::Call2, 468, 0x03a3c398u, 2u},
                                            DtorStep{DtorOp::Call2, 452, 0x03a3c398u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03605650u, 0u}>));
BOTW_EXPORT(0x035f6e60, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102f6670u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102f6680u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102f6698u},
                                            DtorStep{DtorOp::Call2, 0, 0x03605650u, 0u}>));
BOTW_EXPORT(0x035fa04c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102f7100u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102f7110u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102f7128u},
                                            DtorStep{DtorOp::Call2, 0, 0x03605650u, 0u}>));
BOTW_EXPORT(0x035fac7c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102f7840u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102f7850u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102f7868u},
                                            DtorStep{DtorOp::Call2, 0, 0x03605650u, 0u}>));
BOTW_EXPORT(0x036011f4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102f8340u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102f8350u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102f8368u},
                                            DtorStep{DtorOp::Call2, 460, 0x03600208u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03605650u, 0u}>));
BOTW_EXPORT(0x03604b58, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102f8f48u},
                                            DtorStep{DtorOp::Call2, 0, 0x03a3e59cu, 0u}>));
BOTW_EXPORT(0x036055d0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 84, 0x102f8af4u},
                                            DtorStep{DtorOp::Call2, 0, 0x03b9505cu, 0u},
                                            DtorStep{DtorOp::Call2, 0, 0x03b94ce0u, 0u}>));
BOTW_EXPORT(0x0360be04, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102fa808u},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102fa818u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102fa830u},
                                            DtorStep{DtorOp::Call2, 1040, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03605650u, 0u}>));
BOTW_EXPORT(0x036157ec, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x102fba54u},
                                            DtorStep{DtorOp::StoreU32, 164, 0x102fba7cu},
                                            DtorStep{DtorOp::StoreU32, 168, 0x102fba64u},
                                            DtorStep{DtorOp::Call1, 1244, 0x0378da14u},
                                            DtorStep{DtorOp::Call2, 0, 0x03605650u, 0u}>));
BOTW_EXPORT(0x03618128, (&destroyKsysObject<DtorStep{DtorOp::Call2, 20, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x03621d40, (&destroyKsysObject<DtorStep{DtorOp::Call2, 12, 0x0420cd64u, 1u},
                                            DtorStep{DtorOp::Call2, 0, 0x03625fe0u, 0u}>));
BOTW_EXPORT(0x03624a0c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x102fcdd0u},
                                            DtorStep{DtorOp::StoreU32, 24, 0x102fccf4u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a9714u, 0u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a9100u, 0u}>));
BOTW_EXPORT(0x03625758, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x102fcf0cu},
                                            DtorStep{DtorOp::StoreU32, 24, 0x102fceb8u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a9714u, 0u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a8060u, 0u}>));
BOTW_EXPORT(0x03626148, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03625d30u, 0u}>));
BOTW_EXPORT(0x03626568, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03626148u, 0u}>));
BOTW_EXPORT(0x03626794, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03626148u, 0u}>));
BOTW_EXPORT(0x03626f08, (&destroyKsysObject<DtorStep{DtorOp::Call2, 8, 0x030dea80u, 2u}>));
BOTW_EXPORT(0x036292fc, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 4, 0x102fd3e4u},
                                            DtorStep{DtorOp::Call1, 0, 0x036292b0u}>));
BOTW_EXPORT(0x03629580, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 20, 0x102fd414u},
                                            DtorStep{DtorOp::Call1, 0, 0x0362951cu},
                                            DtorStep{DtorOp::Call1, 0, 0x03629570u}>));
BOTW_EXPORT(0x03630750, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 112, 0x102fe6a4u},
                                            DtorStep{DtorOp::Call1, 0, 0x03631a4cu},
                                            DtorStep{DtorOp::Call2, 0, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x0363b5b4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x102ff150u},
                                            DtorStep{DtorOp::Call2, 0, 0x03670f78u, 0u}>));
BOTW_EXPORT(0x0364e1f4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 1052, 0x0420cd64u, 3u},
                                            DtorStep{DtorOp::Call2, 352, 0x0420cd64u, 3u}>));
BOTW_EXPORT(0x0364e6d0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x10300918u},
                                            DtorStep{DtorOp::Call2, 0, 0x03670f78u, 0u}>));
BOTW_EXPORT(0x0365cca8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 2u}>));
BOTW_EXPORT(0x0365ce80, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x103015c4u},
                                            DtorStep{DtorOp::Call2, 0, 0x03670f78u, 0u}>));
BOTW_EXPORT(0x036650a4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x1030227cu},
                                            DtorStep{DtorOp::Call2, 0, 0x03670f78u, 0u}>));
BOTW_EXPORT(0x0366c4c0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x103023f4u},
                                            DtorStep{DtorOp::Call2, 92, 0x0366c4acu, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x03670f78u, 0u}>));
BOTW_EXPORT(0x0367117c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x10302a8cu},
                                            DtorStep{DtorOp::FreePtr, 44, 0x034cc350u, 44u, 0u, -1},
                                            DtorStep{DtorOp::Call2, 8, 0x0386d2a0u, 2u}>));
BOTW_EXPORT(0x0369f134, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x036a00acu, 0u}>));
BOTW_EXPORT(0x0369f38c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x036a00acu, 0u}>));
BOTW_EXPORT(0x0369fef0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x036a00acu, 0u}>));
BOTW_EXPORT(0x036a0560, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x036a00acu, 0u}>));
BOTW_EXPORT(0x036b78b0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 120, 0x10304be0u},
                                            DtorStep{DtorOp::StoreU32, 124, 0x10304bf8u},
                                            DtorStep{DtorOp::Call2, 0, 0x03994e5cu, 0u}>));
BOTW_EXPORT(0x036e8384, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x036e82e8u},
                                            DtorStep{DtorOp::Call2, 4, 0x0420cd64u, 512u}>));
BOTW_EXPORT(0x036f0090, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x039280f0u, 0u}>));
BOTW_EXPORT(0x036f0224, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x039270ecu, 0u}>));
BOTW_EXPORT(0x037023bc, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x1030a394u},
                                            DtorStep{DtorOp::StoreU32, 16, 0x1030a3a4u},
                                            DtorStep{DtorOp::Call1, 0, 0x03abdcd4u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a5ab4u, 0u}>));
BOTW_EXPORT(0x0370a8a4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03929990u, 0u}>));
BOTW_EXPORT(0x0377a790, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 3u}>));
BOTW_EXPORT(0x03788bc0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 732, 0x034ebf38u, 2u},
                                            DtorStep{DtorOp::Call2, 88, 0x0420cd64u, 8u}>));
BOTW_EXPORT(0x03788ddc, (&destroyKsysObject<DtorStep{DtorOp::Call2, 100, 0x037ddac4u, 2u}>));
BOTW_EXPORT(0x03788f20, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030bb79cu, 2u}>));
BOTW_EXPORT(0x0378d650, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378c734u}>));
BOTW_EXPORT(0x0378d72c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 256u}>));
BOTW_EXPORT(0x0378d810, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x03794a10, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030eb73cu, 2u}>));
BOTW_EXPORT(0x03794c98, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x03794b1cu}>));
BOTW_EXPORT(0x037b4d08, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x037b5a20, (&destroyKsysObject<DtorStep{DtorOp::Call2, 84, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x037b9460, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x037b92e4u}>));
BOTW_EXPORT(0x037cb484, (&destroyKsysObject<DtorStep{DtorOp::Call2, 44, 0x031a7810u, 2u},
                                            DtorStep{DtorOp::StoreU32, 24, 0x1031c770u}>));
BOTW_EXPORT(0x037d24c4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0308f7b8u, 0u}>));
BOTW_EXPORT(0x037d385c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 8, 0x1031d084u},
                                            DtorStep{DtorOp::Call1, 0, 0x037d3800u}>));
BOTW_EXPORT(0x037d38ec, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 32, 0x1031d1c8u},
                                            DtorStep{DtorOp::Call2, 204, 0x0394a5a0u, 2u},
                                            DtorStep{DtorOp::Call2, 200, 0x037d38c0u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x0309d2e0u, 0u}>));
BOTW_EXPORT(0x037d4acc, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 80, 0x1031d268u},
                                            DtorStep{DtorOp::StoreU32, 40, 0x1031d288u},
                                            DtorStep{DtorOp::Call1, 0, 0x0309f8ccu},
                                            DtorStep{DtorOp::Call2, 28, 0x030a5ab4u, 0u}>));
BOTW_EXPORT(0x037d69dc, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03626148u, 0u}>));
BOTW_EXPORT(0x037d6df0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03626148u, 0u}>));
BOTW_EXPORT(0x037d790c,
            (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 112, 0x1031d924u},
                                DtorStep{DtorOp::FreePtr, 124, 0x03629570u, 124u, 0u, -1},
                                DtorStep{DtorOp::Call1, 0, 0x037d8200u},
                                DtorStep{DtorOp::Call2, 0, 0x037d8260u, 0u}>));
BOTW_EXPORT(0x037d7da4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x1031d9bcu},
                                            DtorStep{DtorOp::StoreU32, 24, 0x1031d9acu},
                                            DtorStep{DtorOp::Call2, 0, 0x037d6fecu, 0u}>));
BOTW_EXPORT(0x037d8260, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 112, 0x1031daf4u},
                                            DtorStep{DtorOp::Call1, 0, 0x037d8200u},
                                            DtorStep{DtorOp::Call2, 40, 0x03626f08u, 2u}>));
BOTW_EXPORT(0x037d8d8c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 296, 0x1031db84u},
                                            DtorStep{DtorOp::Call1, 0, 0x037d8c10u},
                                            DtorStep{DtorOp::Call2, 192, 0x03626f08u, 2u},
                                            DtorStep{DtorOp::Call2, 128, 0x03626f08u, 2u},
                                            DtorStep{DtorOp::Call2, 68, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 8, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x037dda1c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 4, 0x030bb79cu, 2u}>));
BOTW_EXPORT(0x037ddac4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x037e6024u, 0u}>));
BOTW_EXPORT(0x037de010, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 172, 0x1031e740u},
                                            DtorStep{DtorOp::Call1, 0, 0x037ddf00u},
                                            DtorStep{DtorOp::Call2, 56, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x037e049c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x1031ee28u},
                                            DtorStep{DtorOp::StoreU32, 32, 0x1031ee38u},
                                            DtorStep{DtorOp::Call2, 276, 0x034fc3a8u, 0u},
                                            DtorStep{DtorOp::Call2, 184, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 124, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 64, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x037e58bcu, 0u}>));
BOTW_EXPORT(0x037e58bc, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x1031ef28u},
                                            DtorStep{DtorOp::Call2, 0, 0x030b7184u, 0u}>));
BOTW_EXPORT(0x037e6024, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 44, 0x1031f334u},
                                            DtorStep{DtorOp::Call1, 0, 0x037e5f68u},
                                            DtorStep{DtorOp::Call2, 12, 0x03629580u, 2u}>));
BOTW_EXPORT(0x037fc104, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 56, 0x103206c4u},
                                            DtorStep{DtorOp::Call2, 0, 0x04214ad4u, 0u}>));
BOTW_EXPORT(0x0381bb80, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x10322f08u},
                                            DtorStep{DtorOp::StoreU32, 52, 0x10322f38u},
                                            DtorStep{DtorOp::Call1, 0, 0x0381b824u},
                                            DtorStep{DtorOp::Call2, 0, 0x030b7184u, 0u}>));
BOTW_EXPORT(0x0381f0a4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x10322ff4u},
                                            DtorStep{DtorOp::Call1, 0, 0x0381f06cu},
                                            DtorStep{DtorOp::Call2, 20, 0x0381f4f0u, 2u},
                                            DtorStep{DtorOp::Call2, 4, 0x03823210u, 2u}>));
BOTW_EXPORT(0x0381f4f0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x10323134u},
                                            DtorStep{DtorOp::Call1, 0, 0x0381f410u},
                                            DtorStep{DtorOp::Call2, 0, 0x03823210u, 0u}>));
BOTW_EXPORT(0x0383de60, (&destroyKsysObject<DtorStep{DtorOp::Call2, 12292, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 4036, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 388, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x038405e4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 20, 0x10325c98u},
                                            DtorStep{DtorOp::Call1, 0, 0x038404b0u}>));
BOTW_EXPORT(0x0384a4f8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03a4da8cu, 0u}>));
BOTW_EXPORT(0x0384bb94, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0384bb3cu}>));
BOTW_EXPORT(0x0384c178, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0384c02cu},
                                            DtorStep{DtorOp::Call2, 8, 0x037e6024u, 2u}>));
BOTW_EXPORT(0x0385c90c, (&destroyKsysObject<DtorStep{DtorOp::Call1, 0, 0x0385c824u}>));
BOTW_EXPORT(0x0385f834, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 16u}>));
BOTW_EXPORT(0x0386ce30, (&destroyKsysObject<DtorStep{DtorOp::Call1, 224, 0x0378da14u},
                                            DtorStep{DtorOp::Call2, 16, 0x03176280u, 2u}>));
BOTW_EXPORT(0x0386cf00, (&destroyKsysObject<DtorStep{DtorOp::Call2, 192, 0x0396aee0u, 2u},
                                            DtorStep{DtorOp::Call2, 8, 0x030c18dcu, 2u}>));
BOTW_EXPORT(0x0388213c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x1032be60u},
                                            DtorStep{DtorOp::Call2, 0, 0x037e58bcu, 0u}>));
BOTW_EXPORT(
    0x03893c68,
    (&destroyKsysObject<
        DtorStep{DtorOp::StoreU32, 0, 0x1032dfa8u}, DtorStep{DtorOp::Call1, 0, 0x03892764u},
        DtorStep{DtorOp::Call2, 0, 0x030b7184u, 0u}>)); // ksys::res::GameSaveData::~GameSaveData
BOTW_EXPORT(0x038a0f40, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x1032f9e4u},
                                            DtorStep{DtorOp::Call1, 0, 0x038a0dc0u}>));
BOTW_EXPORT(0x038a4f50, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x1032fc24u},
                                            DtorStep{DtorOp::StoreU32, 16, 0x1032fc34u},
                                            DtorStep{DtorOp::Call1, 0, 0x03abdcd4u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a5ab4u, 0u}>));
BOTW_EXPORT(0x038a4fc4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 160, 0x03a4da8cu, 0u}>));
BOTW_EXPORT(0x038a5018, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 4u}>));
BOTW_EXPORT(0x038ad448, (&destroyKsysObject<DtorStep{DtorOp::Call2, 544, 0x038eaafcu, 2u}>));
BOTW_EXPORT(0x038ad49c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 544, 0x038eaafcu, 2u}>));
BOTW_EXPORT(0x038b0020, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x10330ba0u},
                                            DtorStep{DtorOp::StoreU32, 16, 0x10330bb0u},
                                            DtorStep{DtorOp::Call1, 0, 0x03abdcd4u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a5ab4u, 0u}>));
BOTW_EXPORT(0x038b2e4c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x10330e80u},
                                            DtorStep{DtorOp::StoreU32, 16, 0x10330e90u},
                                            DtorStep{DtorOp::Call1, 0, 0x03abdcd4u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a5ab4u, 0u}>));
BOTW_EXPORT(0x038b2f14, (&destroyKsysObject<DtorStep{DtorOp::Call2, 1512, 0x03a75b14u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 3u}>));
BOTW_EXPORT(0x038b35e8, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x10331228u},
                                            DtorStep{DtorOp::StoreU32, 16, 0x10331238u},
                                            DtorStep{DtorOp::Call1, 0, 0x03abdcd4u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a5ab4u, 0u}>));
BOTW_EXPORT(0x038b5654, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x10331384u},
                                            DtorStep{DtorOp::StoreU32, 16, 0x10331394u},
                                            DtorStep{DtorOp::Call1, 0, 0x03abdcd4u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a5ab4u, 0u}>));
BOTW_EXPORT(0x038b5bb8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x038b6bd0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 80, 0x03a83798u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x038b5bb8u, 0u}>));
BOTW_EXPORT(0x038b7cb0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 80, 0x03a83798u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x038b5bb8u, 0u}>));
BOTW_EXPORT(0x038b84b8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 80, 0x03a83798u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x038b5bb8u, 0u}>));
BOTW_EXPORT(0x038b97c0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 80, 0x03a83798u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x038b5bb8u, 0u}>));
BOTW_EXPORT(0x038ba29c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 80, 0x03a83798u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x038b5bb8u, 0u}>));
BOTW_EXPORT(0x038bb974, (&destroyKsysObject<DtorStep{DtorOp::Call2, 80, 0x03a83798u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x038b5bb8u, 0u}>));
BOTW_EXPORT(0x038bc86c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 80, 0x03a83798u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x038b5bb8u, 0u}>));
BOTW_EXPORT(0x038bf1d8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03b2458cu, 0u}>));
BOTW_EXPORT(0x038c1e74, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x10332048u},
                                            DtorStep{DtorOp::StoreU32, 16, 0x10332058u},
                                            DtorStep{DtorOp::Call1, 0, 0x03abdcd4u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a5ab4u, 0u}>));
BOTW_EXPORT(0x038cc2f4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 8u}>));
BOTW_EXPORT(0x038cd394, (&destroyKsysObject<DtorStep{DtorOp::Call2, 100, 0x030bb79cu, 2u},
                                            DtorStep{DtorOp::Call2, 40, 0x030bb79cu, 2u}>));
BOTW_EXPORT(0x038cd928, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 104, 0x1033270cu},
                                            DtorStep{DtorOp::Call1, 0, 0x038cd8bcu}>));
BOTW_EXPORT(0x038d16d8, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x103328fcu},
                                            DtorStep{DtorOp::StoreU32, 24, 0x1033296cu},
                                            DtorStep{DtorOp::Call2, 0, 0x037e58bcu, 0u}>));
BOTW_EXPORT(0x038d574c,
            (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 36, 0x10332ff0u},
                                DtorStep{DtorOp::FreePtr, 16, 0x03458948u, 16u, 0u, -1}>));
BOTW_EXPORT(0x038d9aa0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x10333398u},
                                            DtorStep{DtorOp::Call1, 0, 0x038d99b8u},
                                            DtorStep{DtorOp::Call2, 0, 0x034aa0f8u, 0u}>));
BOTW_EXPORT(0x038da3d4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x10333450u},
                                            DtorStep{DtorOp::Call1, 0, 0x038da2ecu},
                                            DtorStep{DtorOp::Call2, 0, 0x034aa0f8u, 0u}>));
BOTW_EXPORT(0x038db67c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x103336a0u},
                                            DtorStep{DtorOp::VirtualDelete, 4, 0x2cu, 3u, 1u}>));
BOTW_EXPORT(0x038ddbc0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 28, 0x0420cd64u, 36u}>));
BOTW_EXPORT(0x038ddc28, (&destroyKsysObject<DtorStep{DtorOp::Call2, 28, 0x0420cd64u, 32u}>));
BOTW_EXPORT(0x038df5a8, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x10334008u},
                                            DtorStep{DtorOp::Call2, 0, 0x030bbd6cu, 0u}>));
BOTW_EXPORT(0x038df89c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 44, 0x1033420cu},
                                            DtorStep{DtorOp::Call2, 0, 0x038df774u, 273981420u},
                                            DtorStep{DtorOp::FreePtr, 28, 0x0308e6d0u, 28u, 0u, -1},
                                            DtorStep{DtorOp::FreePtr, 36, 0x0308e6d0u, 36u, 0u, -1},
                                            DtorStep{DtorOp::Call1, 0, 0x0378da14u}>));
BOTW_EXPORT(0x038e011c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x10334370u},
                                            DtorStep{DtorOp::Call1, 0, 0x038e0058u}>));
BOTW_EXPORT(0x038e1cc8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 12208, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 12148, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 12088, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x038e6d98, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 24, 0x1033463cu},
                                            DtorStep{DtorOp::Call2, 0, 0x037e58bcu, 0u}>));
BOTW_EXPORT(0x038ea080, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x037e6024u, 2u}>));
BOTW_EXPORT(0x038ea840, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 6000u}>));
BOTW_EXPORT(0x038eae88, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x038eb5b0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x10334dd8u},
                                            DtorStep{DtorOp::Call2, 12, 0x035486b0u, 0u}>));
BOTW_EXPORT(0x038ee35c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x10335270u},
                                            DtorStep{DtorOp::Call1, 0, 0x038ee288u}>));
BOTW_EXPORT(0x038efa9c, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x03580150u, 0u}>));
BOTW_EXPORT(0x038efaf0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 800, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 4, 0x0420cd64u, 6u}>));
BOTW_EXPORT(0x038f0ba0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 220, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x038f0bf4, (&destroyKsysObject<DtorStep{DtorOp::Call2, 0, 0x0420cd64u, 12u}>));
BOTW_EXPORT(0x038f1eac, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 0, 0x10335a30u},
                                            DtorStep{DtorOp::StoreU32, 4, 0x10335a50u},
                                            DtorStep{DtorOp::Call1, 0, 0x038f1e10u},
                                            DtorStep{DtorOp::Call2, 36, 0x030bb614u, 2u}>));
BOTW_EXPORT(0x038f61b0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 56, 0x10335f5cu},
                                            DtorStep{DtorOp::Call2, 184, 0x030bf26cu, 2u},
                                            DtorStep{DtorOp::StoreU32, 56, 0x10335e8cu}>));
BOTW_EXPORT(0x039164d8, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 60, 0x10339008u},
                                            DtorStep{DtorOp::Call1, 0, 0x03911980u}>));
BOTW_EXPORT(0x03917a7c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 636, 0x1033929cu},
                                            DtorStep{DtorOp::Call1, 0, 0x03917a10u}>));
BOTW_EXPORT(0x0393f020, (&destroyKsysObject<DtorStep{DtorOp::Call2, 112, 0x030bb614u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x036276c8u, 0u}>));
BOTW_EXPORT(0x039434b0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 116, 0x1033f200u},
                                            DtorStep{DtorOp::Call2, 348, 0x03a83798u, 2u},
                                            DtorStep{DtorOp::Call2, 216, 0x0420cd64u, 3u},
                                            DtorStep{DtorOp::Call2, 0, 0x039992f8u, 0u}>));
BOTW_EXPORT(0x03948284, (&destroyKsysObject<DtorStep{DtorOp::Call1, 320, 0x0378da14u},
                                            DtorStep{DtorOp::Call2, 0, 0x037d790cu, 0u}>));
BOTW_EXPORT(0x0394afa4, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 28, 0x1033fe40u},
                                            DtorStep{DtorOp::StoreU32, 92, 0x1033fe50u},
                                            DtorStep{DtorOp::Call2, 0, 0x03099488u, 0u}>));
BOTW_EXPORT(0x0394b798, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 16, 0x1033ff38u},
                                            DtorStep{DtorOp::Call2, 4, 0x0394b54cu, 0u}>));
BOTW_EXPORT(0x0396daf0, (&destroyKsysObject<DtorStep{DtorOp::Call2, 192, 0x03a83798u, 2u},
                                            DtorStep{DtorOp::Call2, 148, 0x03a83798u, 2u},
                                            DtorStep{DtorOp::Call2, 104, 0x03a83798u, 2u},
                                            DtorStep{DtorOp::Call2, 60, 0x03a83798u, 2u},
                                            DtorStep{DtorOp::Call2, 16, 0x03a83798u, 2u}>));
BOTW_EXPORT(0x03975f08, (&destroyKsysObject<DtorStep{DtorOp::Call2, 8, 0x039e4020u, 2u}>));
BOTW_EXPORT(0x039763f8, (&destroyKsysObject<DtorStep{DtorOp::Call2, 7696, 0x0420cd64u, 6u},
                                            DtorStep{DtorOp::Call2, 7296, 0x03a77990u, 2u},
                                            DtorStep{DtorOp::Call2, 6952, 0x03a774c4u, 2u},
                                            DtorStep{DtorOp::Call2, 6608, 0x03a774c4u, 2u},
                                            DtorStep{DtorOp::Call2, 6564, 0x03a83798u, 2u},
                                            DtorStep{DtorOp::Call2, 4704, 0x0420cd64u, 5u},
                                            DtorStep{DtorOp::Call2, 8, 0x0420cd64u, 2u}>));
BOTW_EXPORT(0x039790ac, (&destroyKsysObject<DtorStep{DtorOp::Call2, 24, 0x03a774c4u, 2u}>));
BOTW_EXPORT(0x03979100, (&destroyKsysObject<DtorStep{DtorOp::Call2, 1988, 0x03a77990u, 2u},
                                            DtorStep{DtorOp::Call2, 1924, 0x03a75b14u, 2u}>));
BOTW_EXPORT(0x0397a3e0, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x10348318u},
                                            DtorStep{DtorOp::StoreU32, 16, 0x10348328u},
                                            DtorStep{DtorOp::Call1, 0, 0x03abdcd4u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a5ab4u, 0u}>));
BOTW_EXPORT(0x0397affc, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x1034879cu},
                                            DtorStep{DtorOp::Call1, 0, 0x0397af70u},
                                            DtorStep{DtorOp::Call2, 428, 0x03aee2ccu, 2u},
                                            DtorStep{DtorOp::Call2, 80, 0x03a774c4u, 2u},
                                            DtorStep{DtorOp::Call2, 16, 0x03a75b14u, 2u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a5ab4u, 0u}>));
BOTW_EXPORT(0x0397bb2c, (&destroyKsysObject<DtorStep{DtorOp::StoreU32, 12, 0x10348708u},
                                            DtorStep{DtorOp::StoreU32, 16, 0x10348718u},
                                            DtorStep{DtorOp::Call1, 0, 0x03abdcd4u},
                                            DtorStep{DtorOp::Call2, 0, 0x030a5ab4u, 0u}>));

} // namespace ksys

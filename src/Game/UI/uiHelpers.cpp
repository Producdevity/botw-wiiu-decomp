// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace uking::ui {

namespace {

constexpr u32 kIDisposerDtorAddr = 0x030a5ab4u;
constexpr u32 kOperatorDeleteAddr = 0x0308e6d0u;

template <u32 VtblAddr, u32 DisposerPtrAddr, u32 InstancePtrAddr, u32 DtorSlot>
[[maybe_unused]] void destroySingletonDisposer(void* self, s32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(static_cast<u8*>(self) + 0x0c) = VtblAddr;
    auto* disp_slot = botw::guest_to_host<gptr<void>>(DisposerPtrAddr);
    if (static_cast<void*>(*disp_slot) == self) {
        *disp_slot = nullptr;
        auto* inst_slot = botw::guest_to_host<gptr<u8>>(InstancePtrAddr);
        u8* inst = *inst_slot;
        const u32 inst_vtbl = *reinterpret_cast<const be<u32>*>(inst);
        const u32 dtor_fn = *botw::guest_to_host<const be<u32>>(inst_vtbl + DtorSlot);
        botw::abi::call<void>(dtor_fn, inst, 2);
        *inst_slot = nullptr;
    }
#endif
    botw::abi::call<void>(kIDisposerDtorAddr, self, 0);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDeleteAddr, self);
}

template <u32 G0, u32 S0, u32 G1, u32 S1, u32 G2, u32 S2, u32 G3, u32 S3>
[[maybe_unused]] void* getGuardedTypeChain4(const void* self) {
    (void)self;
#if BOTW_GUEST_LAYOUT
    auto* g0 = botw::guest_to_host<be<u32>>(G0);
    auto* s0 = botw::guest_to_host<be<u32>>(S0);
    if (static_cast<u32>(*g0) == 0u) {
        *g0 = 1u;
        auto* g1 = botw::guest_to_host<be<u32>>(G1);
        if (static_cast<u32>(*g1) == 0u) {
            *g1 = 1u;
            auto* g2 = botw::guest_to_host<be<u32>>(G2);
            if (static_cast<u32>(*g2) == 0u) {
                *g2 = 1u;
                auto* g3 = botw::guest_to_host<be<u32>>(G3);
                if (static_cast<u32>(*g3) == 0u) {
                    *g3 = 1u;
                    *botw::guest_to_host<be<u32>>(S3) = 0u;
                }
                *botw::guest_to_host<be<u32>>(S2) = S3;
            }
            *botw::guest_to_host<be<u32>>(S1) = S2;
        }
        *s0 = S1;
    }
    return s0;
#else
    return nullptr;
#endif
}

} // namespace

BOTW_EXPORT(0x02adbfec, (&destroySingletonDisposer<0x101a7e24u, 0x10463c30u, 0x10463c2cu, 0xcu>));
BOTW_EXPORT(0x02b1d0c8, (&destroySingletonDisposer<0x101abd9cu, 0x10463c64u, 0x10463c60u, 0xcu>));
BOTW_EXPORT(0x02dc8d90, (&destroySingletonDisposer<0x101ebd94u, 0x10464080u, 0x1046407cu, 0xcu>));
BOTW_EXPORT(0x02de1a24, (&destroySingletonDisposer<0x101ee200u, 0x104640c4u, 0x104640c0u, 0x14u>));
BOTW_EXPORT(0x02de2e48, (&destroySingletonDisposer<0x101ee32cu, 0x104640d4u, 0x104640d0u, 0xcu>));
BOTW_EXPORT(0x02de36c4, (&destroySingletonDisposer<0x101ee374u, 0x104640dcu, 0x104640d8u, 0x14u>));
BOTW_EXPORT(0x02de5cd4, (&destroySingletonDisposer<0x101ee688u, 0x10464190u, 0x1046418cu, 0xcu>));
BOTW_EXPORT(0x02de65a4, (&destroySingletonDisposer<0x101ee8c4u, 0x104641a0u, 0x1046419cu, 0xcu>));
BOTW_EXPORT(0x02e280a0, (&destroySingletonDisposer<0x10212c94u, 0x10467bdcu, 0x10467bd8u, 0xcu>));
BOTW_EXPORT(0x02e2b95c, (&destroySingletonDisposer<0x10212fbcu, 0x10467becu, 0x10467be8u, 0xcu>));
BOTW_EXPORT(0x02e32b10, (&destroySingletonDisposer<0x102134c0u, 0x10467c00u, 0x10467bfcu, 0x14u>));
BOTW_EXPORT(0x02e35bac, (&destroySingletonDisposer<0x10213b2cu, 0x10467c38u, 0x10467c34u, 0xcu>));
BOTW_EXPORT(0x02e4212c, (&destroySingletonDisposer<0x10214f14u, 0x10467c84u, 0x10467c80u, 0xcu>));
BOTW_EXPORT(0x02e5464c, (&destroySingletonDisposer<0x10216118u, 0x10467cc4u, 0x10467cc0u, 0xcu>));
BOTW_EXPORT(0x02e88224, (&destroySingletonDisposer<0x10218714u, 0x1046987cu, 0x10469878u, 0xcu>));
BOTW_EXPORT(0x02e893b4, (&destroySingletonDisposer<0x10218758u, 0x10469898u, 0x10469894u, 0xcu>));
BOTW_EXPORT(0x02e8ba28, (&destroySingletonDisposer<0x10218810u, 0x104698a0u, 0x1046989cu, 0xcu>));
BOTW_EXPORT(0x02e8d0c8, (&destroySingletonDisposer<0x10218cc8u, 0x104698ccu, 0x104698c8u, 0xcu>));
BOTW_EXPORT(0x02e90468, (&destroySingletonDisposer<0x10218d50u, 0x104698d4u, 0x104698d0u, 0xcu>));
BOTW_EXPORT(0x02eaa8c4, (&destroySingletonDisposer<0x1021b460u, 0x104698fcu, 0x104698f8u, 0xcu>));
BOTW_EXPORT(0x02eab3b8, (&destroySingletonDisposer<0x1021b480u, 0x10469904u, 0x10469900u, 0xcu>));
BOTW_EXPORT(0x02ec8280, (&destroySingletonDisposer<0x1021c01cu, 0x10469a34u, 0x10469a30u, 0xcu>));
BOTW_EXPORT(0x02ec9bb4, (&destroySingletonDisposer<0x1021c24cu, 0x10469a7cu, 0x10469a78u, 0xcu>));
BOTW_EXPORT(0x03047620, (&destroySingletonDisposer<0x10259b64u, 0x1046bd98u, 0x1046bd94u, 0xcu>));
BOTW_EXPORT(0x03059d3c, (&destroySingletonDisposer<0x1025aae8u, 0x1046bddcu, 0x1046bdd8u, 0xcu>));

} // namespace uking::ui

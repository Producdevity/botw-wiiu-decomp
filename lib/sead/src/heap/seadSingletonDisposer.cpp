// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace sead {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kIDisposerDtorAddr = 0x030a5ab4u;
constexpr u32 kOperatorDeleteAddr = 0x0308e6d0u;
#endif

template <u32 VtblAddr, u32 SInstanceAddr, u32 SDisposerAddr>
[[maybe_unused]] void destroySingletonDisposer(u8* self, u32 flags) {
    if (self == nullptr)
        return;

#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(self + 0x0cu) = VtblAddr;
    auto* s_inst = botw::guest_to_host<be<u32>>(SInstanceAddr);
    if (static_cast<u32>(*s_inst) == botw::host_to_guest(self)) {
        *s_inst = 0u;
        auto* s_disp = botw::guest_to_host<be<u32>>(SDisposerAddr);
        const u32 disp = *s_disp;
        const u32 disp_vtbl = *botw::guest_to_host<be<u32>>(disp);
        const u32 disp_dtor = *botw::guest_to_host<be<u32>>(disp_vtbl + 0x0cu);
        botw::abi::call<void>(disp_dtor, disp, 2u);
        *s_disp = 0u;
    }
    botw::abi::call<void>(kIDisposerDtorAddr, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDeleteAddr, self);
#else
    (void)flags;
#endif
}

} // namespace

BOTW_EXPORT(0x030a3744, &destroySingletonDisposer<0x10260918u, 0x1046c88cu, 0x1046c888u>);
BOTW_EXPORT(0x030a43a8, &destroySingletonDisposer<0x102609f8u, 0x1046c894u, 0x1046c890u>);
BOTW_EXPORT(0x030bba94, &destroySingletonDisposer<0x1027ac84u, 0x1046c924u, 0x1046c920u>);
BOTW_EXPORT(0x030c0e08, &destroySingletonDisposer<0x1027b470u, 0x1046c940u, 0x1046c93cu>);
BOTW_EXPORT(0x030c649c, &destroySingletonDisposer<0x1027b8acu, 0x1046c958u, 0x1046c954u>);
BOTW_EXPORT(0x030dd094, &destroySingletonDisposer<0x1027cf2cu, 0x1046c9f4u, 0x1046c9f0u>);
BOTW_EXPORT(0x039a4044, &destroySingletonDisposer<0x1034b8a0u, 0x1047dc3cu, 0x1047dc38u>);
BOTW_EXPORT(0x039fe460, &destroySingletonDisposer<0x1035582cu, 0x1047e3f4u, 0x1047e3f0u>);
BOTW_EXPORT(0x03a04aa8, &destroySingletonDisposer<0x10356824u, 0x1047e3fcu, 0x1047e3f8u>);
BOTW_EXPORT(0x03a0992c, &destroySingletonDisposer<0x10356cd0u, 0x1047e404u, 0x1047e400u>);
BOTW_EXPORT(0x03a16064, &destroySingletonDisposer<0x103587acu, 0x1047e410u, 0x1047e40cu>);
BOTW_EXPORT(0x03a17494, &destroySingletonDisposer<0x1035899cu, 0x1047e418u, 0x1047e414u>);
BOTW_EXPORT(0x03a1a66c, &destroySingletonDisposer<0x1035919cu, 0x1047e420u, 0x1047e41cu>);
BOTW_EXPORT(0x03a1b80c, &destroySingletonDisposer<0x10359440u, 0x1047e430u, 0x1047e42cu>);
BOTW_EXPORT(0x03a1d1dc, &destroySingletonDisposer<0x10359ce4u, 0x1047e554u, 0x1047e550u>);
BOTW_EXPORT(0x03a36a34, &destroySingletonDisposer<0x1035d014u, 0x1047e624u, 0x1047e620u>);
BOTW_EXPORT(0x03a38068, &destroySingletonDisposer<0x1035d1fcu, 0x1047e62cu, 0x1047e628u>);
BOTW_EXPORT(0x03a42e38, &destroySingletonDisposer<0x1035ddccu, 0x1047e654u, 0x1047e650u>);
BOTW_EXPORT(0x03a545c8, &destroySingletonDisposer<0x1035eee4u, 0x1047e65cu, 0x1047e658u>);
BOTW_EXPORT(0x03a54a0c, &destroySingletonDisposer<0x1035ef54u, 0x1047e664u, 0x1047e660u>);
BOTW_EXPORT(0x03abc768, &destroySingletonDisposer<0x10369be0u, 0x1047eb80u, 0x1047eb7cu>);
BOTW_EXPORT(0x03abcd58, &destroySingletonDisposer<0x10369c88u, 0x1047eb88u, 0x1047eb84u>);
BOTW_EXPORT(0x03ac4f14, &destroySingletonDisposer<0x1036a248u, 0x1047eba0u, 0x1047eb9cu>);
BOTW_EXPORT(0x03adb710, &destroySingletonDisposer<0x1036cd2cu, 0x1047ebc4u, 0x1047ebc0u>);
BOTW_EXPORT(0x03ade240, &destroySingletonDisposer<0x1036cf6cu, 0x1047ebccu, 0x1047ebc8u>);
BOTW_EXPORT(0x03ade770, &destroySingletonDisposer<0x1036cfacu, 0x1047ec3cu, 0x1047ec38u>);
BOTW_EXPORT(0x03ae24c4, &destroySingletonDisposer<0x1036d7ecu, 0x1047ec4cu, 0x1047ec48u>);
BOTW_EXPORT(0x03ae444c, &destroySingletonDisposer<0x1036d89cu, 0x1047ec54u, 0x1047ec50u>);
BOTW_EXPORT(0x03aea32c, &destroySingletonDisposer<0x1036df90u, 0x1047ec7cu, 0x1047ec78u>);
BOTW_EXPORT(0x03b3e060, &destroySingletonDisposer<0x10374f70u, 0x1047ed2cu, 0x1047ed28u>);
BOTW_EXPORT(0x03b3ee44, &destroySingletonDisposer<0x10375064u, 0x1047ed34u, 0x1047ed30u>);
BOTW_EXPORT(0x03b3f81c, &destroySingletonDisposer<0x103751d8u, 0x1047ed3cu, 0x1047ed38u>);
BOTW_EXPORT(0x03b46ed4, &destroySingletonDisposer<0x10377df8u, 0x1047ed5cu, 0x1047ed58u>);
BOTW_EXPORT(0x03b49b34, &destroySingletonDisposer<0x1037819cu, 0x1047ee60u, 0x1047ee5cu>);
BOTW_EXPORT(0x03b4a4bc, &destroySingletonDisposer<0x10378290u, 0x1047ee68u, 0x1047ee64u>);
BOTW_EXPORT(0x03b561a0, &destroySingletonDisposer<0x103a54f8u, 0x1047ee78u, 0x1047ee74u>);
BOTW_EXPORT(0x03b87ba4, &destroySingletonDisposer<0x103c59e0u, 0x1047f020u, 0x1047f018u>);
BOTW_EXPORT(0x03b90da0, &destroySingletonDisposer<0x103c615cu, 0x1047f030u, 0x1047f028u>);
BOTW_EXPORT(0x03bd2138, &destroySingletonDisposer<0x103cea30u, 0x1047f0c0u, 0x1047f0bcu>);

} // namespace sead

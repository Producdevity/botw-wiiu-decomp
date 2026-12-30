// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace uking::ui {

namespace {

template <u32 Target, typename Ret = void, typename... Extra>
[[maybe_unused]] Ret forwardTail(void* a0, u32 a1, u32 a2, u32 a3, Extra... extra) {
    return botw::abi::tail_call<Ret>(Target, a0, a1, a2, a3, extra...);
}

template <u32 Target, typename Ret = void> [[maybe_unused]] Ret forwardTail1(void* a0) {
    return botw::abi::tail_call<Ret>(Target, a0);
}

template <u32 Target> [[maybe_unused]] u32 forwardTail2(void* a0, u32 a1) {
    return botw::abi::tail_call<u32>(Target, a0, a1);
}

template <u32 Target, s32 Offset, typename Ret = void, typename... Extra>
[[maybe_unused]] Ret forwardOffset(u8* self, u32 a1, u32 a2, u32 a3, Extra... extra) {
#if BOTW_GUEST_LAYOUT
    const u32 adjusted = botw::host_to_guest(self) + static_cast<u32>(Offset);
    return botw::abi::tail_call<Ret>(Target, adjusted, a1, a2, a3, extra...);
#else
    return botw::abi::tail_call<Ret>(Target, self + Offset, a1, a2, a3, extra...);
#endif
}

template <u32 Target, s32 Offset> [[maybe_unused]] u32 forwardOffset1(u8* self) {
#if BOTW_GUEST_LAYOUT
    const u32 adjusted = botw::host_to_guest(self) + static_cast<u32>(Offset);
    return botw::abi::tail_call<u32>(Target, adjusted);
#else
    return botw::abi::tail_call<u32>(Target, self + Offset);
#endif
}

template <u32 Target, s32 Offset, typename Ret = void, typename... Extra>
[[maybe_unused]] Ret forwardMember(u8* self, u32 a1, u32 a2, u32 a3, Extra... extra) {
    void* member = *reinterpret_cast<gptr<void>*>(self + Offset);
    return botw::abi::tail_call<Ret>(Target, member, a1, a2, a3, extra...);
}

template <u32 Target, s32 Offset, typename Ret = void, u32 ResultIfNull = 0u>
[[maybe_unused]] Ret forwardMemberIfNonNull(u8* self, u32 a1, u32 a2, u32 a3) {
    void* member = *reinterpret_cast<gptr<void>*>(self + Offset);
    if (member != nullptr)
        return botw::abi::tail_call<Ret>(Target, member, a1, a2, a3);
    return static_cast<Ret>(ResultIfNull);
}

template <u32 Target, u32 GlobalAddr, typename Ret = void>
[[maybe_unused]] Ret forwardGlobal(void* unused, u32 a1, u32 a2, u32 a3) {
    (void)unused;
#if BOTW_GUEST_LAYOUT
    void* obj = *botw::guest_to_host<gptr<void>>(GlobalAddr);
    return botw::abi::tail_call<Ret>(Target, obj, a1, a2, a3);
#else
    (void)a1;
    (void)a2;
    (void)a3;
    return Ret();
#endif
}

template <u32 Target, u32 GlobalAddr>
[[maybe_unused]] void forwardGlobalIfNonNull(void* unused, u32 a1, u32 a2, u32 a3) {
    (void)unused;
#if BOTW_GUEST_LAYOUT
    void* obj = *botw::guest_to_host<gptr<void>>(GlobalAddr);
    if (obj != nullptr)
        botw::abi::tail_call<void>(Target, obj, a1, a2, a3);
#else
    (void)a1;
    (void)a2;
    (void)a3;
#endif
}

template <u32 Target, u32 GlobalAddr, u32 FallbackAddr>
[[maybe_unused]] u32 forwardGlobalIfNonNullOrConst() {
#if BOTW_GUEST_LAYOUT
    void* obj = *botw::guest_to_host<gptr<void>>(GlobalAddr);
    if (obj != nullptr)
        return botw::abi::tail_call<u32>(Target, obj);
    return FallbackAddr;
#else
    return 0u;
#endif
}

template <u32 Target, u32 C4, typename Ret = void, typename... Extra>
[[maybe_unused]] Ret forwardConstArg1(void* self, u32 unused, u32 a2, u32 a3, Extra... extra) {
    (void)unused;
    return botw::abi::tail_call<Ret>(Target, self, C4, a2, a3, extra...);
}

template <u32 Target, u32 C4>
[[maybe_unused]] u32 forwardConstArg1Ret(void* self, u32 unused, u32 a2, u32 a3) {
    (void)unused;
    return botw::abi::tail_call<u32>(Target, self, C4, a2, a3);
}

template <u32 Target, u32 C4> [[maybe_unused]] u32 forwardConstArg1Unary(void* self) {
    return botw::abi::tail_call<u32>(Target, self, C4);
}

template <u32 Target, u32 C4, u32 C5> [[maybe_unused]] void forwardConstArg12(void* self) {
    botw::abi::tail_call<void>(Target, self, C4, C5);
}

template <u32 Target, u32 C4, u32 C5>
[[maybe_unused]] void forwardConstArg12AndArg1(void* self, u32 a1) {
    botw::abi::tail_call<void>(Target, self, C4, C5, a1);
}

template <u32 Target, u32 C3, typename Ret = void>
[[maybe_unused]] Ret forwardConstArg0(void* unused, u32 a1, u32 a2, u32 a3) {
    (void)unused;
    return botw::abi::tail_call<Ret>(Target, C3, a1, a2, a3);
}

template <u32 Target, u32 C5, typename Ret = void>
[[maybe_unused]] Ret forwardConstArg2(void* self, u32 a1, u32 unused, u32 a3) {
    (void)unused;
    return botw::abi::tail_call<Ret>(Target, self, a1, C5, a3);
}

// The forwarders below name exactly the arguments that their target reads. The ones above pass on
// all four of the first argument registers, because the target is only reached through a vtable.
template <u32 Target, typename Ret, typename... Args>
[[maybe_unused]] Ret forwardTailExact(Args... args) {
    return botw::abi::tail_call<Ret>(Target, args...);
}

template <u32 Target, s32 Offset, typename Ret, typename... Args>
[[maybe_unused]] Ret forwardOffsetExact(u8* self, Args... args) {
#if BOTW_GUEST_LAYOUT
    const u32 adjusted = botw::host_to_guest(self) + static_cast<u32>(Offset);
    return botw::abi::tail_call<Ret>(Target, adjusted, args...);
#else
    return botw::abi::tail_call<Ret>(Target, self + Offset, args...);
#endif
}

template <u32 Target, s32 Offset, typename Ret, typename... Args>
[[maybe_unused]] Ret forwardMemberExact(u8* self, Args... args) {
    void* member = *reinterpret_cast<gptr<void>*>(self + Offset);
    return botw::abi::tail_call<Ret>(Target, member, args...);
}

template <u32 Target, s32 Offset, u32 ResultIfNull, typename Ret, typename... Args>
[[maybe_unused]] Ret forwardMemberIfNonNullExact(u8* self, Args... args) {
    void* member = *reinterpret_cast<gptr<void>*>(self + Offset);
    if (member != nullptr)
        return botw::abi::tail_call<Ret>(Target, member, args...);
    return static_cast<Ret>(ResultIfNull);
}

template <u32 Target, u32 GlobalAddr, typename Ret, typename... Args>
[[maybe_unused]] Ret forwardGlobalExact(void* unused, Args... args) {
    (void)unused;
#if BOTW_GUEST_LAYOUT
    void* obj = *botw::guest_to_host<gptr<void>>(GlobalAddr);
    return botw::abi::tail_call<Ret>(Target, obj, args...);
#else
    (static_cast<void>(args), ...);
    return Ret();
#endif
}

template <u32 Target, u32 GlobalAddr, typename Ret, typename... Args>
[[maybe_unused]] Ret forwardGlobalIfNonNullExact(void* unused, Args... args) {
    (void)unused;
#if BOTW_GUEST_LAYOUT
    void* obj = *botw::guest_to_host<gptr<void>>(GlobalAddr);
    if (obj != nullptr)
        return botw::abi::tail_call<Ret>(Target, obj, args...);
#else
    (static_cast<void>(args), ...);
#endif
    return Ret();
}

template <u32 Target, u32 C3, typename Ret, typename... Args>
[[maybe_unused]] Ret forwardConstArg0Exact(void* unused, Args... args) {
    (void)unused;
    return botw::abi::tail_call<Ret>(Target, C3, args...);
}

template <u32 Target, u32 C4, typename Ret, typename... Args>
[[maybe_unused]] Ret forwardConstArg1Exact(void* self, u32 unused, Args... args) {
    (void)unused;
    return botw::abi::tail_call<Ret>(Target, self, C4, args...);
}

template <u32 Target, u32 C5, typename Ret, typename... Args>
[[maybe_unused]] Ret forwardConstArg2Exact(void* self, u32 a1, u32 unused, Args... args) {
    (void)unused;
    return botw::abi::tail_call<Ret>(Target, self, a1, C5, args...);
}

} // namespace

BOTW_EXPORT(0x02ae0578, (&forwardTailExact<0x02ae0540u, void, void*>));
BOTW_EXPORT(0x02ae0b84, (&forwardTailExact<0x02af8b40u, void, void*>));
BOTW_EXPORT(0x02ae2898, (&forwardTailExact<0x02ae2808u, u32, void*>));
BOTW_EXPORT(0x02af3134, (&forwardGlobal<0x0314a178u, 0x1046ccacu>));
BOTW_EXPORT(0x02af4128, (&forwardOffset<0x037965c0u, -240>));
BOTW_EXPORT(0x02af4130, (&forwardOffset<0x0379851cu, -236>));
BOTW_EXPORT(0x02af4138, (&forwardMemberIfNonNullExact<0x02b0b858u, 1360, 0u, void, u32>));
BOTW_EXPORT(0x02af4148, (&forwardMemberIfNonNullExact<0x02b0bc44u, 1360, 0u, void, u32>));
BOTW_EXPORT(0x02af4d34, (&forwardMemberIfNonNullExact<0x02b0b1c8u, 1360, 0u, void>));
BOTW_EXPORT(0x02af6428, (&forwardTail<0x0379ba94u, void, u32, u32, u32, u32>));
BOTW_EXPORT(0x02af642c, (&forwardMemberIfNonNullExact<0x02b0b444u, 1360, 0x1u, u32>));
BOTW_EXPORT(0x02af6c34, (&forwardTail<0x02b6fbe0u>));
BOTW_EXPORT(0x02af82d0, (&forwardTail<0x037988c4u, u32>));
BOTW_EXPORT(0x02af82e4, (&forwardTail<0x0379c1c4u, u32>));
BOTW_EXPORT(0x02afa618, (&forwardTail<0x037b4dd0u, u32>));
BOTW_EXPORT(0x02afa61c, (&forwardTail<0x037b4dd0u, u32>));
BOTW_EXPORT(0x02afa620, (&forwardTailExact<0x02b62774u, u32>));
BOTW_EXPORT(0x02afc214, (&forwardMemberIfNonNull<0x0317780cu, 4, u32>));
BOTW_EXPORT(0x02afca90, (&forwardTail<0x02af8b40u>));
BOTW_EXPORT(0x02afcd88, (&forwardTail<0x02afcd28u>));
BOTW_EXPORT(0x02afd124, (&forwardTail<0x02af8b40u>));
BOTW_EXPORT(0x02afff2c, (&forwardTailExact<0x02affeacu, void, void*>));
BOTW_EXPORT(0x02b04110, (&forwardTail<0x02b038e4u>));
BOTW_EXPORT(0x02b04114, (&forwardTail<0x02affeacu>));
BOTW_EXPORT(0x02b053a0, (&forwardTail<0x02af8b40u>));
BOTW_EXPORT(0x02b06c0c, (&forwardOffset<0x02b35cc8u, 32, u32>));
BOTW_EXPORT(0x02b06f40, (&forwardOffset<0x037965c0u, -240>));
BOTW_EXPORT(0x02b06f48, (&forwardOffset<0x0379851cu, -236>));
BOTW_EXPORT(0x02b07650, (&forwardConstArg0<0x02e19414u, 0x00000000u, u32>));
BOTW_EXPORT(0x02b080f8, (&forwardTail<0x037988c4u, u32>));
BOTW_EXPORT(0x02b0810c, (&forwardTail<0x0379c1c4u, u32>));
BOTW_EXPORT(0x02b0d1fc, (&forwardTail<0x02af8b40u>));
BOTW_EXPORT(0x02b0d4c8, (&forwardTail<0x02b0d468u>));
BOTW_EXPORT(0x02b0d868, (&forwardTail<0x02af8b40u>));
BOTW_EXPORT(0x02b1a484, (&forwardMemberIfNonNull<0x02b19408u, 8>));
BOTW_EXPORT(0x02b1b658, (&forwardMemberIfNonNullExact<0x03458474u, 40, 0u, void>));
BOTW_EXPORT(0x02b1cedc, (&forwardConstArg2Exact<0x02b1ce30u, 0x00000001u, void>));
BOTW_EXPORT(0x02b1cee4, (&forwardConstArg2Exact<0x02b1ce30u, 0x00000000u, void>));
BOTW_EXPORT(0x02b39438, (&forwardOffsetExact<0x02b393b8u, 16, void, u32, u32>));
BOTW_EXPORT(0x02b3d294, (&forwardTailExact<0x02b3d220u, void, void*>));
BOTW_EXPORT(0x02b3d298, (&forwardTailExact<0x02b3d294u, void, void*>));
BOTW_EXPORT(0x02b40030, (&forwardTail1<0x033a15d4u, u32>));
BOTW_EXPORT(0x02b4006c, (&forwardTailExact<0x033a18b8u, u32, void*>));
BOTW_EXPORT(0x02b489dc, (&forwardMemberIfNonNullExact<0x02b4efc8u, 116, 0u, u32, u32, u32>));
BOTW_EXPORT(0x02b4edf4, (&forwardTailExact<0x02b4ed8cu, u32, void*, u32>));
BOTW_EXPORT(0x02b53e18, (&forwardConstArg12AndArg1<0x0383e968u, 0x101af3ccu, 0x00000002u>));
BOTW_EXPORT(0x02b54c68, (&forwardConstArg12AndArg1<0x0383e968u, 0x101af400u, 0x00000002u>));
BOTW_EXPORT(0x02b54c7c, (&forwardConstArg12AndArg1<0x0383e968u, 0x101af408u, 0x00000002u>));
BOTW_EXPORT(0x02b54c90, (&forwardConstArg12AndArg1<0x0383e968u, 0x101af414u, 0x00000002u>));
BOTW_EXPORT(0x02b573d0, (&forwardOffset1<0x02b57190u, 572>));
BOTW_EXPORT(0x02b57ad8, (&forwardOffsetExact<0x02b57030u, 572, void, u32>));
BOTW_EXPORT(0x02b5beb0, (&forwardConstArg0Exact<0x02b5bb20u, 0x00000000u, u32>));
BOTW_EXPORT(0x02b5beb8, (&forwardConstArg0Exact<0x02b5bb20u, 0x00000001u, u32>));
BOTW_EXPORT(0x02b5bec0, (&forwardConstArg2<0x02b5bbccu, 0x00000000u, u32>));
BOTW_EXPORT(0x02b5bec8, (&forwardConstArg2Exact<0x02b5bbccu, 0x00000001u, u32>));
BOTW_EXPORT(0x02b5bed0, (&forwardConstArg1Exact<0x02b5bc54u, 0x00000000u, void>));
BOTW_EXPORT(0x02b5bed8, (&forwardConstArg1Exact<0x02b5bc54u, 0x00000001u, void>));
BOTW_EXPORT(0x02b5bee0, (&forwardConstArg1Exact<0x02b5bcc8u, 0x00000000u, u32>));
BOTW_EXPORT(0x02b5bee8, (&forwardConstArg1Exact<0x02b5bcc8u, 0x00000001u, u32>));
BOTW_EXPORT(0x02b5bef0, (&forwardConstArg2Exact<0x02b5bd38u, 0x00000000u, void>));
BOTW_EXPORT(0x02b5bef8, (&forwardConstArg2Exact<0x02b5bd38u, 0x00000001u, void>));
BOTW_EXPORT(0x02b5bf00, (&forwardConstArg2Exact<0x02b5bdbcu, 0x00000000u, void>));
BOTW_EXPORT(0x02b5bf08, (&forwardConstArg1Exact<0x02b5be40u, 0x00000000u, void>));
BOTW_EXPORT(0x02b5c9b0, (&forwardConstArg1Exact<0x02b5c744u, 0x00000000u, u32>));
BOTW_EXPORT(0x02b5d704, (&forwardConstArg1Exact<0x02b5c744u, 0x00000001u, u32>));
BOTW_EXPORT(0x02b62a40, (&forwardGlobalIfNonNullOrConst<0x02d49f40u, 0x10463f38u, 0x10549dd0u>));
BOTW_EXPORT(0x02b62bc4, (&forwardTailExact<0x02d41c44u, u32>));
BOTW_EXPORT(0x02b63230, (&forwardTail2<0x0339ece4u>));
BOTW_EXPORT(0x02b6659c, (&forwardTail2<0x0339e38cu>));
BOTW_EXPORT(0x02b665a0, (&forwardTail<0x0339e44cu>));
BOTW_EXPORT(0x02b68828,
            (&forwardTailExact<0x02b68678u, u32, void*, u32, u32, u32, f32, f32, f32, f32>));
BOTW_EXPORT(0x02b6ba28, (&forwardMember<0x02b6ba10u, 1276, u32>));
BOTW_EXPORT(0x02b71a30, (&forwardConstArg1Exact<0x0339488cu, 0xf3a5f416u, u32>));
BOTW_EXPORT(0x02b71a3c, (&forwardConstArg1Exact<0x0339488cu, 0xffb4932fu, u32>));
BOTW_EXPORT(0x02b738c0, (&forwardTailExact<0x0339ecd4u, void, void*, f32>));
BOTW_EXPORT(0x02b738c4, (&forwardTailExact<0x0339ee74u, void, void*, u32, f32>));
BOTW_EXPORT(0x02b738c8, (&forwardTail2<0x0339eec4u>));
BOTW_EXPORT(0x02b738cc, (&forwardTailExact<0x0339ef20u, void, void*, u32>));
BOTW_EXPORT(0x02b738d0, (&forwardTail<0x0339ef7cu>));
BOTW_EXPORT(0x02b749bc, (&forwardTail<0x030e2cb4u, u32>));
BOTW_EXPORT(0x02b78714, (&forwardOffset<0x02b786a8u, 4, u32>));
BOTW_EXPORT(0x02b7f998, (&forwardTail2<0x02b7f8a0u>));
BOTW_EXPORT(0x02dc1600, (&forwardTail<0x031b91c8u>));
BOTW_EXPORT(0x02dc882c, (&forwardOffsetExact<0x032bd490u, 116, void>));
BOTW_EXPORT(0x02dcb584, (&forwardConstArg1<0x02aa6df0u, 0x02dcb4a8u>));
BOTW_EXPORT(0x02dcb7b8, (&forwardConstArg1<0x02aa6df0u, 0x02dcb6dcu>));
BOTW_EXPORT(0x02dcb8a0, (&forwardConstArg1<0x02aa6df0u, 0x02dcb7c4u>));
BOTW_EXPORT(0x02dcba9c, (&forwardConstArg1<0x02aa6df0u, 0x02dcb8acu>));
BOTW_EXPORT(0x02dcdfc0, (&forwardGlobalIfNonNullExact<0x0361817cu, 0x1047b3e4u, void, u32>));
BOTW_EXPORT(0x02dd3f64, (&forwardConstArg1Exact<0x02dd3da8u, 0x00000000u, void>));
BOTW_EXPORT(0x02dd6a5c, (&forwardConstArg1Exact<0x02dd3da8u, 0x00000001u, void>));
BOTW_EXPORT(0x02ddf554, (&forwardGlobalExact<0x031ca674u, 0x1046d3acu, u32>));
BOTW_EXPORT(0x02de09e0, (&forwardGlobalExact<0x031cb284u, 0x1046d3acu, u32>));
BOTW_EXPORT(0x02de16fc, (&forwardOffset<0x02de1be4u, -1412>));
BOTW_EXPORT(0x02de3770, (&forwardOffset<0x02de4314u, -4>));
BOTW_EXPORT(0x02de37fc, (&forwardOffset<0x02de3778u, -4>));
BOTW_EXPORT(0x02de3da0, (&forwardOffset<0x02de3b88u, -4>));
BOTW_EXPORT(0x02de414c, (&forwardTailExact<0x02de3eccu, void, void*>));
BOTW_EXPORT(0x02de505c, (&forwardTail<0x02e3885cu>));
BOTW_EXPORT(0x02de5f38, (&forwardConstArg1Exact<0x02e3895cu, 0x00000000u, void>));
BOTW_EXPORT(0x02e141c8, (&forwardTail<0x02de6bf4u>));
BOTW_EXPORT(0x02e1d56c, (&forwardTailExact<0x033a4628u, u32, void*, u32>));
BOTW_EXPORT(0x02e1d570, (&forwardTailExact<0x033a49d8u, void, void*, u32, u32>));
BOTW_EXPORT(0x02e1d574, (&forwardTailExact<0x033a4a58u, u32, void*, u32>));
BOTW_EXPORT(0x02e1d578, (&forwardTail2<0x033a4d94u>));
BOTW_EXPORT(0x02e1d57c, (&forwardTailExact<0x033a5144u, void, void*, u32, u32>));
BOTW_EXPORT(0x02e270f4, (&forwardTail<0x02e26dd0u>));
BOTW_EXPORT(0x02e2a320, (&forwardOffset1<0x0378da14u, 148>));
BOTW_EXPORT(0x02e2a59c, (&forwardOffset1<0x0378da88u, 160>));
BOTW_EXPORT(0x02e2bd8c, (&forwardOffset<0x02e2bd08u, -4>));
BOTW_EXPORT(0x02e2ed48, (&forwardMemberIfNonNullExact<0x03290064u, 80, 0x1u, u32>));
BOTW_EXPORT(0x02e314ec, (&forwardMemberIfNonNullExact<0x02b0717cu, 40, 0u, void>));
BOTW_EXPORT(0x02e33750, (&forwardTail<0x03046fc0u>));
BOTW_EXPORT(0x02e3576c, (&forwardConstArg0Exact<0x02e351fcu, 0x105296b4u, u32>));
BOTW_EXPORT(0x02e35b5c, (&forwardConstArg0Exact<0x02e351fcu, 0x105296b4u, u32>));
BOTW_EXPORT(0x02e37efc, (&forwardConstArg1Exact<0x034cc2ccu, 0x00000000u, u32>));
BOTW_EXPORT(0x02e382a0, (&forwardTailExact<0x034c9f68u, void, void*, u32>));
BOTW_EXPORT(0x02e382a4, (&forwardTailExact<0x034ca034u, void, void*, u32>));
BOTW_EXPORT(0x02e38dfc, (&forwardOffsetExact<0x037e7300u, 1192, u32>));
BOTW_EXPORT(0x02e3bf18, (&forwardConstArg0<0x02e175b4u, 0x00000000u, u32>));
BOTW_EXPORT(0x02e3dc34, (&forwardOffsetExact<0x037e5f68u, 6524, void>));
BOTW_EXPORT(0x02e3f00c, (&forwardConstArg12<0x02e3eddcu, 0x00000001u, 0x00000001u>));
BOTW_EXPORT(0x02e40710, (&forwardOffset<0x02e36d74u, 6064, u32>));
BOTW_EXPORT(0x02e47918, (&forwardTailExact<0x03095240u, u32, void*>));
BOTW_EXPORT(0x02e563e0, (&forwardTailExact<0x02e56268u, void, void*, u32>));
BOTW_EXPORT(0x02e58cec, (&forwardTailExact<0x02e5512cu, void>));
BOTW_EXPORT(0x02e5f7a4, (&forwardTailExact<0x02e5f770u, void, void*>));
BOTW_EXPORT(0x02e65bb4, (&forwardTailExact<0x02e586e0u, u32>));
BOTW_EXPORT(0x02e65bb8, (&forwardTailExact<0x02e65bb4u, u32>));
BOTW_EXPORT(0x02e65c9c, (&forwardTailExact<0x02e65c6cu, u32>));
BOTW_EXPORT(0x02e665e0, (&forwardOffset<0x03625e00u, 24>));
BOTW_EXPORT(0x02e6a92c, (&forwardOffset<0x02e6aa24u, -44>));
BOTW_EXPORT(0x02e6a934, (&forwardOffset<0x02e6ab14u, -44>));
BOTW_EXPORT(0x02e71cf4, (&forwardTail<0x02e7195cu>));
BOTW_EXPORT(0x02e71d58, (&forwardOffset<0x02e6b8c0u, 116>));
BOTW_EXPORT(0x02e71e64, (&forwardOffset<0x02e71518u, 832, void, u32, u32, u32, u32>));
BOTW_EXPORT(0x02e7c674, (&forwardTailExact<0x02e7c510u, void, void*, u32>));
BOTW_EXPORT(0x02e7d2e4, (&forwardTailExact<0x02e7d254u, void, void*, u32, u32>));
BOTW_EXPORT(0x02e7ee84, (&forwardTailExact<0x02e7ed80u, void, void*>));
BOTW_EXPORT(0x02e7ef6c, (&forwardTailExact<0x02e7ee88u, void, void*>));
BOTW_EXPORT(0x02e84f1c, (&forwardTail<0x03078c50u, f32>));
BOTW_EXPORT(0x02e84f20, (&forwardTail<0x03078c9cu, f32>));
BOTW_EXPORT(0x02e85954, (&forwardTail<0x03078ce8u, f32>));
BOTW_EXPORT(0x02e88110, (&forwardOffsetExact<0x02e862bcu, 2832, u32>));
BOTW_EXPORT(0x02e88120, (&forwardOffsetExact<0x02e862e0u, 2832, void, u32>));
BOTW_EXPORT(0x02e899c4, (&forwardTailExact<0x02e899b0u, void, void*>));
BOTW_EXPORT(0x02e8b8d8, (&forwardTailExact<0x02e8b83cu, void, void*>));
BOTW_EXPORT(0x02e8b8dc, (&forwardTailExact<0x02e8b83cu, void, void*>));
BOTW_EXPORT(0x02e8ba24, (&forwardTailExact<0x02e8b994u, void, void*>));
BOTW_EXPORT(0x02e8c060, (&forwardTailExact<0x02e8bfa0u, void, void*>));
BOTW_EXPORT(0x02e8c314, (&forwardOffset<0x037d81a0u, 200>));
BOTW_EXPORT(0x02e8e2dc, (&forwardTail<0x02f59308u, u32>));
BOTW_EXPORT(0x02e8f64c, (&forwardConstArg1<0x02e8f270u, 0x00000000u>));
BOTW_EXPORT(0x02e9225c, (&forwardTailExact<0x02e921a4u, void, void*, u32>));
BOTW_EXPORT(0x02e92260, (&forwardConstArg1Exact<0x02e921a4u, 0x00000000u, void>));
BOTW_EXPORT(0x02e9330c, (&forwardTailExact<0x02e932a8u, void, void*, u32>));
BOTW_EXPORT(0x02e93cec, (&forwardTail<0x02e92f48u>));
BOTW_EXPORT(0x02e93df0, (&forwardTail<0x02e93180u, u32>));
BOTW_EXPORT(0x02e94884, (&forwardTail<0x02e92f48u>));
BOTW_EXPORT(0x02e94988, (&forwardTail<0x02e93180u, u32>));
BOTW_EXPORT(0x02e98bdc, (&forwardConstArg1<0x02e9297cu, 0x00000001u>));
BOTW_EXPORT(0x02e99b38, (&forwardTail<0x02e917bcu>));
BOTW_EXPORT(0x02e99b3c, (&forwardTail<0x02e91b18u>));
BOTW_EXPORT(0x02e9a1c4, (&forwardConstArg1<0x02e9297cu, 0x00000001u>));
BOTW_EXPORT(0x02e9a4e0, (&forwardOffsetExact<0x030bb668u, 1540, void>));
BOTW_EXPORT(0x02e9a640, (&forwardOffsetExact<0x030bb69cu, 1540, void>));
BOTW_EXPORT(0x02e9a730, (&forwardMemberIfNonNullExact<0x02e9a22cu, 840, 0u, u32>));
BOTW_EXPORT(0x02e9a748, (&forwardConstArg1<0x02e9a648u, 0x00000001u>));
BOTW_EXPORT(0x02e9a910, (&forwardTailExact<0x02e9a814u, u32, void*>));
BOTW_EXPORT(0x02ea1518, (&forwardOffsetExact<0x02e908e0u, 12712, u32>));
BOTW_EXPORT(0x02ea1d70, (&forwardConstArg1<0x02ea1d68u, 0x00000000u>));
BOTW_EXPORT(0x02ea35e4, (&forwardConstArg1Exact<0x02ea2904u, 0x00000001u, void>));
BOTW_EXPORT(0x02ea40ec, (&forwardTailExact<0x02ea3f7cu, void, void*>));
BOTW_EXPORT(0x02ea457c, (&forwardOffsetExact<0x02e908f0u, 12712, void>));
BOTW_EXPORT(0x02ea4584, (&forwardOffsetExact<0x02e908b8u, 12712, void>));
BOTW_EXPORT(0x02ea458c, (&forwardOffsetExact<0x02e908c4u, 12712, void>));
BOTW_EXPORT(0x02ea4660, (&forwardTailExact<0x02ea45f0u, void, void*>));
BOTW_EXPORT(0x02ea6908, (&forwardTail<0x02ea6450u>));
BOTW_EXPORT(0x02ea6a8c, (&forwardOffsetExact<0x02e90c6cu, 1608, void, u32>));
BOTW_EXPORT(0x02ea8dc8, (&forwardOffsetExact<0x02e90c84u, 1608, void, u32>));
BOTW_EXPORT(0x02ea9170, (&forwardOffsetExact<0x02e90f3cu, 1608, void, u32, f32>));
BOTW_EXPORT(0x02ea9ad8, (&forwardOffset<0x03060e78u, 12600, u32>));
BOTW_EXPORT(0x02ea9d8c, (&forwardOffsetExact<0x02e908b8u, 12720, void>));
BOTW_EXPORT(0x02ea9d94, (&forwardOffsetExact<0x02e908c4u, 12720, void>));
BOTW_EXPORT(0x02ea9d9c, (&forwardOffsetExact<0x02e908e0u, 12720, u32>));
BOTW_EXPORT(0x02ea9da4, (&forwardOffsetExact<0x02e908f0u, 12720, void>));
BOTW_EXPORT(0x02ea9dfc, (&forwardTailExact<0x02ea9dacu, void, void*, u32>));
BOTW_EXPORT(0x02eaa164, (&forwardTailExact<0x02ea9eccu, void, void*, u32>));
BOTW_EXPORT(0x02eaa170, (&forwardOffsetExact<0x02e90c14u, 1608, void, u32>));
BOTW_EXPORT(0x02eaa1e8, (&forwardOffsetExact<0x03060e30u, 12676, void>));
BOTW_EXPORT(0x02eaa1f0, (&forwardOffsetExact<0x03060e34u, 12676, u32>));
BOTW_EXPORT(0x02eaa1f8, (&forwardOffsetExact<0x03060c60u, 12676, void>));
BOTW_EXPORT(0x02eaa204, (&forwardOffsetExact<0x02e908e8u, 12712, u32>));
BOTW_EXPORT(0x02eaa2ac, (&forwardOffsetExact<0x02e908e0u, 12728, u32>));
BOTW_EXPORT(0x02eaa50c, (&forwardOffsetExact<0x02e908e8u, 12728, u32>));
BOTW_EXPORT(0x02eaa514, (&forwardOffsetExact<0x02e908f0u, 12728, void>));
BOTW_EXPORT(0x02eaa574, (&forwardGlobalExact<0x02eaa56cu, 0x10469900u, u32>));
BOTW_EXPORT(0x02eaadcc, (&forwardTailExact<0x02eaad34u, void>));
BOTW_EXPORT(0x02eaadd0, (&forwardGlobalExact<0x02eaa2a4u, 0x104698f8u, u32>));
BOTW_EXPORT(0x02eab054, (&forwardTailExact<0x02eaaf30u, void, void*>));
BOTW_EXPORT(0x02eab058, (&forwardGlobalExact<0x02ea96c4u, 0x104698f8u, u32>));
BOTW_EXPORT(0x02eab07c, (&forwardGlobalExact<0x02eaa2acu, 0x104698f8u, u32>));
BOTW_EXPORT(0x02eab330, (&forwardOffsetExact<0x03060c60u, 68, void>));
BOTW_EXPORT(0x02eab338, (&forwardTailExact<0x02eab330u, void, void*>));
BOTW_EXPORT(0x02eab33c, (&forwardOffset<0x03060e78u, 68, u32>));
BOTW_EXPORT(0x02ec8278, (&forwardOffsetExact<0x0378da14u, 256, u32>));
BOTW_EXPORT(0x02eca450, (&forwardOffset<0x02ecafc0u, -44>));
BOTW_EXPORT(0x02eca458, (&forwardOffset<0x02ecb0b0u, -44>));
BOTW_EXPORT(0x02ecb77c, (&forwardOffset<0x02ecda9cu, -44>));
BOTW_EXPORT(0x02ecb784, (&forwardOffset<0x02ecdb8cu, -44>));
BOTW_EXPORT(0x02ece3d4, (&forwardMemberIfNonNull<0x03a2d1b8u, 0>));
BOTW_EXPORT(0x02ece624, (&forwardMemberIfNonNullExact<0x03a2d1b8u, 0, 0u, void, u32>));
BOTW_EXPORT(0x02ed16b0, (&forwardOffset<0x02ed301cu, -44>));
BOTW_EXPORT(0x02ed16b8, (&forwardOffset<0x02ed310cu, -44>));
BOTW_EXPORT(0x02ed37b4, (&forwardOffset<0x02ed4a34u, -44>));
BOTW_EXPORT(0x02ed37bc, (&forwardOffset<0x02ed4b24u, -44>));
BOTW_EXPORT(0x02ed51cc, (&forwardOffset<0x02ed521cu, -44>));
BOTW_EXPORT(0x02ed51d4, (&forwardOffset<0x02ed530cu, -44>));
BOTW_EXPORT(0x02ed545c, (&forwardOffset<0x02ed5be4u, -44>));
BOTW_EXPORT(0x02ed6440, (&forwardOffset<0x02ee6c14u, -44>));
BOTW_EXPORT(0x02ed6448, (&forwardOffset<0x02ee6d04u, -44>));
BOTW_EXPORT(0x02ed7084, (&forwardTailExact<0x02ed6ba0u, void, void*>));
BOTW_EXPORT(0x02ed7088, (&forwardTail<0x02ed6da0u>));
BOTW_EXPORT(0x02eda1bc, (&forwardTail<0x02ed7084u>));
BOTW_EXPORT(0x02eda1c0, (&forwardTail<0x02ed7088u>));
BOTW_EXPORT(0x02ee4d48, (&forwardTail<0x02ee4cf4u>));
BOTW_EXPORT(0x02ee4eb8, (&forwardTail<0x02ee4de8u>));
BOTW_EXPORT(0x02ef64c0, (&forwardOffset<0x02ef7078u, -44>));
BOTW_EXPORT(0x02ef64c8, (&forwardOffset<0x02ef7168u, -44>));
BOTW_EXPORT(0x02ef7784, (&forwardOffset<0x02f04cc8u, -44>));
BOTW_EXPORT(0x02ef778c, (&forwardOffset<0x02f04db8u, -44>));
BOTW_EXPORT(0x02efcdf4, (&forwardOffset<0x02ef9a54u, 1156>));
BOTW_EXPORT(0x02f037b8, (&forwardOffset<0x02efbd90u, 1156>));
BOTW_EXPORT(0x02f03a14, (&forwardOffsetExact<0x02efbd38u, 1156, u32>));
BOTW_EXPORT(0x02f0489c, (&forwardOffsetExact<0x02efbd30u, 1156, u32>));
BOTW_EXPORT(0x02f060c0, (&forwardOffset<0x02f06ec8u, -44>));
BOTW_EXPORT(0x02f060c8, (&forwardOffset<0x02f06fb8u, -44>));
BOTW_EXPORT(0x02f06c40, (&forwardOffset<0x0305dd24u, 1692>));
BOTW_EXPORT(0x02f07660, (&forwardOffset<0x02f078c8u, -44>));
BOTW_EXPORT(0x02f07668, (&forwardOffset<0x02f079b8u, -44>));
BOTW_EXPORT(0x02f07f84, (&forwardOffset<0x02f08f48u, -44>));
BOTW_EXPORT(0x02f085e4, (&forwardOffset<0x02f0bb48u, 184>));
BOTW_EXPORT(0x02f09cc8, (&forwardOffset<0x02f09e9cu, -44>));
BOTW_EXPORT(0x02f09cd0, (&forwardOffset<0x02f09f8cu, -44>));
BOTW_EXPORT(0x02f0bb48, (&forwardConstArg1Exact<0x02f0bb18u, 0x00000000u, void>));
BOTW_EXPORT(0x02f0bf78, (&forwardOffset<0x02f0c214u, -44>));
BOTW_EXPORT(0x02f0bf80, (&forwardOffset<0x02f0c304u, -44>));
BOTW_EXPORT(0x02f0c7ec, (&forwardOffset<0x02f15190u, -44>));
BOTW_EXPORT(0x02f0ccb4, (&forwardMemberIfNonNull<0x034e6f5cu, 0>));
BOTW_EXPORT(0x02f0ccc4, (&forwardMemberIfNonNullExact<0x034e6fc4u, 0, 0u, void, u32>));
BOTW_EXPORT(0x02f0ceb4, (&forwardMemberIfNonNullExact<0x034e709cu, 0, 0u, u32, u32>));
BOTW_EXPORT(0x02f0d674, (&forwardTail<0x02f0d4b4u>));
BOTW_EXPORT(0x02f10378, (&forwardConstArg1<0x02f1028cu, 0x00000006u>));
BOTW_EXPORT(0x02f112cc, (&forwardMemberIfNonNullExact<0x02e7e9bcu, 660, 0u, void, u32>));
BOTW_EXPORT(0x02f11340, (&forwardConstArg1<0x02f112ccu, 0x00000000u>));
BOTW_EXPORT(0x02f11520, (&forwardTail<0x02f113f0u>));
BOTW_EXPORT(0x02f16634, (&forwardTail<0x02f10c8cu>));
BOTW_EXPORT(0x02f1663c, (&forwardMember<0x02e7ee84u, 12>));
BOTW_EXPORT(0x02f16784, (&forwardOffset<0x02f1a284u, -44>));
BOTW_EXPORT(0x02f1678c, (&forwardOffset<0x02f1a374u, -44>));
BOTW_EXPORT(0x02f16b2c, (&forwardConstArg1<0x02f16978u, 0x00000001u>));
BOTW_EXPORT(0x02f16c2c, (&forwardConstArg1<0x02f16978u, 0x00000000u>));
BOTW_EXPORT(0x02f1ac8c, (&forwardOffset<0x02f1b5b8u, -44>));
BOTW_EXPORT(0x02f1bd58, (&forwardOffset<0x02f1c824u, -44>));
BOTW_EXPORT(0x02f1bd60, (&forwardOffset<0x02f1c914u, -44>));
BOTW_EXPORT(0x02f1cdf0, (&forwardOffset<0x02f1ece8u, -44>));
BOTW_EXPORT(0x02f1cdf8, (&forwardOffset<0x02f1edd8u, -44>));
BOTW_EXPORT(0x02f1df78, (&forwardOffsetExact<0x02f35d74u, 216, void>));
BOTW_EXPORT(0x02f1e44c, (&forwardTail<0x02f1df78u>));
BOTW_EXPORT(0x02f1e5f4, (&forwardTail<0x02f1df78u>));
BOTW_EXPORT(0x02f1e8e4, (&forwardOffset<0x02f35f90u, 216>));
BOTW_EXPORT(0x02f1e938, (&forwardGlobalExact<0x02ea96c4u, 0x104698f8u, u32>));
BOTW_EXPORT(0x02f1f984, (&forwardTail<0x03a40434u>));
BOTW_EXPORT(0x02f1f988, (&forwardTail<0x03a40434u>));
BOTW_EXPORT(0x02f1fe8c, (&forwardOffset<0x02f221e0u, -44>));
BOTW_EXPORT(0x02f1fe94, (&forwardOffset<0x02f222d0u, -44>));
BOTW_EXPORT(0x02f2151c, (&forwardTail<0x02f214a0u>));
BOTW_EXPORT(0x02f21868, (&forwardGlobal<0x02eaad34u, 0x10469900u>));
BOTW_EXPORT(0x02f22b44, (&forwardOffset<0x02f2420cu, -44>));
BOTW_EXPORT(0x02f22ef8, (&forwardTailExact<0x02f22dbcu, void, void*>));
BOTW_EXPORT(0x02f23c24, (&forwardTail<0x02f23b7cu>));
BOTW_EXPORT(0x02f23c28, (&forwardTail<0x02f22dbcu>));
BOTW_EXPORT(0x02f24a80, (&forwardOffset<0x02f2588cu, -44>));
BOTW_EXPORT(0x02f24a88, (&forwardOffset<0x02f2597cu, -44>));
BOTW_EXPORT(0x02f25e5c, (&forwardOffset<0x02f264e8u, -44>));
BOTW_EXPORT(0x02f26c88, (&forwardOffset<0x02f27190u, -44>));
BOTW_EXPORT(0x02f26c90, (&forwardOffset<0x02f27280u, -44>));
BOTW_EXPORT(0x02f26f20, (&forwardConstArg1<0x02f26e1cu, 0x00000002u>));
BOTW_EXPORT(0x02f279ec, (&forwardOffsetExact<0x02f09900u, 20, void, u32>));
BOTW_EXPORT(0x02f279f4, (&forwardOffsetExact<0x02f09954u, 20, void, u32, f32>));
BOTW_EXPORT(0x02f27b74, (&forwardOffsetExact<0x02ecfc68u, 36, void, f32>));
BOTW_EXPORT(0x02f27b7c, (&forwardOffsetExact<0x02ecfc38u, 36, void>));
BOTW_EXPORT(0x02f27b84, (&forwardOffset<0x02ed1200u, 48>));
BOTW_EXPORT(0x02f27ce4, (&forwardOffsetExact<0x02f099fcu, 20, u32>));
BOTW_EXPORT(0x02f27d14, (&forwardOffsetExact<0x02f09a74u, 20, f32>));
BOTW_EXPORT(0x02f28118, (&forwardOffset<0x02f2a6e4u, -44>));
BOTW_EXPORT(0x02f28120, (&forwardOffset<0x02f2a7d4u, -44>));
BOTW_EXPORT(0x02f2b784, (&forwardOffset<0x02f2cc6cu, -44>));
BOTW_EXPORT(0x02f2b78c, (&forwardOffset<0x02f2cd5cu, -44>));
BOTW_EXPORT(0x02f2d894, (&forwardTail<0x02f2d768u>));
BOTW_EXPORT(0x02f2e08c, (&forwardOffset<0x02f2fbc8u, -44>));
BOTW_EXPORT(0x02f2f308, (&forwardOffset<0x02f35d74u, 544>));
BOTW_EXPORT(0x02f2f594, (&forwardOffset<0x02f35f90u, 544>));
BOTW_EXPORT(0x02f30744, (&forwardOffset<0x02f325a4u, -44>));
BOTW_EXPORT(0x02f3074c, (&forwardOffset<0x02f32694u, -44>));
BOTW_EXPORT(0x02f30d04, (&forwardConstArg0<0x02f30b4cu, 0x00000000u, u32>));
BOTW_EXPORT(0x02f30d0c, (&forwardConstArg0Exact<0x02f30ba4u, 0x00000000u, u32>));
BOTW_EXPORT(0x02f32b70, (&forwardOffset<0x02f33dd0u, -44>));
BOTW_EXPORT(0x02f33828, (&forwardOffset<0x03625e00u, 64>));
BOTW_EXPORT(0x02f33954, (&forwardTail<0x02f33830u>));
BOTW_EXPORT(0x02f37e54, (&forwardConstArg2Exact<0x02f37a54u, 0x00000000u, u32>));
BOTW_EXPORT(0x02f37e5c, (&forwardConstArg2Exact<0x02f37a54u, 0x00000001u, u32>));
BOTW_EXPORT(0x02f38f14, (&forwardOffset<0x02f39fccu, -4>));
BOTW_EXPORT(0x02f38f1c, (&forwardOffset<0x02f3a160u, -4>));
BOTW_EXPORT(0x02f38f24, (&forwardOffset<0x02f3a198u, -4>));
BOTW_EXPORT(0x02f38f2c, (&forwardOffset<0x02f3a1a0u, -4>));
BOTW_EXPORT(0x02f38f34, (&forwardOffset<0x02f3a1f8u, -4>));
BOTW_EXPORT(0x02f38fc0, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f3a198, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f3adb8, (&forwardOffsetExact<0x02f3bee0u, -4, void>));
BOTW_EXPORT(0x02f3adc0, (&forwardOffset<0x02f3c074u, -4>));
BOTW_EXPORT(0x02f3adc8, (&forwardOffset<0x02f3c0acu, -4>));
BOTW_EXPORT(0x02f3add0, (&forwardOffset<0x02f3c0b4u, -4>));
BOTW_EXPORT(0x02f3add8, (&forwardOffset<0x02f3c10cu, -4>));
BOTW_EXPORT(0x02f3ae58, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f3c0ac, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f3cf9c, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f3cfa4, (&forwardOffset<0x02f43534u, -4>));
BOTW_EXPORT(0x02f3cfac, (&forwardOffset<0x02f436c8u, -4>));
BOTW_EXPORT(0x02f3cfb4, (&forwardOffset<0x02f43700u, -4>));
BOTW_EXPORT(0x02f3cfbc, (&forwardOffset<0x02f43708u, -4>));
BOTW_EXPORT(0x02f3cfc4, (&forwardOffset<0x02f43760u, -4>));
BOTW_EXPORT(0x02f3d2a0, (&forwardTailExact<0x02f3595cu, void, void*>));
BOTW_EXPORT(0x02f3d2a4, (&forwardTailExact<0x02f35d74u, void, void*>));
BOTW_EXPORT(0x02f3ddb0, (&forwardOffsetExact<0x02f3d2a4u, 48, void>));
BOTW_EXPORT(0x02f3e4c8, (&forwardTail<0x02f3ddb0u>));
BOTW_EXPORT(0x02f3f344, (&forwardTail<0x02f3e9b4u>));
BOTW_EXPORT(0x02f43700, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f4544c, (&forwardOffset<0x02f4ae6cu, -4>));
BOTW_EXPORT(0x02f45454, (&forwardOffset<0x02f4aea4u, -4>));
BOTW_EXPORT(0x02f4545c, (&forwardOffset<0x02f4aeacu, -4>));
BOTW_EXPORT(0x02f45464, (&forwardOffset<0x02f4af04u, -4>));
BOTW_EXPORT(0x02f45610, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f4a63c, (&forwardTail<0x02f4a57cu>));
BOTW_EXPORT(0x02f4aea4, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f4ca1c, (&forwardOffset<0x02f4f40cu, -4>));
BOTW_EXPORT(0x02f4ca24, (&forwardOffset<0x02f4f444u, -4>));
BOTW_EXPORT(0x02f4ca2c, (&forwardOffset<0x02f4f44cu, -4>));
BOTW_EXPORT(0x02f4ca34, (&forwardOffset<0x02f4f4a4u, -4>));
BOTW_EXPORT(0x02f4cb98, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f4de98, (&forwardConstArg1Exact<0x02f4ce4cu, 0x00000006u, void>));
BOTW_EXPORT(0x02f4dea0, (&forwardConstArg1Exact<0x02f4ce4cu, 0x00000005u, void>));
BOTW_EXPORT(0x02f4dea8, (&forwardConstArg1Exact<0x02f4ce4cu, 0x00000007u, void>));
BOTW_EXPORT(0x02f4dee0, (&forwardConstArg1Exact<0x02f4ce4cu, 0x00000000u, void>));
BOTW_EXPORT(0x02f4df50, (&forwardOffsetExact<0x02e733d0u, 7412, u32, f32>));
BOTW_EXPORT(0x02f4f444, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f50338, (&forwardOffset<0x02f5abe4u, -4>));
BOTW_EXPORT(0x02f50340, (&forwardOffset<0x02f5ad78u, -4>));
BOTW_EXPORT(0x02f50348, (&forwardOffset<0x02f5adb0u, -4>));
BOTW_EXPORT(0x02f50350, (&forwardOffset<0x02f5adb8u, -4>));
BOTW_EXPORT(0x02f505e0, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f5181c, (&forwardGlobalExact<0x02e88110u, 0x10469878u, u32>));
BOTW_EXPORT(0x02f51828, (&forwardGlobalExact<0x02e88118u, 0x10469878u, u32>));
BOTW_EXPORT(0x02f5adb0, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f5d32c, (&forwardOffsetExact<0x02f6d0d0u, -4, void>));
BOTW_EXPORT(0x02f5d334, (&forwardOffset<0x02f6d264u, -4>));
BOTW_EXPORT(0x02f5d33c, (&forwardOffset<0x02f6d29cu, -4>));
BOTW_EXPORT(0x02f5d344, (&forwardOffset<0x02f6d2a4u, -4>));
BOTW_EXPORT(0x02f5d34c, (&forwardOffset<0x02f6d2fcu, -4>));
BOTW_EXPORT(0x02f5d464, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f5d9bc, (&forwardMemberIfNonNullExact<0x02f04888u, 7016, 0u, void>));
BOTW_EXPORT(0x02f5dad4, (&forwardGlobalIfNonNull<0x02ea1628u, 0x104698f8u>));
BOTW_EXPORT(0x02f5eb28, (&forwardTailExact<0x02f5eab4u, u32, void*, u32, u32>));
BOTW_EXPORT(0x02f60144, (&forwardTailExact<0x02f60048u, void, void*, u32>));
BOTW_EXPORT(0x02f61bf4, (&forwardTailExact<0x02f61b84u, void, void*>));
BOTW_EXPORT(0x02f67bc0, (&forwardTail<0x02f5eb2cu>));
BOTW_EXPORT(0x02f68610, (&forwardOffsetExact<0x0305dd24u, 4, void>));
BOTW_EXPORT(0x02f68798, (&forwardGlobal<0x02eaa804u, 0x104698f8u>));
BOTW_EXPORT(0x02f6abdc, (&forwardMemberExact<0x02f0433cu, 7016, u32>));
BOTW_EXPORT(0x02f6ad0c, (&forwardMemberIfNonNullExact<0x02f045c8u, 7016, 0u, void>));
BOTW_EXPORT(0x02f6d29c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f6ed28, (&forwardOffset<0x02f6f3d8u, -4>));
BOTW_EXPORT(0x02f6ed30, (&forwardOffset<0x02f6f56cu, -4>));
BOTW_EXPORT(0x02f6ed38, (&forwardOffset<0x02f6f5a4u, -4>));
BOTW_EXPORT(0x02f6ed40, (&forwardOffset<0x02f6f5acu, -4>));
BOTW_EXPORT(0x02f6ed48, (&forwardOffset<0x02f6f604u, -4>));
BOTW_EXPORT(0x02f6edc8, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f6f5a4, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f70010, (&forwardOffset<0x02f79250u, -4>));
BOTW_EXPORT(0x02f70018, (&forwardOffset<0x02f793e4u, -4>));
BOTW_EXPORT(0x02f70020, (&forwardOffset<0x02f7941cu, -4>));
BOTW_EXPORT(0x02f70028, (&forwardOffset<0x02f79424u, -4>));
BOTW_EXPORT(0x02f70030, (&forwardOffset<0x02f7947cu, -4>));
BOTW_EXPORT(0x02f70188, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f70948, (&forwardOffsetExact<0x02f35d74u, 48, void>));
BOTW_EXPORT(0x02f70950, (&forwardTail<0x02f70948u>));
BOTW_EXPORT(0x02f711cc, (&forwardTail<0x02f70948u>));
BOTW_EXPORT(0x02f72300, (&forwardTail<0x02f721c0u>));
BOTW_EXPORT(0x02f74150, (&forwardTail<0x02f721c0u>));
BOTW_EXPORT(0x02f7941c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f7b6dc, (&forwardOffsetExact<0x02f7bec0u, -4, void>));
BOTW_EXPORT(0x02f7b6e4, (&forwardOffset<0x02f7c054u, -4>));
BOTW_EXPORT(0x02f7b6ec, (&forwardOffset<0x02f7c08cu, -4>));
BOTW_EXPORT(0x02f7b6f4, (&forwardOffset<0x02f7c094u, -4>));
BOTW_EXPORT(0x02f7b6fc, (&forwardOffset<0x02f7c0ecu, -4>));
BOTW_EXPORT(0x02f7b77c, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f7c08c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f7cb64, (&forwardOffset<0x02f7dd54u, -4>));
BOTW_EXPORT(0x02f7cb6c, (&forwardOffset<0x02f7dee8u, -4>));
BOTW_EXPORT(0x02f7cb74, (&forwardOffset<0x02f7df20u, -4>));
BOTW_EXPORT(0x02f7cb7c, (&forwardOffset<0x02f7df28u, -4>));
BOTW_EXPORT(0x02f7cb84, (&forwardOffset<0x02f7df80u, -4>));
BOTW_EXPORT(0x02f7df20, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f7ecc8, (&forwardOffset<0x02f82f04u, -4>));
BOTW_EXPORT(0x02f7ecd0, (&forwardOffset<0x02f83098u, -4>));
BOTW_EXPORT(0x02f7ecd8, (&forwardOffset<0x02f830d0u, -4>));
BOTW_EXPORT(0x02f7ece0, (&forwardOffset<0x02f830d8u, -4>));
BOTW_EXPORT(0x02f7ece8, (&forwardOffset<0x02f83130u, -4>));
BOTW_EXPORT(0x02f7ee50, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f830d0, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f84230, (&forwardOffset<0x02f845e4u, -4>));
BOTW_EXPORT(0x02f84238, (&forwardOffset<0x02f84778u, -4>));
BOTW_EXPORT(0x02f84240, (&forwardOffset<0x02f847b0u, -4>));
BOTW_EXPORT(0x02f84248, (&forwardOffset<0x02f847b8u, -4>));
BOTW_EXPORT(0x02f84250, (&forwardOffset<0x02f84810u, -4>));
BOTW_EXPORT(0x02f842d0, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f847b0, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f8521c, (&forwardOffset<0x02f85ba0u, -4>));
BOTW_EXPORT(0x02f85224, (&forwardOffset<0x02f85d34u, -4>));
BOTW_EXPORT(0x02f8522c, (&forwardOffset<0x02f85d6cu, -4>));
BOTW_EXPORT(0x02f85234, (&forwardOffset<0x02f85d74u, -4>));
BOTW_EXPORT(0x02f8523c, (&forwardOffset<0x02f85dccu, -4>));
BOTW_EXPORT(0x02f852bc, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f85924, (&forwardTail<0x02f858a8u>));
BOTW_EXPORT(0x02f85d6c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f8697c, (&forwardOffset<0x02f86ca8u, -4>));
BOTW_EXPORT(0x02f86984, (&forwardOffset<0x02f86e3cu, -4>));
BOTW_EXPORT(0x02f8698c, (&forwardOffset<0x02f86e74u, -4>));
BOTW_EXPORT(0x02f86994, (&forwardOffset<0x02f86e7cu, -4>));
BOTW_EXPORT(0x02f8699c, (&forwardOffset<0x02f86ed4u, -4>));
BOTW_EXPORT(0x02f86a1c, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f86c40, (&forwardConstArg1<0x03603b78u, 0x00000001u>));
BOTW_EXPORT(0x02f86e74, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f87ed8, (&forwardOffset<0x02f89ee4u, -4>));
BOTW_EXPORT(0x02f87ee0, (&forwardOffset<0x02f8a078u, -4>));
BOTW_EXPORT(0x02f87ee8, (&forwardOffset<0x02f8a0b0u, -4>));
BOTW_EXPORT(0x02f87ef0, (&forwardOffset<0x02f8a0b8u, -4>));
BOTW_EXPORT(0x02f87ef8, (&forwardOffset<0x02f8a110u, -4>));
BOTW_EXPORT(0x02f87f98, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f882f8, (&forwardConstArg1Exact<0x036000d0u, 0x00000000u, u32>));
BOTW_EXPORT(0x02f8a0b0, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f8b054, (&forwardOffsetExact<0x02f8ba48u, -4, void>));
BOTW_EXPORT(0x02f8b05c, (&forwardOffset<0x02f8bbdcu, -4>));
BOTW_EXPORT(0x02f8b064, (&forwardOffset<0x02f8bc14u, -4>));
BOTW_EXPORT(0x02f8b06c, (&forwardOffset<0x02f8bc1cu, -4>));
BOTW_EXPORT(0x02f8b074, (&forwardOffset<0x02f8bc74u, -4>));
BOTW_EXPORT(0x02f8b0f4, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f8bc14, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f8c864, (&forwardOffset<0x02f8cd14u, -4>));
BOTW_EXPORT(0x02f8c86c, (&forwardOffset<0x02f8cea8u, -4>));
BOTW_EXPORT(0x02f8c874, (&forwardOffset<0x02f8cee0u, -4>));
BOTW_EXPORT(0x02f8c87c, (&forwardOffset<0x02f8cee8u, -4>));
BOTW_EXPORT(0x02f8c904, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f8cee0, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f8dca0, (&forwardOffset<0x02f8e150u, -4>));
BOTW_EXPORT(0x02f8dca8, (&forwardOffset<0x02f8e2e4u, -4>));
BOTW_EXPORT(0x02f8dcb0, (&forwardOffset<0x02f8e31cu, -4>));
BOTW_EXPORT(0x02f8dcb8, (&forwardOffset<0x02f8e324u, -4>));
BOTW_EXPORT(0x02f8dcc0, (&forwardOffset<0x02f8e37cu, -4>));
BOTW_EXPORT(0x02f8e31c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f8ed8c, (&forwardOffsetExact<0x02f9003cu, -4, void>));
BOTW_EXPORT(0x02f8ed94, (&forwardOffset<0x02f901d0u, -4>));
BOTW_EXPORT(0x02f8ed9c, (&forwardOffset<0x02f90208u, -4>));
BOTW_EXPORT(0x02f8eda4, (&forwardOffset<0x02f90210u, -4>));
BOTW_EXPORT(0x02f8edac, (&forwardOffset<0x02f90268u, -4>));
BOTW_EXPORT(0x02f8ee38, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f90208, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f90dec, (&forwardOffset<0x02f92504u, -4>));
BOTW_EXPORT(0x02f90df4, (&forwardOffset<0x02f92698u, -4>));
BOTW_EXPORT(0x02f90dfc, (&forwardOffset<0x02f926d0u, -4>));
BOTW_EXPORT(0x02f90e04, (&forwardOffset<0x02f926d8u, -4>));
BOTW_EXPORT(0x02f90e0c, (&forwardOffset<0x02f92730u, -4>));
BOTW_EXPORT(0x02f90eac, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f926d0, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f9377c, (&forwardOffset<0x02f954bcu, -4>));
BOTW_EXPORT(0x02f93784, (&forwardOffset<0x02f954f4u, -4>));
BOTW_EXPORT(0x02f9378c, (&forwardOffset<0x02f954fcu, -4>));
BOTW_EXPORT(0x02f93794, (&forwardOffset<0x02f95554u, -4>));
BOTW_EXPORT(0x02f93830, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f944c8, (&forwardOffsetExact<0x02f944b8u, 7060, void>));
BOTW_EXPORT(0x02f954f4, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f95f8c, (&forwardOffset<0x02f964c4u, -4>));
BOTW_EXPORT(0x02f95f94, (&forwardOffset<0x02f964fcu, -4>));
BOTW_EXPORT(0x02f95f9c, (&forwardOffset<0x02f96504u, -4>));
BOTW_EXPORT(0x02f95fa4, (&forwardOffset<0x02f9655cu, -4>));
BOTW_EXPORT(0x02f96024, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f964fc, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f96f60, (&forwardOffset<0x02f985e8u, -4>));
BOTW_EXPORT(0x02f96f68, (&forwardOffset<0x02f9877cu, -4>));
BOTW_EXPORT(0x02f96f70, (&forwardOffset<0x02f987b4u, -4>));
BOTW_EXPORT(0x02f96f78, (&forwardOffset<0x02f987bcu, -4>));
BOTW_EXPORT(0x02f96f80, (&forwardOffset<0x02f98814u, -4>));
BOTW_EXPORT(0x02f97018, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f987b4, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f99220, (&forwardOffset<0x02f9a3a4u, -4>));
BOTW_EXPORT(0x02f99228, (&forwardOffset<0x02f9a538u, -4>));
BOTW_EXPORT(0x02f99230, (&forwardOffset<0x02f9a570u, -4>));
BOTW_EXPORT(0x02f99238, (&forwardOffset<0x02f9a578u, -4>));
BOTW_EXPORT(0x02f99240, (&forwardOffset<0x02f9a5d0u, -4>));
BOTW_EXPORT(0x02f99354, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f9a570, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f9b33c, (&forwardOffset<0x02f9bf90u, -4>));
BOTW_EXPORT(0x02f9b344, (&forwardOffset<0x02f9c124u, -4>));
BOTW_EXPORT(0x02f9b34c, (&forwardOffset<0x02f9c15cu, -4>));
BOTW_EXPORT(0x02f9b354, (&forwardOffset<0x02f9c164u, -4>));
BOTW_EXPORT(0x02f9b35c, (&forwardOffset<0x02f9c1bcu, -4>));
BOTW_EXPORT(0x02f9b3dc, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f9b85c, (&forwardOffset<0x03625e00u, 208>));
BOTW_EXPORT(0x02f9c15c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f9cd28, (&forwardOffset<0x02f9d880u, -4>));
BOTW_EXPORT(0x02f9cd30, (&forwardOffset<0x02f9da14u, -4>));
BOTW_EXPORT(0x02f9cd38, (&forwardOffset<0x02f9da4cu, -4>));
BOTW_EXPORT(0x02f9cd40, (&forwardOffset<0x02f9da54u, -4>));
BOTW_EXPORT(0x02f9cd48, (&forwardOffset<0x02f9daacu, -4>));
BOTW_EXPORT(0x02f9cdc8, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f9da4c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f9e520, (&forwardOffset<0x02f9e680u, -4>));
BOTW_EXPORT(0x02f9e528, (&forwardOffset<0x02f9e814u, -4>));
BOTW_EXPORT(0x02f9e530, (&forwardOffset<0x02f9e84cu, -4>));
BOTW_EXPORT(0x02f9e538, (&forwardOffset<0x02f9e854u, -4>));
BOTW_EXPORT(0x02f9e5c0, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02f9e84c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02f9f2bc, (&forwardOffset<0x02f9f694u, -4>));
BOTW_EXPORT(0x02f9f2c4, (&forwardOffset<0x02f9f828u, -4>));
BOTW_EXPORT(0x02f9f2cc, (&forwardOffset<0x02f9f860u, -4>));
BOTW_EXPORT(0x02f9f2d4, (&forwardOffset<0x02f9f868u, -4>));
BOTW_EXPORT(0x02f9f2dc, (&forwardOffset<0x02f9f8c0u, -4>));
BOTW_EXPORT(0x02f9f860, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fa02cc, (&forwardOffset<0x02fa365cu, -4>));
BOTW_EXPORT(0x02fa02d4, (&forwardOffset<0x02fa37f0u, -4>));
BOTW_EXPORT(0x02fa02dc, (&forwardOffset<0x02fa3828u, -4>));
BOTW_EXPORT(0x02fa02e4, (&forwardOffset<0x02fa3830u, -4>));
BOTW_EXPORT(0x02fa02ec, (&forwardOffset<0x02fa3888u, -4>));
BOTW_EXPORT(0x02fa036c, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fa3828, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fa4854, (&forwardOffset<0x02fa4aa4u, -4>));
BOTW_EXPORT(0x02fa485c, (&forwardOffset<0x02fa4c38u, -4>));
BOTW_EXPORT(0x02fa4864, (&forwardOffset<0x02fa4c70u, -4>));
BOTW_EXPORT(0x02fa486c, (&forwardOffset<0x02fa4c78u, -4>));
BOTW_EXPORT(0x02fa4874, (&forwardOffset<0x02fa4cd0u, -4>));
BOTW_EXPORT(0x02fa48f4, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fa4c70, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fa56dc, (&forwardOffset<0x02fa5fe8u, -4>));
BOTW_EXPORT(0x02fa56e4, (&forwardOffset<0x02fa6020u, -4>));
BOTW_EXPORT(0x02fa56ec, (&forwardOffset<0x02fa6028u, -4>));
BOTW_EXPORT(0x02fa56f4, (&forwardOffset<0x02fa6080u, -4>));
BOTW_EXPORT(0x02fa57bc, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fa57c4, (&forwardOffset<0x02fa608cu, -7016>));
BOTW_EXPORT(0x02fa57cc, (&forwardOffset<0x02fa6090u, -7016>));
BOTW_EXPORT(0x02fa5b04, (&forwardTailExact<0x03606750u, void, void*, u32>));
BOTW_EXPORT(0x02fa6020, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fa6c54, (&forwardOffset<0x02fa72b8u, -4>));
BOTW_EXPORT(0x02fa6c5c, (&forwardOffset<0x02fa744cu, -4>));
BOTW_EXPORT(0x02fa6c64, (&forwardOffset<0x02fa7484u, -4>));
BOTW_EXPORT(0x02fa6c6c, (&forwardOffset<0x02fa748cu, -4>));
BOTW_EXPORT(0x02fa6c74, (&forwardOffset<0x02fa74e4u, -4>));
BOTW_EXPORT(0x02fa6cf4, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fa7484, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fa7edc, (&forwardOffset<0x02fa8fe0u, -4>));
BOTW_EXPORT(0x02fa7ee4, (&forwardOffset<0x02fa9174u, -4>));
BOTW_EXPORT(0x02fa7eec, (&forwardOffset<0x02fa91acu, -4>));
BOTW_EXPORT(0x02fa7ef4, (&forwardOffset<0x02fa91b4u, -4>));
BOTW_EXPORT(0x02fa7efc, (&forwardOffset<0x02fa920cu, -4>));
BOTW_EXPORT(0x02fa7f88, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fa91ac, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fa9d98, (&forwardOffset<0x02faa404u, -4>));
BOTW_EXPORT(0x02fa9da0, (&forwardOffset<0x02faa43cu, -4>));
BOTW_EXPORT(0x02fa9da8, (&forwardOffset<0x02faa444u, -4>));
BOTW_EXPORT(0x02fa9db0, (&forwardOffset<0x02faa49cu, -4>));
BOTW_EXPORT(0x02fa9e30, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02faa43c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02faaeac, (&forwardOffset<0x02fab070u, -4>));
BOTW_EXPORT(0x02faaeb4, (&forwardOffset<0x02fab204u, -4>));
BOTW_EXPORT(0x02faaebc, (&forwardOffset<0x02fab23cu, -4>));
BOTW_EXPORT(0x02faaec4, (&forwardOffset<0x02fab244u, -4>));
BOTW_EXPORT(0x02faaecc, (&forwardOffset<0x02fab29cu, -4>));
BOTW_EXPORT(0x02faaf4c, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fab23c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fabca0, (&forwardOffset<0x02fabf2cu, -4>));
BOTW_EXPORT(0x02fabca8, (&forwardOffset<0x02fac0c0u, -4>));
BOTW_EXPORT(0x02fabcb0, (&forwardOffset<0x02fac0f8u, -4>));
BOTW_EXPORT(0x02fabcb8, (&forwardOffset<0x02fac100u, -4>));
BOTW_EXPORT(0x02fabcc0, (&forwardOffset<0x02fac158u, -4>));
BOTW_EXPORT(0x02fabd40, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fabee8, (&forwardTail<0x03606750u>));
BOTW_EXPORT(0x02fac0f8, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02facb70, (&forwardOffset<0x02fae358u, -4>));
BOTW_EXPORT(0x02facb78, (&forwardOffset<0x02fae4ecu, -4>));
BOTW_EXPORT(0x02facb80, (&forwardOffset<0x02fae524u, -4>));
BOTW_EXPORT(0x02facb88, (&forwardOffset<0x02fae52cu, -4>));
BOTW_EXPORT(0x02facb90, (&forwardOffset<0x02fae584u, -4>));
BOTW_EXPORT(0x02facc10, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fae524, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02faf3b0, (&forwardOffset<0x02fb6ed4u, -4>));
BOTW_EXPORT(0x02faf3b8, (&forwardOffset<0x02fb7068u, -4>));
BOTW_EXPORT(0x02faf3c0, (&forwardOffset<0x02fb70a0u, -4>));
BOTW_EXPORT(0x02faf3c8, (&forwardOffset<0x02fb70a8u, -4>));
BOTW_EXPORT(0x02faf3d0, (&forwardOffset<0x02fb7100u, -4>));
BOTW_EXPORT(0x02faf510, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fb70a0, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fb8880, (&forwardOffset<0x02fb8ff0u, -4>));
BOTW_EXPORT(0x02fb8888, (&forwardOffset<0x02fb9184u, -4>));
BOTW_EXPORT(0x02fb8890, (&forwardOffset<0x02fb91bcu, -4>));
BOTW_EXPORT(0x02fb8898, (&forwardOffset<0x02fb91c4u, -4>));
BOTW_EXPORT(0x02fb8920, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fb8aa4, (&forwardMemberIfNonNullExact<0x02e6fb84u, 7020, 0u, void>));
BOTW_EXPORT(0x02fb91bc, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fb9c14, (&forwardOffset<0x02fba3c8u, -4>));
BOTW_EXPORT(0x02fb9c1c, (&forwardOffset<0x02fba55cu, -4>));
BOTW_EXPORT(0x02fb9c24, (&forwardOffset<0x02fba594u, -4>));
BOTW_EXPORT(0x02fb9c2c, (&forwardOffset<0x02fba59cu, -4>));
BOTW_EXPORT(0x02fb9cb4, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fba594, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fbbd24, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fbbd2c, (&forwardOffset<0x02fc5ed4u, -4>));
BOTW_EXPORT(0x02fbbd34, (&forwardOffset<0x02fc6068u, -4>));
BOTW_EXPORT(0x02fbbd3c, (&forwardOffset<0x02fc60a0u, -4>));
BOTW_EXPORT(0x02fbbd44, (&forwardOffset<0x02fc60a8u, -4>));
BOTW_EXPORT(0x02fbcaf8, (&forwardMemberIfNonNullExact<0x02ed1f7cu, 7044, 0u, void, u32, u32>));
BOTW_EXPORT(0x02fbcb08, (&forwardMemberIfNonNullExact<0x02ed24f0u, 7044, 0u, void, u32>));
BOTW_EXPORT(0x02fbcbc0, (&forwardOffset<0x02e70e40u, 7072>));
BOTW_EXPORT(0x02fbd374, (&forwardMemberIfNonNull<0x02eca5f8u, 7036>));
BOTW_EXPORT(0x02fbd384, (&forwardMemberIfNonNullExact<0x02eca724u, 7036, 0u, void>));
BOTW_EXPORT(0x02fbd3a8, (&forwardOffsetExact<0x02e70e50u, 7072, f32>));
BOTW_EXPORT(0x02fbd4a4, (&forwardTailExact<0x02fbd3b0u, void, void*>));
BOTW_EXPORT(0x02fbd6ac, (&forwardMemberIfNonNullExact<0x02f21168u, 8696, 0u, void>));
BOTW_EXPORT(0x02fc40b4, (&forwardOffset<0x02fbbbb0u, 8464>));
BOTW_EXPORT(0x02fc52c0, (&forwardTailExact<0x03a3fd18u, void, void*>));
BOTW_EXPORT(0x02fc5420, (&forwardMemberIfNonNullExact<0x02f218f4u, 8696, 0u, void, u32>));
BOTW_EXPORT(0x02fc5430, (&forwardMemberIfNonNullExact<0x02f21930u, 8696, 0u, void>));
BOTW_EXPORT(0x02fc60a0, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fc77ec, (&forwardOffset<0x02fcb8e8u, -4>));
BOTW_EXPORT(0x02fc77f4, (&forwardOffset<0x02fcba7cu, -4>));
BOTW_EXPORT(0x02fc77fc, (&forwardOffset<0x02fcbab4u, -4>));
BOTW_EXPORT(0x02fc7804, (&forwardOffset<0x02fcbabcu, -4>));
BOTW_EXPORT(0x02fc780c, (&forwardOffset<0x02fcbb14u, -4>));
BOTW_EXPORT(0x02fc78f8, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fcbab4, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fccc04, (&forwardOffset<0x02fcdca8u, -4>));
BOTW_EXPORT(0x02fccc0c, (&forwardOffset<0x02fcde3cu, -4>));
BOTW_EXPORT(0x02fccc14, (&forwardOffset<0x02fcde74u, -4>));
BOTW_EXPORT(0x02fccc1c, (&forwardOffset<0x02fcde7cu, -4>));
BOTW_EXPORT(0x02fccc24, (&forwardOffset<0x02fcded4u, -4>));
BOTW_EXPORT(0x02fcccbc, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fcde74, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fcedc4, (&forwardOffset<0x02fd1d44u, -4>));
BOTW_EXPORT(0x02fcedcc, (&forwardOffset<0x02fd1ed8u, -4>));
BOTW_EXPORT(0x02fcedd4, (&forwardOffset<0x02fd1f10u, -4>));
BOTW_EXPORT(0x02fceddc, (&forwardOffset<0x02fd1f18u, -4>));
BOTW_EXPORT(0x02fcede4, (&forwardOffset<0x02fd1f70u, -4>));
BOTW_EXPORT(0x02fcef3c, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fd041c, (&forwardTail<0x03603e80u, u32>));
BOTW_EXPORT(0x02fd198c, (&forwardTail<0x03607a30u>));
BOTW_EXPORT(0x02fd1f10, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fd2e1c, (&forwardOffset<0x02fd3688u, -4>));
BOTW_EXPORT(0x02fd2e24, (&forwardOffset<0x02fd381cu, -4>));
BOTW_EXPORT(0x02fd2e2c, (&forwardOffset<0x02fd3854u, -4>));
BOTW_EXPORT(0x02fd2e34, (&forwardOffset<0x02fd385cu, -4>));
BOTW_EXPORT(0x02fd2e3c, (&forwardOffset<0x02fd38b4u, -4>));
BOTW_EXPORT(0x02fd2ebc, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fd3314, (&forwardTail<0x03603e80u, u32>));
BOTW_EXPORT(0x02fd3854, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fd447c, (&forwardOffset<0x02fd5364u, -4>));
BOTW_EXPORT(0x02fd4484, (&forwardOffset<0x02fd54f8u, -4>));
BOTW_EXPORT(0x02fd448c, (&forwardOffset<0x02fd5530u, -4>));
BOTW_EXPORT(0x02fd4494, (&forwardOffset<0x02fd5538u, -4>));
BOTW_EXPORT(0x02fd449c, (&forwardOffset<0x02fd5590u, -4>));
BOTW_EXPORT(0x02fd4528, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fd4bbc, (&forwardTail<0x03603e80u, u32>));
BOTW_EXPORT(0x02fd5530, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fd5f9c, (&forwardOffsetExact<0x02fd7aa4u, -4, void>));
BOTW_EXPORT(0x02fd5fa4, (&forwardOffset<0x02fd7c38u, -4>));
BOTW_EXPORT(0x02fd5fac, (&forwardOffset<0x02fd7c70u, -4>));
BOTW_EXPORT(0x02fd5fb4, (&forwardOffset<0x02fd7c78u, -4>));
BOTW_EXPORT(0x02fd5fbc, (&forwardOffset<0x02fd7cd0u, -4>));
BOTW_EXPORT(0x02fd603c, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fd6758, (&forwardTailExact<0x02fd66d8u, void, void*>));
BOTW_EXPORT(0x02fd6808, (&forwardTailExact<0x02fd675cu, void, void*>));
BOTW_EXPORT(0x02fd7c70, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fd8bec, (&forwardOffset<0x02fd8e60u, -4>));
BOTW_EXPORT(0x02fd8bf4, (&forwardOffset<0x02fd8ff4u, -4>));
BOTW_EXPORT(0x02fd8bfc, (&forwardOffset<0x02fd902cu, -4>));
BOTW_EXPORT(0x02fd8c04, (&forwardOffset<0x02fd9034u, -4>));
BOTW_EXPORT(0x02fd8c0c, (&forwardOffset<0x02fd908cu, -4>));
BOTW_EXPORT(0x02fd8c8c, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fd902c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fd9a8c, (&forwardOffsetExact<0x02fdd624u, -4, void>));
BOTW_EXPORT(0x02fd9a94, (&forwardOffset<0x02fdd7b8u, -4>));
BOTW_EXPORT(0x02fd9a9c, (&forwardOffset<0x02fdd7f0u, -4>));
BOTW_EXPORT(0x02fd9aa4, (&forwardOffset<0x02fdd7f8u, -4>));
BOTW_EXPORT(0x02fd9aac, (&forwardOffset<0x02fdd850u, -4>));
BOTW_EXPORT(0x02fd9c00, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fdc828, (&forwardTailExact<0x02fdc350u, void, void*>));
BOTW_EXPORT(0x02fdd7f0, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fde7cc, (&forwardOffset<0x02fdecc0u, -4>));
BOTW_EXPORT(0x02fde7d4, (&forwardOffset<0x02fdee54u, -4>));
BOTW_EXPORT(0x02fde7dc, (&forwardOffset<0x02fdee8cu, -4>));
BOTW_EXPORT(0x02fde7e4, (&forwardOffset<0x02fdee94u, -4>));
BOTW_EXPORT(0x02fde7ec, (&forwardOffset<0x02fdeeecu, -4>));
BOTW_EXPORT(0x02fde86c, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fdee8c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fdf8e0, (&forwardOffset<0x02fdfc00u, -4>));
BOTW_EXPORT(0x02fdf8e8, (&forwardOffset<0x02fdfd94u, -4>));
BOTW_EXPORT(0x02fdf8f0, (&forwardOffset<0x02fdfdccu, -4>));
BOTW_EXPORT(0x02fdf8f8, (&forwardOffset<0x02fdfdd4u, -4>));
BOTW_EXPORT(0x02fdf900, (&forwardOffset<0x02fdfe2cu, -4>));
BOTW_EXPORT(0x02fdf980, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fdfdcc, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fe0ca4, (&forwardOffset<0x02fe77a4u, -4>));
BOTW_EXPORT(0x02fe0cac, (&forwardOffset<0x02fe7938u, -4>));
BOTW_EXPORT(0x02fe0cb4, (&forwardOffset<0x02fe7970u, -4>));
BOTW_EXPORT(0x02fe0cbc, (&forwardOffset<0x02fe7978u, -4>));
BOTW_EXPORT(0x02fe0e78, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fe41c4, (&forwardOffsetExact<0x02e6dc50u, 7672, void, u32>));
BOTW_EXPORT(0x02fe46a8, (&forwardOffsetExact<0x02e70e50u, 7020, f32>));
BOTW_EXPORT(0x02fe47fc, (&forwardTail<0x03603e80u, u32>));
BOTW_EXPORT(0x02fe675c, (&forwardTail<0x03607a30u>));
BOTW_EXPORT(0x02fe735c, (&forwardTailExact<0x03a3fd18u, void, void*>));
BOTW_EXPORT(0x02fe7970, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fe88f4, (&forwardOffset<0x02fe9350u, -4>));
BOTW_EXPORT(0x02fe88fc, (&forwardOffset<0x02fe9388u, -4>));
BOTW_EXPORT(0x02fe8904, (&forwardOffset<0x02fe9390u, -4>));
BOTW_EXPORT(0x02fe890c, (&forwardOffset<0x02fe93e8u, -4>));
BOTW_EXPORT(0x02fe898c, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fe9388, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fe9ddc, (&forwardOffset<0x02feabfcu, -4>));
BOTW_EXPORT(0x02fe9de4, (&forwardOffset<0x02fead90u, -4>));
BOTW_EXPORT(0x02fe9dec, (&forwardOffset<0x02feadc8u, -4>));
BOTW_EXPORT(0x02fe9df4, (&forwardOffset<0x02feadd0u, -4>));
BOTW_EXPORT(0x02fe9dfc, (&forwardOffset<0x02feae28u, -4>));
BOTW_EXPORT(0x02fe9f18, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02feadc8, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02fec408, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02fec410, (&forwardOffset<0x02ff9294u, -4>));
BOTW_EXPORT(0x02fec418, (&forwardOffset<0x02ff9428u, -4>));
BOTW_EXPORT(0x02fec420, (&forwardOffset<0x02ff9460u, -4>));
BOTW_EXPORT(0x02fec428, (&forwardOffset<0x02ff9468u, -4>));
BOTW_EXPORT(0x02fec430, (&forwardOffset<0x02ff94c0u, -4>));
BOTW_EXPORT(0x02fecd3c, (&forwardTailExact<0x02fecbb4u, void, void*>));
BOTW_EXPORT(0x02fed16c, (&forwardTailExact<0x02fecea4u, void, void*>));
BOTW_EXPORT(0x02ff481c, (&forwardTail<0x03603e80u, u32>));
BOTW_EXPORT(0x02ff5cdc, (&forwardTail<0x02fed43cu>));
BOTW_EXPORT(0x02ff6868, (&forwardTail<0x03607a30u>));
BOTW_EXPORT(0x02ff9460, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02ffa320, (&forwardOffset<0x02ffc8f8u, -4>));
BOTW_EXPORT(0x02ffa328, (&forwardOffset<0x02ffca8cu, -4>));
BOTW_EXPORT(0x02ffa330, (&forwardOffset<0x02ffcac4u, -4>));
BOTW_EXPORT(0x02ffa338, (&forwardOffset<0x02ffcaccu, -4>));
BOTW_EXPORT(0x02ffa340, (&forwardOffset<0x02ffcb24u, -4>));
BOTW_EXPORT(0x02ffa488, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02ffa5f4, (&forwardTailExact<0x03060c94u, void, void*, f32>));
BOTW_EXPORT(0x02ffbe18, (&forwardTail<0x02ffbd80u>));
BOTW_EXPORT(0x02ffbe1c, (&forwardTail<0x02ffbd80u>));
BOTW_EXPORT(0x02ffbe20, (&forwardTail<0x02ffbd80u>));
BOTW_EXPORT(0x02ffcac4, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02ffdc2c, (&forwardOffset<0x02ffe1c0u, -4>));
BOTW_EXPORT(0x02ffdc34, (&forwardOffset<0x02ffe354u, -4>));
BOTW_EXPORT(0x02ffdc3c, (&forwardOffset<0x02ffe38cu, -4>));
BOTW_EXPORT(0x02ffdc44, (&forwardOffset<0x02ffe394u, -4>));
BOTW_EXPORT(0x02ffdc4c, (&forwardOffset<0x02ffe3ecu, -4>));
BOTW_EXPORT(0x02ffdccc, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x02ffe38c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x02ffedec, (&forwardOffset<0x030003d4u, -4>));
BOTW_EXPORT(0x02ffedf4, (&forwardOffset<0x03000568u, -4>));
BOTW_EXPORT(0x02ffedfc, (&forwardOffset<0x030005a0u, -4>));
BOTW_EXPORT(0x02ffee04, (&forwardOffset<0x030005a8u, -4>));
BOTW_EXPORT(0x02ffeeb0, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x030005a0, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x0300118c, (&forwardOffset<0x0300702cu, -4>));
BOTW_EXPORT(0x03001194, (&forwardOffset<0x030071c0u, -4>));
BOTW_EXPORT(0x0300119c, (&forwardOffset<0x030071f8u, -4>));
BOTW_EXPORT(0x030011a4, (&forwardOffset<0x03007200u, -4>));
BOTW_EXPORT(0x030011ac, (&forwardOffset<0x03007258u, -4>));
BOTW_EXPORT(0x03002488, (&forwardConstArg1<0x03002304u, 0x00000001u>));
BOTW_EXPORT(0x03002e90, (&forwardConstArg1<0x03002304u, 0x00000000u>));
BOTW_EXPORT(0x03002f28, (&forwardConstArg1<0x03002304u, 0x00000001u>));
BOTW_EXPORT(0x03004820, (&forwardConstArg1<0x03002304u, 0x00000000u>));
BOTW_EXPORT(0x0300493c, (&forwardGlobal<0x02e40268u, 0x10467c80u>));
BOTW_EXPORT(0x03004974, (&forwardConstArg1<0x03002304u, 0x00000000u>));
BOTW_EXPORT(0x03004a0c, (&forwardConstArg1<0x03002304u, 0x00000001u>));
BOTW_EXPORT(0x03004ad0, (&forwardConstArg1<0x03002304u, 0x00000004u>));
BOTW_EXPORT(0x030071f8, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x0300850c, (&forwardOffsetExact<0x0300c654u, -4, void>));
BOTW_EXPORT(0x03008514, (&forwardOffset<0x0300c7e8u, -4>));
BOTW_EXPORT(0x0300851c, (&forwardOffset<0x0300c820u, -4>));
BOTW_EXPORT(0x03008524, (&forwardOffset<0x0300c828u, -4>));
BOTW_EXPORT(0x0300852c, (&forwardOffset<0x0300c880u, -4>));
BOTW_EXPORT(0x03008708, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x03009e04, (&forwardMemberExact<0x03080f00u, 24, u32, u32, u32>));
BOTW_EXPORT(0x03009f84, (&forwardMemberExact<0x030813d0u, 24, u32, u32, u32>));
BOTW_EXPORT(0x0300a330, (&forwardOffset<0x02e68994u, 472>));
BOTW_EXPORT(0x0300c820, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x0300d240, (&forwardOffset<0x0300d580u, -4>));
BOTW_EXPORT(0x0300d248, (&forwardOffset<0x0300d714u, -4>));
BOTW_EXPORT(0x0300d250, (&forwardOffset<0x0300d74cu, -4>));
BOTW_EXPORT(0x0300d258, (&forwardOffset<0x0300d754u, -4>));
BOTW_EXPORT(0x0300d2e0, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x0300d74c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x0300e1b0, (&forwardOffset<0x0300e39cu, -4>));
BOTW_EXPORT(0x0300e1b8, (&forwardOffset<0x0300e530u, -4>));
BOTW_EXPORT(0x0300e1c0, (&forwardOffset<0x0300e568u, -4>));
BOTW_EXPORT(0x0300e1c8, (&forwardOffset<0x0300e570u, -4>));
BOTW_EXPORT(0x0300e1d0, (&forwardOffset<0x0300e5c8u, -4>));
BOTW_EXPORT(0x0300e568, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x0300efc4, (&forwardOffset<0x0300f948u, -4>));
BOTW_EXPORT(0x0300efcc, (&forwardOffset<0x0300fadcu, -4>));
BOTW_EXPORT(0x0300efd4, (&forwardOffset<0x0300fb14u, -4>));
BOTW_EXPORT(0x0300efdc, (&forwardOffset<0x0300fb1cu, -4>));
BOTW_EXPORT(0x0300efe4, (&forwardOffset<0x0300fb74u, -4>));
BOTW_EXPORT(0x0300f070, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x0300f4e0, (&forwardOffset<0x0305dd24u, 7016>));
BOTW_EXPORT(0x0300f600, (&forwardTail<0x0300f2e0u>));
BOTW_EXPORT(0x0300fb14, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x0301098c, (&forwardOffset<0x03012a80u, -4>));
BOTW_EXPORT(0x03010994, (&forwardOffset<0x03012c14u, -4>));
BOTW_EXPORT(0x0301099c, (&forwardOffset<0x03012c4cu, -4>));
BOTW_EXPORT(0x030109a4, (&forwardOffset<0x03012c54u, -4>));
BOTW_EXPORT(0x030109ac, (&forwardOffset<0x03012cacu, -4>));
BOTW_EXPORT(0x03010be4, (&forwardOffset<0x0305dd24u, 120>));
BOTW_EXPORT(0x03010bec, (&forwardTailExact<0x02e73e44u, u32, void*>));
BOTW_EXPORT(0x03010e50, (&forwardTail<0x03010c3cu>));
BOTW_EXPORT(0x03010e54, (&forwardTail<0x03010bf0u>));
BOTW_EXPORT(0x03010e58, (&forwardTail<0x03010c3cu>));
BOTW_EXPORT(0x03010e5c, (&forwardTail<0x03010bf0u>));
BOTW_EXPORT(0x030110b8, (&forwardMemberIfNonNullExact<0x02e7e9bcu, 7016, 0u, void, u32>));
BOTW_EXPORT(0x030110c8, (&forwardMemberIfNonNullExact<0x02e7ee84u, 7016, 0u, void>));
BOTW_EXPORT(0x03012c4c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x03013c70, (&forwardOffset<0x03015620u, -4>));
BOTW_EXPORT(0x03013c78, (&forwardOffset<0x030157b4u, -4>));
BOTW_EXPORT(0x03013c80, (&forwardOffset<0x030157ecu, -4>));
BOTW_EXPORT(0x03013c88, (&forwardOffset<0x030157f4u, -4>));
BOTW_EXPORT(0x03013c90, (&forwardOffset<0x0301584cu, -4>));
BOTW_EXPORT(0x03013d10, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x03013ff0, (&forwardOffset<0x0305dd24u, 76>));
BOTW_EXPORT(0x03014778, (&forwardTail<0x03014484u>));
BOTW_EXPORT(0x0301477c, (&forwardTail<0x03014478u>));
BOTW_EXPORT(0x03014780, (&forwardTail<0x03014484u>));
BOTW_EXPORT(0x03014784, (&forwardTail<0x03014478u>));
BOTW_EXPORT(0x03014860, (&forwardGlobal<0x02ec70d8u, 0x10469a30u>));
BOTW_EXPORT(0x030148f8, (&forwardMemberIfNonNullExact<0x02e7e9bcu, 7016, 0u, void, u32>));
BOTW_EXPORT(0x03014908, (&forwardMemberIfNonNullExact<0x02e7ee84u, 7016, 0u, void>));
BOTW_EXPORT(0x03015290, (&forwardTail<0x03a3fd18u>));
BOTW_EXPORT(0x030157ec, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x03016724, (&forwardOffset<0x0301a7e8u, -4>));
BOTW_EXPORT(0x0301672c, (&forwardOffset<0x0301a97cu, -4>));
BOTW_EXPORT(0x03016734, (&forwardOffset<0x0301a9b4u, -4>));
BOTW_EXPORT(0x0301673c, (&forwardOffset<0x0301a9bcu, -4>));
BOTW_EXPORT(0x03016744, (&forwardOffset<0x0301aa14u, -4>));
BOTW_EXPORT(0x030167c4, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x0301a9b4, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x0301c094, (&forwardOffset<0x0301eb9cu, -4>));
BOTW_EXPORT(0x0301c09c, (&forwardOffset<0x0301ed30u, -4>));
BOTW_EXPORT(0x0301c0a4, (&forwardOffset<0x0301ed68u, -4>));
BOTW_EXPORT(0x0301c0ac, (&forwardOffset<0x0301ed70u, -4>));
BOTW_EXPORT(0x0301c0b4, (&forwardOffset<0x0301edc8u, -4>));
BOTW_EXPORT(0x0301c160, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x0301d878, (&forwardTail<0x03603e80u, u32>));
BOTW_EXPORT(0x0301e8f8, (&forwardOffset<0x0305dd24u, 7088>));
BOTW_EXPORT(0x0301ed68, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x030202d4, (&forwardOffset<0x03020958u, -4>));
BOTW_EXPORT(0x030202dc, (&forwardOffset<0x03020aecu, -4>));
BOTW_EXPORT(0x030202e4, (&forwardOffset<0x03020b24u, -4>));
BOTW_EXPORT(0x030202ec, (&forwardOffset<0x03020b2cu, -4>));
BOTW_EXPORT(0x030202f4, (&forwardOffset<0x03020b84u, -4>));
BOTW_EXPORT(0x03020374, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x03020b24, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x030217e0, (&forwardOffset<0x030226d4u, -4>));
BOTW_EXPORT(0x030217e8, (&forwardOffset<0x03022868u, -4>));
BOTW_EXPORT(0x030217f0, (&forwardOffset<0x030228a0u, -4>));
BOTW_EXPORT(0x030217f8, (&forwardOffset<0x030228a8u, -4>));
BOTW_EXPORT(0x03021800, (&forwardOffset<0x03022900u, -4>));
BOTW_EXPORT(0x0302188c, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x030228a0, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x03023318, (&forwardOffset<0x030281acu, -4>));
BOTW_EXPORT(0x03023320, (&forwardOffset<0x030281e4u, -4>));
BOTW_EXPORT(0x03023328, (&forwardOffset<0x030281ecu, -4>));
BOTW_EXPORT(0x03023330, (&forwardOffset<0x03028244u, -4>));
BOTW_EXPORT(0x03023520, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x030281e4, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x03029cc0, (&forwardOffsetExact<0x0302ebd0u, -4, void>));
BOTW_EXPORT(0x03029cc8, (&forwardOffset<0x0302ed64u, -4>));
BOTW_EXPORT(0x03029cd0, (&forwardOffset<0x0302ed9cu, -4>));
BOTW_EXPORT(0x03029cd8, (&forwardOffset<0x0302eda4u, -4>));
BOTW_EXPORT(0x03029ce0, (&forwardOffset<0x0302edfcu, -4>));
BOTW_EXPORT(0x03029ed0, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x0302d3f8, (&forwardTailExact<0x0302ced8u, void, void*, f32>));
BOTW_EXPORT(0x0302ed9c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x030309c8, (&forwardOffset<0x03031018u, -4>));
BOTW_EXPORT(0x030309d0, (&forwardOffset<0x030311acu, -4>));
BOTW_EXPORT(0x030309d8, (&forwardOffset<0x030311e4u, -4>));
BOTW_EXPORT(0x030309e0, (&forwardOffset<0x030311ecu, -4>));
BOTW_EXPORT(0x030309e8, (&forwardOffset<0x03031244u, -4>));
BOTW_EXPORT(0x03030a68, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x030311e4, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x03031e10, (&forwardOffset<0x030389b0u, -4>));
BOTW_EXPORT(0x03031e18, (&forwardOffset<0x03038b44u, -4>));
BOTW_EXPORT(0x03031e20, (&forwardOffset<0x03038b7cu, -4>));
BOTW_EXPORT(0x03031e28, (&forwardOffset<0x03038b84u, -4>));
BOTW_EXPORT(0x03031e30, (&forwardOffset<0x03038bdcu, -4>));
BOTW_EXPORT(0x03031eb0, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x03038b7c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x03039b40, (&forwardOffset<0x0303d0c8u, -4>));
BOTW_EXPORT(0x03039b48, (&forwardOffset<0x0303d25cu, -4>));
BOTW_EXPORT(0x03039b50, (&forwardOffset<0x0303d294u, -4>));
BOTW_EXPORT(0x03039b58, (&forwardOffset<0x0303d29cu, -4>));
BOTW_EXPORT(0x03039b60, (&forwardOffset<0x0303d2f4u, -4>));
BOTW_EXPORT(0x03039c2c, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x0303d294, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x0303e54c, (&forwardOffset<0x0303eb7cu, -4>));
BOTW_EXPORT(0x0303e554, (&forwardOffset<0x0303ed10u, -4>));
BOTW_EXPORT(0x0303e55c, (&forwardOffset<0x0303ed48u, -4>));
BOTW_EXPORT(0x0303e564, (&forwardOffset<0x0303ed50u, -4>));
BOTW_EXPORT(0x0303e5ec, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x0303ed48, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x0303f978, (&forwardOffsetExact<0x03042e68u, -4, void>));
BOTW_EXPORT(0x0303f980, (&forwardOffset<0x03042ffcu, -4>));
BOTW_EXPORT(0x0303f988, (&forwardOffset<0x03043034u, -4>));
BOTW_EXPORT(0x0303f990, (&forwardOffset<0x0304303cu, -4>));
BOTW_EXPORT(0x0303f998, (&forwardOffset<0x03043094u, -4>));
BOTW_EXPORT(0x03043034, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x03043ca4, (&forwardOffset<0x03044250u, -4>));
BOTW_EXPORT(0x03043cac, (&forwardOffset<0x030443e4u, -4>));
BOTW_EXPORT(0x03043cb4, (&forwardOffset<0x0304441cu, -4>));
BOTW_EXPORT(0x03043cbc, (&forwardOffset<0x03044424u, -4>));
BOTW_EXPORT(0x03043cc4, (&forwardOffset<0x0304447cu, -4>));
BOTW_EXPORT(0x03043d44, (&forwardOffset<0x03008670u, -164>));
BOTW_EXPORT(0x03043e80, (&forwardMemberIfNonNull<0x02e6fc4cu, 7016>));
BOTW_EXPORT(0x0304441c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x030475f0, (&forwardMemberIfNonNullExact<0x037d72c8u, 20, 0u, void>));
BOTW_EXPORT(0x03047600, (&forwardMemberIfNonNullExact<0x037d739cu, 20, 0u, void>));
BOTW_EXPORT(0x03047610, (&forwardMemberIfNonNull<0x037d71f4u, 20>));
BOTW_EXPORT(0x03047860, (&forwardOffset<0x0305aca0u, -16>));
BOTW_EXPORT(0x03047868, (&forwardOffset<0x0305ad2cu, -16>));
BOTW_EXPORT(0x03047870, (&forwardOffset<0x0305add8u, -16>));
BOTW_EXPORT(0x03047880, (&forwardOffset<0x0305af44u, -16>));
BOTW_EXPORT(0x03047888, (&forwardOffset<0x0305aff0u, -16>));
BOTW_EXPORT(0x03047890, (&forwardOffset<0x0305b09cu, -16>));
BOTW_EXPORT(0x03048370, (&forwardGlobalExact<0x02e3576cu, 0x10467c34u, u32>));
BOTW_EXPORT(0x03049fa4, (&forwardOffset<0x03049f18u, -4>));
BOTW_EXPORT(0x030501d4, (&forwardConstArg1Exact<0x03050160u, 0x105481c8u, void>));
BOTW_EXPORT(0x030501e0, (&forwardConstArg1Exact<0x03050160u, 0x105481d0u, void>));
BOTW_EXPORT(0x03050ca0, (&forwardConstArg1Exact<0x03050ba8u, 0x105481d8u, void>));
BOTW_EXPORT(0x03050cac, (&forwardConstArg1Exact<0x03050ba8u, 0x105481c0u, void>));
BOTW_EXPORT(0x03050e40, (&forwardConstArg1Exact<0x03050ba8u, 0x105481d0u, void>));
BOTW_EXPORT(0x030514f0, (&forwardConstArg1Exact<0x030513f8u, 0x105481d8u, void>));
BOTW_EXPORT(0x030514fc, (&forwardConstArg1Exact<0x030513f8u, 0x105481c0u, void>));
BOTW_EXPORT(0x03051554, (&forwardConstArg1Exact<0x030513f8u, 0x105481d0u, void>));
BOTW_EXPORT(0x03051954, (&forwardConstArg1Exact<0x03050160u, 0x105481d8u, void>));
BOTW_EXPORT(0x03051ab0, (&forwardConstArg1Exact<0x030519b8u, 0x105481d8u, void>));
BOTW_EXPORT(0x03051abc, (&forwardConstArg1Exact<0x030519b8u, 0x105481c0u, void>));
BOTW_EXPORT(0x03051b18, (&forwardConstArg1Exact<0x030519b8u, 0x105481d0u, void>));
BOTW_EXPORT(0x03052198, (&forwardTailExact<0x030501ecu, void>));
BOTW_EXPORT(0x03059300, (&forwardConstArg1Exact<0x03054d98u, 0x00000000u, void>));
BOTW_EXPORT(0x03059308, (&forwardTailExact<0x03055864u, void, void*>));
BOTW_EXPORT(0x0305931c, (&forwardTailExact<0x03055864u, void, void*>));
BOTW_EXPORT(0x030593b4, (&forwardTailExact<0x03055864u, void, void*>));
BOTW_EXPORT(0x03059d2c, (&forwardConstArg1Exact<0x030509f4u, 0x00000002u, void>));
BOTW_EXPORT(0x03059d34, (&forwardConstArg1Exact<0x030509f4u, 0x00000000u, void>));
BOTW_EXPORT(0x0305eab8, (&forwardOffset<0x0305fffcu, -4>));
BOTW_EXPORT(0x0305eac0, (&forwardOffset<0x03060190u, -4>));
BOTW_EXPORT(0x0305eac8, (&forwardOffset<0x030601c8u, -4>));
BOTW_EXPORT(0x0305ead0, (&forwardOffset<0x030601d0u, -4>));
BOTW_EXPORT(0x0305ead8, (&forwardOffset<0x03060228u, -4>));
BOTW_EXPORT(0x0305eae0, (&forwardOffset<0x030602acu, -164>));
BOTW_EXPORT(0x030601c8, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x03060e30, (&forwardTailExact<0x03060d8cu, void, void*>));
BOTW_EXPORT(0x03061288, (&forwardConstArg1Exact<0x02e19494u, 0x00000000u, u32>));
BOTW_EXPORT(0x0306a1b4, (&forwardTailExact<0x034ddee0u, void>));
BOTW_EXPORT(0x0306a658, (&forwardTailExact<0x034ddee0u, void>));
BOTW_EXPORT(0x03071040, (&forwardGlobal<0x03058580u, 0x1046bdd8u>));
BOTW_EXPORT(0x0307104c, (&forwardGlobalExact<0x03058688u, 0x1046bdd8u, void>));
BOTW_EXPORT(0x03071dd4, (&forwardGlobal<0x03058b40u, 0x1046bdd8u>));
BOTW_EXPORT(0x030731ec, (&forwardConstArg1Unary<0x03073184u, 0x10549fecu>));
BOTW_EXPORT(0x03075c08, (&forwardGlobalIfNonNullExact<0x02ec7cdcu, 0x10469a30u, void>));
BOTW_EXPORT(0x03075d40, (&forwardGlobalIfNonNull<0x02ec7708u, 0x10469a30u>));
BOTW_EXPORT(0x03075d54, (&forwardGlobalIfNonNull<0x02ec7974u, 0x10469a30u>));
BOTW_EXPORT(0x03075f7c, (&forwardGlobalIfNonNullExact<0x02ec7cdcu, 0x10469a30u, void>));
BOTW_EXPORT(0x0307be1c, (&forwardGlobalIfNonNull<0x02e86f1cu, 0x10469878u>));
BOTW_EXPORT(0x0307cb34, (&forwardGlobalIfNonNullExact<0x0305219cu, 0x1046bdd8u, void>));
BOTW_EXPORT(0x0307cb48, (&forwardGlobalExact<0x03059aa4u, 0x1046bdd8u, void>));
BOTW_EXPORT(0x0307cbe8, (&forwardGlobalExact<0x03051560u, 0x1046bdd8u, void>));
BOTW_EXPORT(0x0307cd2c, (&forwardTail<0x0307cc9cu>));
BOTW_EXPORT(0x0307d9d4, (&forwardTailExact<0x02f756b0u, u32>));
BOTW_EXPORT(0x0307d9d8, (&forwardGlobal<0x02e8f418u, 0x104698d0u>));
BOTW_EXPORT(0x0307dabc, (&forwardTailExact<0x02f3fa20u, u32>));
BOTW_EXPORT(0x0307daf8, (&forwardTailExact<0x02f756b0u, u32>));
BOTW_EXPORT(0x0307dea4, (&forwardGlobalIfNonNullExact<0x02eb9cd4u, 0x10469978u, void>));
BOTW_EXPORT(0x0307deb8, (&forwardGlobalIfNonNullExact<0x02eb9e1cu, 0x10469978u, void>));
BOTW_EXPORT(0x0307e078, (&forwardGlobalExact<0x03049c68u, 0x1046bdd8u, void>));
BOTW_EXPORT(0x0307e460, (&forwardGlobalExact<0x0305d680u, 0x1046bdd8u, u32>));

} // namespace uking::ui

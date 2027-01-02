// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace ksys {

namespace {

template <u32 Target, typename Ret = void, typename... Extra>
[[maybe_unused]] Ret forwardTail(void* a0, u32 a1, u32 a2, u32 a3, Extra... extra) {
    return botw::abi::tail_call<Ret>(Target, a0, a1, a2, a3, extra...);
}

template <u32 Target>
[[maybe_unused]] u32 forwardTail7Ret(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    return botw::abi::tail_call<u32>(Target, a0, a1, a2, a3, a4, a5, a6);
}

template <u32 Target, s32 Offset>
[[maybe_unused]] u32 forwardOffsetRet(u8* self, u32 a1, u32 a2, u32 a3) {
#if BOTW_GUEST_LAYOUT
    const u32 adjusted = botw::host_to_guest(self) + static_cast<u32>(Offset);
    return botw::abi::tail_call<u32>(Target, adjusted, a1, a2, a3);
#else
    return botw::abi::tail_call<u32>(Target, self + Offset, a1, a2, a3);
#endif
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

template <u32 Target, s32 Offset, typename Ret = void, typename... Extra>
[[maybe_unused]] Ret forwardMember(u8* self, u32 a1, u32 a2, u32 a3, Extra... extra) {
    void* member = *reinterpret_cast<gptr<void>*>(self + Offset);
    return botw::abi::tail_call<Ret>(Target, member, a1, a2, a3, extra...);
}

template <u32 Target, s32 Offset> [[maybe_unused]] u32 forwardMember2(u8* self, u32 a1) {
    void* member = *reinterpret_cast<gptr<void>*>(self + Offset);
    return botw::abi::tail_call<u32>(Target, member, a1);
}

template <u32 Target, s32 Offset> [[maybe_unused]] f32 forwardMemberF32(u8* self) {
    void* member = *reinterpret_cast<gptr<void>*>(self + Offset);
    return botw::abi::tail_call<f32>(Target, member);
}

template <u32 Target, s32 Offset, typename Ret = void, u32 ResultIfNull = 0u, typename... Extra>
[[maybe_unused]] Ret forwardMemberIfNonNull(u8* self, u32 a1, u32 a2, u32 a3, Extra... extra) {
    void* member = *reinterpret_cast<gptr<void>*>(self + Offset);
    if (member != nullptr)
        return botw::abi::tail_call<Ret>(Target, member, a1, a2, a3, extra...);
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

template <u32 Target, u32 C4, typename Ret = void, typename... Extra>
[[maybe_unused]] Ret forwardConstArg1(void* self, u32 unused, u32 a2, u32 a3, Extra... extra) {
    (void)unused;
    return botw::abi::tail_call<Ret>(Target, self, C4, a2, a3, extra...);
}

template <u32 Target, u32 C4> [[maybe_unused]] u32 forwardConstArg1Only(void* self) {
    return botw::abi::tail_call<u32>(Target, self, C4);
}

template <u32 Target, u32 C4, u32 C5, typename Ret = void>
[[maybe_unused]] Ret forwardConstArg12(void* self) {
    return botw::abi::tail_call<Ret>(Target, self, C4, C5);
}

template <u32 Target, typename Ret, u32... Constants>
[[maybe_unused]] Ret forwardConstArgs(void* self) {
    return botw::abi::tail_call<Ret>(Target, self, Constants...);
}

template <u32 Target, u32 C8>
[[maybe_unused]] void forwardWithSixthArg(void* self, u32 a1, u32 a2, u32 a3, u32 a4) {
    botw::abi::tail_call<void>(Target, self, a1, a2, a3, a4, C8);
}

template <u32 Target, u32 C3, typename Ret = void>
[[maybe_unused]] Ret forwardConstArg0(void* unused, u32 a1, u32 a2, u32 a3) {
    (void)unused;
    return botw::abi::tail_call<Ret>(Target, C3, a1, a2, a3);
}

template <u32 Target, u32 C5>
[[maybe_unused]] void forwardConstArg2(void* self, u32 a1, u32 unused, u32 a3) {
    (void)unused;
    botw::abi::tail_call<void>(Target, self, a1, C5, a3);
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

BOTW_EXPORT(0x0318040c, (&forwardTailExact<0x03acfdbcu, u32, void*>));
BOTW_EXPORT(0x031855bc, (&forwardMemberIfNonNullExact<0x03188ae0u, 0, 0u, void>));
BOTW_EXPORT(0x031855cc, (&forwardMemberIfNonNull<0x03188b18u, 0>));
BOTW_EXPORT(0x031855dc, (&forwardMemberIfNonNullExact<0x03188c88u, 0, 0u, void>));
BOTW_EXPORT(0x031855ec, (&forwardMemberIfNonNullExact<0x03188ca4u, 0, 0u, void>));
BOTW_EXPORT(0x031855fc, (&forwardMemberIfNonNullExact<0x031898bcu, 0, 0u, void, u32>));
BOTW_EXPORT(0x03188a74, (&forwardOffsetExact<0x03189b34u, 12, void, u32, u32>));
BOTW_EXPORT(0x03188a7c, (&forwardOffsetExact<0x03185b0cu, 184, void, u32, u32>));
BOTW_EXPORT(0x0318f84c, (&forwardMemberIfNonNullExact<0x03970fdcu, 0, 0u, u32, u32>));
BOTW_EXPORT(0x0318f864, (&forwardMemberIfNonNullExact<0x03971044u, 0, 0u, u32, u32, u32>));
BOTW_EXPORT(0x03191b40, (&forwardOffsetExact<0x0386d0f0u, 20, void, u32, u32>));
BOTW_EXPORT(0x03191b48, (&forwardOffsetExact<0x0386d0f0u, 232, void, u32, u32>));
BOTW_EXPORT(0x03191b50, (&forwardOffsetExact<0x0386d148u, 20, void, u32>));
BOTW_EXPORT(0x03191b58, (&forwardOffsetExact<0x0386d148u, 232, void, u32>));
BOTW_EXPORT(0x03191b60, (&forwardOffsetExact<0x0386d048u, 20, void, u32>));
BOTW_EXPORT(0x03191b68, (&forwardOffsetExact<0x0386d048u, 232, void, u32>));
BOTW_EXPORT(0x03191b70, (&forwardOffsetExact<0x0386d1a0u, 20, u32>));
BOTW_EXPORT(0x03191b78, (&forwardOffsetExact<0x0386d1a0u, 232, u32>));
BOTW_EXPORT(0x03191b80, (&forwardOffsetExact<0x0386d1b8u, 20, u32>));
BOTW_EXPORT(0x03191b90, (&forwardOffsetExact<0x0386cf60u, 20, void>));
BOTW_EXPORT(0x03191b98, (&forwardOffsetExact<0x0386cf60u, 232, void>));
BOTW_EXPORT(0x03191ba0, (&forwardOffsetExact<0x0386d1b0u, 20, u32>));
BOTW_EXPORT(0x03191ba8, (&forwardOffsetExact<0x0386d1b0u, 232, u32>));
BOTW_EXPORT(0x03199684, (&forwardTailExact<0x03195418u, void, void*>));
BOTW_EXPORT(0x031a77c4, (&forwardOffsetExact<0x0308ed3cu, 388, void>));
BOTW_EXPORT(0x031a8bec, (&forwardTailExact<0x031a8778u, void, void*, u32>));
BOTW_EXPORT(0x031a927c, (&forwardGlobalExact<0x031a959cu, 0x1046d2dcu, u32>));
BOTW_EXPORT(0x031a9288, (&forwardGlobalExact<0x031a9a78u, 0x1046d2dcu, u32>));
BOTW_EXPORT(0x031ac850, (&forwardTail<0x031ac3e4u>));
BOTW_EXPORT(0x031c7864, (&forwardConstArg2Exact<0x031c7720u, 0x00000000u, void>));
BOTW_EXPORT(0x031c7f6c, (&forwardOffset<0x031c7ebcu, -8>));
BOTW_EXPORT(0x031c8784, (&forwardOffset<0x031c86acu, -4>));
BOTW_EXPORT(0x031d67e0, (&forwardMemberExact<0x031b1f18u, 232, u32>));
BOTW_EXPORT(0x031d68b8, (&forwardMemberIfNonNullExact<0x031eba80u, 228, 0x1u, u32, u32>));
BOTW_EXPORT(0x031e0838, (&forwardTailExact<0x031dffccu, void, void*>));
BOTW_EXPORT(0x031e5db8, (&forwardMemberIfNonNullExact<0x031eba80u, 0, 0x1u, u32, u32>));
BOTW_EXPORT(0x031f5b24, (&forwardOffset<0x037965c0u, -240>));
BOTW_EXPORT(0x031f5b2c, (&forwardOffset<0x0379851cu, -236>));
BOTW_EXPORT(0x031f5cb8, (&forwardTail<0x037988c4u, u32>));
BOTW_EXPORT(0x031fad48, (&forwardOffset<0x031fb030u, 904>));
BOTW_EXPORT(0x031fad50, (&forwardOffset<0x031fb114u, 904, u32>));
BOTW_EXPORT(0x031fb298, (&forwardGlobalIfNonNullExact<0x03891e48u, 0x1047c8ccu, void>));
BOTW_EXPORT(0x031fb2ac, (&forwardGlobalIfNonNullExact<0x03891eccu, 0x1047c8ccu, void>));
BOTW_EXPORT(0x031fcaf8, (&forwardTail<0x03415af8u>));
BOTW_EXPORT(0x031fcafc, (&forwardTail<0x03414d74u>));
BOTW_EXPORT(0x031fde34, (&forwardGlobal<0x0317a128u, 0x1046ce60u>));
BOTW_EXPORT(0x031fde94, (&forwardGlobal<0x038571c4u, 0x1047c728u>));
BOTW_EXPORT(0x031fe710, (&forwardMember<0x037e3af0u, 12>));
BOTW_EXPORT(0x031fe808, (&forwardGlobalIfNonNull<0x037c8664u, 0x1047c318u>));
BOTW_EXPORT(0x031ff718, (&forwardTailExact<0x031febb8u, void, void*>));
BOTW_EXPORT(0x031ffde8, (&forwardOffset<0x032051ecu, -28>));
BOTW_EXPORT(0x032003b8, (&forwardOffset<0x03205364u, -16>));
BOTW_EXPORT(0x032003c0, (&forwardOffset<0x032053f0u, -16>));
BOTW_EXPORT(0x0322de10, (&forwardOffsetExact<0x03208cd4u, 4, u32, u32>));
BOTW_EXPORT(0x0322de18, (&forwardOffsetExact<0x03208cd4u, 16, u32, u32>));
BOTW_EXPORT(0x0322de20, (&forwardOffsetExact<0x03208cd4u, 28, u32, u32>));
BOTW_EXPORT(0x0322de28, (&forwardOffsetExact<0x03208cd4u, 40, u32, u32>));
BOTW_EXPORT(0x0322de30, (&forwardOffsetExact<0x03208cd4u, 52, u32, u32>));
BOTW_EXPORT(0x0322de38, (&forwardOffsetExact<0x03208cd4u, 64, u32, u32>));
BOTW_EXPORT(0x0322de40, (&forwardOffsetExact<0x03208cd4u, 76, u32, u32>));
BOTW_EXPORT(0x0322de48, (&forwardOffsetExact<0x03208cd4u, 88, u32, u32>));
BOTW_EXPORT(0x0322de50, (&forwardOffsetExact<0x03208de4u, 112, u32, u32>));
BOTW_EXPORT(0x0322de58, (&forwardOffsetExact<0x03208de4u, 124, u32, u32>));
BOTW_EXPORT(0x0322de60, (&forwardOffsetExact<0x03208de4u, 136, u32, u32>));
BOTW_EXPORT(0x0322de68, (&forwardOffsetExact<0x03208de4u, 160, u32, u32>));
BOTW_EXPORT(0x0322de70, (&forwardOffsetExact<0x03208de4u, 172, u32, u32>));
BOTW_EXPORT(0x0322de78, (&forwardOffsetExact<0x03208de4u, 184, u32, u32>));
BOTW_EXPORT(0x0322de80, (&forwardOffsetExact<0x03208de4u, 196, u32, u32>));
BOTW_EXPORT(0x0322de88, (&forwardConstArg0Exact<0x0323229cu, 0x1054c718u, void, u32, u32>));
BOTW_EXPORT(0x03401f14, (&forwardOffset<0x03401e20u, -4>));
BOTW_EXPORT(0x03402098, (&forwardOffset<0x03401f1cu, -4, void, u32>));
BOTW_EXPORT(0x034042d8, (&forwardOffset<0x034030c4u, -4, void, u32>));
BOTW_EXPORT(0x03404440, (&forwardOffset<0x034042e0u, -4, void, u32>));
BOTW_EXPORT(0x03404664, (&forwardOffset<0x03404448u, -4, void, u32>));
BOTW_EXPORT(0x0340472c, (&forwardOffset<0x0340466cu, -4, void, u32>));
BOTW_EXPORT(0x0340479c, (&forwardOffset<0x03404798u, -4>));
BOTW_EXPORT(0x03404b90, (&forwardOffset<0x034047a4u, -8>));
BOTW_EXPORT(0x03404cd4, (&forwardOffset<0x03404b98u, -8>));
BOTW_EXPORT(0x0340ee9c, (&forwardOffset<0x0341a280u, -16>));
BOTW_EXPORT(0x0340eea4, (&forwardOffset<0x0341a30cu, -16>));
BOTW_EXPORT(0x0340eeac, (&forwardOffset<0x0341a3b8u, -16>));
BOTW_EXPORT(0x0340eeb4, (&forwardOffset<0x0341a464u, -16>));
BOTW_EXPORT(0x0340eec4, (&forwardOffset<0x0341a5bcu, -16>));
BOTW_EXPORT(0x0340eecc, (&forwardOffset<0x0341a6c8u, -16>));
BOTW_EXPORT(0x0340eed4, (&forwardOffset<0x0341a788u, -16>));
BOTW_EXPORT(0x0340f0cc, (&forwardGlobalIfNonNullExact<0x0367a1e0u, 0x1047be88u, void>));
BOTW_EXPORT(0x034145cc, (&forwardConstArg0Exact<0x037e6fbcu, 0x10553844u, void>));
BOTW_EXPORT(0x03415494, (&forwardGlobalIfNonNullExact<0x03786304u, 0x1047c210u, void>));
BOTW_EXPORT(0x03416644, (&forwardGlobalIfNonNull<0x037c8540u, 0x1047c318u>));
BOTW_EXPORT(0x0341a9f0, (&forwardGlobalIfNonNull<0x037c7720u, 0x1047c318u>));
BOTW_EXPORT(0x0341aa58, (&forwardGlobalIfNonNull<0x037cb050u, 0x1047c318u>));
BOTW_EXPORT(0x0341aacc, (&forwardTail<0x0340eedcu>));
BOTW_EXPORT(0x0341ab9c, (&forwardGlobalIfNonNull<0x037c8664u, 0x1047c318u>));
BOTW_EXPORT(0x0341c300, (&forwardOffset<0x037e56e0u, 88>));
BOTW_EXPORT(0x0342101c, (&forwardTailExact<0x0396c904u, u32, void*, u32, u32>));
BOTW_EXPORT(0x03421120, (&forwardTailExact<0x0396ce3cu, u32, void*>));
BOTW_EXPORT(0x03421124, (&forwardTailExact<0x0396bf60u, u32, void*>));
BOTW_EXPORT(0x03425438, (&forwardMemberExact<0x03429fa0u, 24, void, u32>));
BOTW_EXPORT(0x03425440, (&forwardMemberExact<0x0342a00cu, 24, void, u32>));
BOTW_EXPORT(0x03425448, (&forwardMemberExact<0x0342a074u, 24, void, u32>));
BOTW_EXPORT(0x03425450, (&forwardMemberExact<0x0342a0e0u, 24, void, u32>));
BOTW_EXPORT(0x03425bd4, (&forwardTailExact<0x03425ab4u, u32, void*>));
BOTW_EXPORT(0x03448b28, (&forwardMemberExact<0x0415c1ccu, 36, void, f32>));
BOTW_EXPORT(0x03448b30, (&forwardMemberExact<0x0415b890u, 40, void, f32>));
BOTW_EXPORT(0x03449cb4, (&forwardTailExact<0x03448d34u, u32, void*, u32, u32>));
BOTW_EXPORT(0x03449cb8, (&forwardMemberExact<0x03485c18u, 4, u32>));
BOTW_EXPORT(0x0344a28c, (&forwardMemberExact<0x034874dcu, 4, void, u32>));
BOTW_EXPORT(0x0344a294, (&forwardMemberExact<0x03486c10u, 4, u32>));
BOTW_EXPORT(0x0344a508, (&forwardTailExact<0x0344a4e0u, f32, void*>));
BOTW_EXPORT(0x0344a530, (&forwardMemberExact<0x03453dbcu, 32, u32>));
BOTW_EXPORT(0x0344a890, (&forwardMember2<0x03488aecu, 4>));
BOTW_EXPORT(0x0344b764, (&forwardMember<0x0348ccc8u, 4, void, f32>));
BOTW_EXPORT(0x0344b76c, (&forwardMemberF32<0x0348cd20u, 4>));
BOTW_EXPORT(0x0344bac4, (&forwardMemberExact<0x03487920u, 4, void>));
BOTW_EXPORT(0x0344c5cc, (&forwardMemberExact<0x03488c2cu, 4, f32>));
BOTW_EXPORT(0x0344e698, (&forwardMemberExact<0x03488b8cu, 4, void, u32>));
BOTW_EXPORT(0x0344e748, (&forwardMemberExact<0x03487098u, 4, void, u32>));
BOTW_EXPORT(0x0344e768, (&forwardMemberExact<0x03486fe8u, 4, void, u32>));
BOTW_EXPORT(0x0344e9d8, (&forwardMemberF32<0x0348d0b0u, 4>));
BOTW_EXPORT(0x0344eaa0, (&forwardMember<0x0348d1a8u, 4, u32>));
BOTW_EXPORT(0x0344eb68, (&forwardMemberExact<0x0348d39cu, 4, u32>));
BOTW_EXPORT(0x0344ec40, (&forwardMemberF32<0x0348e684u, 4>));
BOTW_EXPORT(0x0344ec48, (&forwardMemberExact<0x0348c390u, 4, void, u32>));
BOTW_EXPORT(0x0344ec50, (&forwardMemberExact<0x03488c8cu, 4, void, u32>));
BOTW_EXPORT(0x0344f174, (&forwardMemberExact<0x03453db4u, 32, void, u32>));
BOTW_EXPORT(0x0344f5c4, (&forwardConstArg1Exact<0x0344a830u, 0x00000001u, void>));
BOTW_EXPORT(0x0344f5cc, (&forwardConstArg1Exact<0x0344a830u, 0x00000000u, void>));
BOTW_EXPORT(0x0344f61c, (&forwardMember<0x0348f038u, 4, void, f32>));
BOTW_EXPORT(0x0344fffc, (&forwardMemberExact<0x0344fc08u, 140, void, u32>));
BOTW_EXPORT(0x03453d4c, (&forwardTail<0x0406bfd8u>));
BOTW_EXPORT(0x03453d50, (&forwardTail<0x0406c030u>));
BOTW_EXPORT(0x034571fc, (&forwardOffset<0x0415a03cu, -8>));
BOTW_EXPORT(0x03457204, (&forwardOffset<0x0415a09cu, -8>));
BOTW_EXPORT(0x0345720c, (&forwardOffset<0x0415a140u, -12>));
BOTW_EXPORT(0x034588ec, (&forwardConstArg12<0x03458808u, 0x00000001u, 0x00000001u>));
BOTW_EXPORT(0x03462684, (&forwardMemberExact<0x0406032cu, 124, void, u32>));
BOTW_EXPORT(0x0346710c, (&forwardTail<0x03466cb8u>));
BOTW_EXPORT(0x0346a0c8, (&forwardTail<0x03e75104u, u32, u32, u32, u32>));
BOTW_EXPORT(0x0346b1c4, (&forwardOffset<0x0346a5d8u, -8>));
BOTW_EXPORT(0x0346b274, (&forwardOffset<0x0346b1ccu, -8>));
BOTW_EXPORT(0x034712e4, (&forwardOffset<0x03471294u, -8>));
BOTW_EXPORT(0x0347130c, (&forwardOffset<0x034712ecu, -8>));
BOTW_EXPORT(0x03471318, (&forwardOffset<0x03471314u, -8>));
BOTW_EXPORT(0x03476100, (&forwardOffset<0x03479da0u, -16>));
BOTW_EXPORT(0x03476108, (&forwardOffset<0x03479e2cu, -16>));
BOTW_EXPORT(0x03477240, (&forwardMember<0x03481d60u, 28, void, f32>));
BOTW_EXPORT(0x03477248, (&forwardMemberExact<0x03481d94u, 28, void>));
BOTW_EXPORT(0x03479bc8, (&forwardMemberExact<0x038d0cccu, 32, void, u32>));
BOTW_EXPORT(0x03479bd0, (&forwardMemberExact<0x038d0af8u, 32, void, u32>));
BOTW_EXPORT(0x03484ec8, (&forwardTail<0x03484ae8u>));
BOTW_EXPORT(0x03486cd0, (&forwardTail<0x03486c74u>));
BOTW_EXPORT(0x03486d7c, (&forwardTail<0x03486c74u>));
BOTW_EXPORT(0x0348e6e0, (&forwardOffsetExact<0x030bb668u, 20, void>));
BOTW_EXPORT(0x0348e6e8, (&forwardOffsetExact<0x030bb69cu, 20, void>));
BOTW_EXPORT(0x03490d7c, (&forwardTailExact<0x03495554u, u32, void*, u32>));
BOTW_EXPORT(0x03490e78, (&forwardMemberExact<0x034aae98u, 140, u32, u32>));
BOTW_EXPORT(0x034910e0, (&forwardTailExact<0x03495bacu, void, void*, u32>));
BOTW_EXPORT(0x03491170, (&forwardMemberExact<0x034ababcu, 140, void, u32>));
BOTW_EXPORT(0x034913fc, (&forwardTailExact<0x0349424cu, u32, void*, u32>));
BOTW_EXPORT(0x03491488, (&forwardMemberExact<0x034acae0u, 140, void, u32, u32>));
BOTW_EXPORT(0x034914f4, (&forwardMemberExact<0x034ac844u, 140, u32, u32>));
BOTW_EXPORT(0x03491778, (&forwardTailExact<0x0349685cu, u32, void*, u32>));
BOTW_EXPORT(0x0349177c, (&forwardMember<0x034ad720u, 140>));
BOTW_EXPORT(0x03491784, (&forwardMember<0x034ad724u, 140>));
BOTW_EXPORT(0x0349178c, (&forwardMember<0x034ad728u, 140>));
BOTW_EXPORT(0x03491794, (&forwardMember<0x034ad72cu, 140>));
BOTW_EXPORT(0x0349179c, (&forwardMember<0x034ad730u, 140, u32>));
BOTW_EXPORT(0x034917a4, (&forwardMemberExact<0x034ad738u, 140, void, u32, u32>));
BOTW_EXPORT(0x034917ac, (&forwardMemberExact<0x034ad8d4u, 140, u32, u32>));
BOTW_EXPORT(0x03491a44, (&forwardTailExact<0x034948a4u, u32, void*, u32>));
BOTW_EXPORT(0x03491ac8, (&forwardMemberExact<0x034af4f4u, 140, f32>));
BOTW_EXPORT(0x03491ad0, (&forwardMemberExact<0x034af4fcu, 140, void, u32, u32>));
BOTW_EXPORT(0x03491b48, (&forwardMemberExact<0x034af258u, 140, u32, u32>));
BOTW_EXPORT(0x03491dcc, (&forwardTail<0x03494efcu, u32>));
BOTW_EXPORT(0x03491e50, (&forwardMemberExact<0x034afea0u, 140, f32>));
BOTW_EXPORT(0x03491e58, (&forwardMemberExact<0x034afeacu, 140, f32>));
BOTW_EXPORT(0x03491e60, (&forwardMemberExact<0x034afb88u, 140, void, u32>));
BOTW_EXPORT(0x0349bef0, (&forwardOffsetExact<0x034da3d8u, 544, u32>));
BOTW_EXPORT(0x0349c0ac, (&forwardConstArg2Exact<0x0349e604u, 0x00000000u, void>));
BOTW_EXPORT(0x0349c0b4, (&forwardConstArg2Exact<0x0349e698u, 0x00000001u, void>));
BOTW_EXPORT(0x0349c0bc, (&forwardConstArg2<0x0349e72cu, 0x00000003u>));
BOTW_EXPORT(0x0349c0c4, (&forwardConstArg2Exact<0x0349e7c0u, 0x00000002u, void>));
BOTW_EXPORT(0x0349c0cc, (&forwardConstArg2<0x0349e854u, 0x00000004u>));
BOTW_EXPORT(0x0349e990, (&forwardTailExact<0x03496204u, u32, void*, u32>));
BOTW_EXPORT(0x0349e994, (&forwardMemberExact<0x034b2654u, 140, void, u32, u32>));
BOTW_EXPORT(0x0349e9c8, (&forwardMember2<0x034b21a0u, 140>));
BOTW_EXPORT(0x0349e9dc, (&forwardMemberExact<0x034b28c8u, 140, void, f32>));
BOTW_EXPORT(0x0349ec1c, (&forwardMemberExact<0x0348609cu, 0, u32>));
BOTW_EXPORT(0x0349ec24, (&forwardMemberExact<0x0348ff54u, 0, u32>));
BOTW_EXPORT(0x0349ec2c, (&forwardMemberExact<0x03485d78u, 0, void, u32>));
BOTW_EXPORT(0x034a6bdc, (&forwardOffsetExact<0x034a8c78u, 36, void, u32>));
BOTW_EXPORT(0x034a6be4, (&forwardOffsetExact<0x034a97c4u, 36, void, u32>));
BOTW_EXPORT(0x034a8bb4, (&forwardMember<0x034a871cu, 4>));
BOTW_EXPORT(0x034aa714, (&forwardTailExact<0x03493bf4u, u32, void*, u32>));
BOTW_EXPORT(0x034aa81c, (&forwardMemberExact<0x034b3350u, 140, u32, u32>));
BOTW_EXPORT(0x034ad720, (&forwardTail<0x034ae534u>));
BOTW_EXPORT(0x034ad724, (&forwardTail<0x034ae620u>));
BOTW_EXPORT(0x034ad728, (&forwardTail<0x034ae70cu>));
BOTW_EXPORT(0x034ad72c, (&forwardTail<0x034ae7f8u>));
BOTW_EXPORT(0x034ad730, (&forwardTail<0x034ae8e4u, u32>));
BOTW_EXPORT(0x034b3d88, (&forwardTailExact<0x034b3d78u, void, void*>));
BOTW_EXPORT(0x034b475c, (&forwardTailExact<0x034b3df4u, u32, void*, u32>));
BOTW_EXPORT(0x034b9888, (&forwardOffset<0x034b978cu, -8, void, u32, u32, u32, u32>));
BOTW_EXPORT(0x034b9da8, (&forwardOffset<0x034b9d00u, -16>));
BOTW_EXPORT(0x034b9e50, (&forwardOffset<0x034b9db0u, -20>));
BOTW_EXPORT(0x034baf80, (&forwardTailExact<0x034baeb0u, u32, void*, u32>));
BOTW_EXPORT(0x034bc870, (&forwardTail<0x034bc65cu>));
BOTW_EXPORT(0x034c5488, (&forwardMember<0x038daa40u, 8, u32>));
BOTW_EXPORT(0x034cf77c, (&forwardOffset<0x034cf744u, -8>));
BOTW_EXPORT(0x034cfc28, (&forwardOffset<0x034cfb80u, -16>));
BOTW_EXPORT(0x034cfcd0, (&forwardOffset<0x034cfc30u, -20>));
BOTW_EXPORT(0x034d6bd8, (&forwardTailExact<0x034d6bccu, void, void*>));
BOTW_EXPORT(0x034de548, (&forwardTail<0x034dd420u>));
BOTW_EXPORT(0x034e6378, (&forwardConstArgs<0x034e589cu, u32, 0xffffffffu, 1u, 0u, 0u>));
BOTW_EXPORT(0x034edfa0, (&forwardOffsetExact<0x037e5f50u, 160, u32>));
BOTW_EXPORT(0x034ef728, (&forwardOffsetExact<0x037e6208u, 12, u32>));
BOTW_EXPORT(0x034effb0, (&forwardMemberExact<0x03626ff0u, 0, void>));
BOTW_EXPORT(0x034f1c28, (&forwardOffsetExact<0x03629570u, 212, void>));
BOTW_EXPORT(0x034f1cb8, (&forwardOffsetExact<0x038e7c0cu, 384, u32>));
BOTW_EXPORT(0x034f1cc0, (&forwardTailExact<0x034f078cu, void, void*, u32, u32>));
BOTW_EXPORT(0x034f2710, (&forwardOffset<0x034f35d8u, -16>));
BOTW_EXPORT(0x034f41e8, (&forwardOffset<0x034f93f4u, -16>));
BOTW_EXPORT(0x034f41f0, (&forwardOffset<0x034f9480u, -16>));
BOTW_EXPORT(0x034fbb8c, (&forwardTailExact<0x034fbab4u, void, void*>));
BOTW_EXPORT(0x034fc098, (&forwardMemberIfNonNullExact<0x034f1c30u, 20, 0u, u32>));
BOTW_EXPORT(0x034fc0b0, (&forwardMemberIfNonNullExact<0x034f1c6cu, 20, 0u, u32>));
BOTW_EXPORT(0x034fc838, (&forwardOffset<0x034fc944u, -16>));
BOTW_EXPORT(0x034fc840, (&forwardOffset<0x034fc9d0u, -16>));
BOTW_EXPORT(0x034fd0a4, (&forwardTail<0x034fd098u>));
BOTW_EXPORT(0x0354f3b0, (&forwardOffset<0x0354fd5cu, -12>));
BOTW_EXPORT(0x0354f3b8, (&forwardOffset<0x0354fe8cu, -12>));
BOTW_EXPORT(0x0354f430, (&forwardOffset<0x0354f3c0u, -12>));
BOTW_EXPORT(0x0354f438, (&forwardOffset<0x0354ff0cu, -12>));
BOTW_EXPORT(0x035503fc, (&forwardOffset<0x0354f038u, 12>));
BOTW_EXPORT(0x035504a0, (&forwardTail<0x0354fa94u, void, u32, u32, u32, u32>));
BOTW_EXPORT(0x035504c4, (&forwardOffset<0x035514dcu, -12>));
BOTW_EXPORT(0x0355067c, (&forwardOffset<0x035504ccu, -12>));
BOTW_EXPORT(0x035507b4, (&forwardOffset<0x03550754u, -12>));
BOTW_EXPORT(0x03550b90, (&forwardOffset<0x035507bcu, -12, void, u32, u32, u32, u32>));
BOTW_EXPORT(0x03551928, (&forwardOffset<0x0354f038u, 12>));
BOTW_EXPORT(0x035519d0, (&forwardOffset<0x03548860u, 12, void, u32, u32, u32, u32>));
BOTW_EXPORT(0x035519f8, (&forwardOffset<0x03551e80u, -12>));
BOTW_EXPORT(0x03551a00, (&forwardOffset<0x03551fdcu, -12>));
BOTW_EXPORT(0x03551c54, (&forwardOffset<0x03551be8u, -12>));
BOTW_EXPORT(0x035520f4, (&forwardOffset<0x0354f038u, 12>));
BOTW_EXPORT(0x035523d8, (&forwardOffset<0x03552348u, -4>));
BOTW_EXPORT(0x03552a20, (&forwardOffset<0x03552a00u, -4>));
BOTW_EXPORT(0x03552df4, (&forwardOffset<0x03552c64u, -4, void, u32, u32, u32, u32>));
BOTW_EXPORT(0x03556d9c, (&forwardTailExact<0x03556b44u, u32, void*>));
BOTW_EXPORT(0x03557dac, (&forwardOffset<0x035583a4u, -12>));
BOTW_EXPORT(0x03557f18, (&forwardOffset<0x03557ed0u, -12, void, u32, u32, u32, u32>));
BOTW_EXPORT(0x035580e8, (&forwardOffset<0x03557f20u, -12, void, u32, u32, u32, u32>));
BOTW_EXPORT(0x035586a0, (&forwardOffset<0x0354f038u, 12>));
BOTW_EXPORT(0x03558748, (&forwardTail<0x035582a0u>));
BOTW_EXPORT(0x0355b348, (&forwardOffset<0x037965c0u, -240>));
BOTW_EXPORT(0x0355b350, (&forwardOffset<0x0379851cu, -236>));
BOTW_EXPORT(0x0355b740, (&forwardTail<0x037988c4u, u32>));
BOTW_EXPORT(0x0355b754, (&forwardTail<0x0379c1c4u, u32>));
BOTW_EXPORT(0x0355ef3c, (&forwardTailExact<0x0355ed58u, void, void*>));
BOTW_EXPORT(0x0356cee8, (&forwardConstArg1<0x0356ce4cu, 0xffffffffu, void, u32, u32, u32, u32>));
BOTW_EXPORT(0x03572cd4, (&forwardMemberExact<0x03584ec8u, 80, void, u32>));
BOTW_EXPORT(0x03572cdc, (&forwardMemberExact<0x03584ff4u, 80, void, u32>));
BOTW_EXPORT(0x03572ce4, (&forwardMemberExact<0x03585008u, 80, void, u32, u32>));
BOTW_EXPORT(0x03572cec, (&forwardMemberExact<0x03585180u, 80, void, u32>));
BOTW_EXPORT(0x03572cf4, (&forwardMemberExact<0x03585194u, 80, void, u32>));
BOTW_EXPORT(0x03572cfc, (&forwardMemberExact<0x035853e4u, 80, void, u32>));
BOTW_EXPORT(0x03572d04, (&forwardMemberExact<0x035853f8u, 80, void, u32>));
BOTW_EXPORT(0x03572d0c, (&forwardMemberExact<0x0358552cu, 80, void, u32>));
BOTW_EXPORT(0x03572d14, (&forwardMemberExact<0x03585660u, 80, void, u32>));
BOTW_EXPORT(0x03572d1c, (&forwardMemberExact<0x03585794u, 80, void, u32>));
BOTW_EXPORT(0x03572d24, (&forwardMemberExact<0x035857fcu, 80, void, u32>));
BOTW_EXPORT(0x03572d2c, (&forwardMemberExact<0x0358580cu, 80, void, u32>));
BOTW_EXPORT(0x03573b88, (&forwardOffsetExact<0x035976c8u, 1272, u32>));
BOTW_EXPORT(0x0357688c, (&forwardTailExact<0x03576758u, void, void*, u32>));
BOTW_EXPORT(0x0358132c, (&forwardTailExact<0x0358120cu, u32, void*, u32>));
BOTW_EXPORT(0x0358287c, (&forwardTail<0x03582688u, u32>));
BOTW_EXPORT(0x03588d64, (&forwardTail<0x03588b18u>));
BOTW_EXPORT(0x03589f68, (&forwardMemberIfNonNull<0x03595bd0u, 40>));
BOTW_EXPORT(0x03591d0c, (&forwardOffset<0x03591ce8u, -32>));
BOTW_EXPORT(0x0359278c, (&forwardTail<0x03592658u>));
BOTW_EXPORT(0x035928dc, (&forwardOffset<0x03594ab0u, -16>));
BOTW_EXPORT(0x035928ec, (&forwardOffset<0x03594be8u, -4>));
BOTW_EXPORT(0x035957ec, (&forwardTailExact<0x035957a0u, void, void*>));
BOTW_EXPORT(0x03595f0c, (&forwardOffset<0x037965c0u, -240>));
BOTW_EXPORT(0x03595f14, (&forwardOffset<0x0379851cu, -236>));
BOTW_EXPORT(0x035965ac, (&forwardTail<0x037988c4u, u32>));
BOTW_EXPORT(0x035965c0, (&forwardTail<0x0379c1c4u, u32>));
BOTW_EXPORT(0x03596c88, (&forwardOffset<0x037965c0u, -240>));
BOTW_EXPORT(0x03596da4, (&forwardTail<0x037988c4u, u32>));
BOTW_EXPORT(0x03596db8, (&forwardTail<0x0379c1c4u, u32>));
BOTW_EXPORT(0x035a3510, (&forwardOffsetExact<0x03a836f0u, 104, void>));
BOTW_EXPORT(0x035ad304, (&forwardOffsetExact<0x035ad214u, 1104, u32, u32>));
BOTW_EXPORT(0x035ad960, (&forwardTailExact<0x02523e94u, void, void*, u32, u32>));
BOTW_EXPORT(0x035bc808, (&forwardTailExact<0x02523e94u, void, void*, u32, u32>));
BOTW_EXPORT(0x035c909c, (&forwardGlobalExact<0x036f4220u, 0x1047bf14u, void, u32>));
BOTW_EXPORT(0x035d3854, (&forwardConstArg1Exact<0x035d3758u, 0x00000001u, u32>));
BOTW_EXPORT(0x035d3b70, (&forwardConstArg1Exact<0x035d3758u, 0x00000002u, u32>));
BOTW_EXPORT(0x035d462c, (&forwardOffset<0x035d5688u, -544>));
BOTW_EXPORT(0x035d4634, (&forwardOffset<0x035d55fcu, -544>));
BOTW_EXPORT(0x035d463c, (&forwardOffset<0x035d5784u, -544>));
BOTW_EXPORT(0x035d4644, (&forwardOffset<0x035d5788u, -544>));
BOTW_EXPORT(0x035d46b0, (&forwardOffset<0x035d464cu, -544>));
BOTW_EXPORT(0x035d6320, (&forwardMemberExact<0x0396ce3cu, 16, u32>));
BOTW_EXPORT(0x035d6b84, (&forwardMemberExact<0x035d6b18u, 0, u32>));
BOTW_EXPORT(0x035d76bc, (&forwardTailExact<0x038697acu, u32, void*, u32>));
BOTW_EXPORT(0x035ddd9c, (&forwardOffset<0x035de398u, -544>));
BOTW_EXPORT(0x035ddda4, (&forwardOffset<0x035ddcc4u, -544>));
BOTW_EXPORT(0x035dddac, (&forwardOffset<0x035de494u, -544>));
BOTW_EXPORT(0x035dddb4, (&forwardOffset<0x035de498u, -544>));
BOTW_EXPORT(0x035de240, (&forwardOffset<0x035dddbcu, -544>));
BOTW_EXPORT(0x035de248, (&forwardOffset<0x035de624u, -544>));
BOTW_EXPORT(0x035deaa0, (&forwardOffset<0x035e0128u, -544>));
BOTW_EXPORT(0x035deaa8, (&forwardOffset<0x035de924u, -544>));
BOTW_EXPORT(0x035deab0, (&forwardOffset<0x035e0224u, -544>));
BOTW_EXPORT(0x035deab8, (&forwardOffset<0x035e0228u, -544>));
BOTW_EXPORT(0x035dfce8, (&forwardOffset<0x035deac0u, -544>));
BOTW_EXPORT(0x035e1850, (&forwardOffset<0x035e574cu, -544>));
BOTW_EXPORT(0x035e1858, (&forwardOffset<0x035e56c0u, -544>));
BOTW_EXPORT(0x035e1860, (&forwardOffset<0x035e5848u, -544>));
BOTW_EXPORT(0x035e1868, (&forwardOffset<0x035e584cu, -544>));
BOTW_EXPORT(0x035e54a4, (&forwardOffset<0x035e1870u, -544>));
BOTW_EXPORT(0x035e6674, (&forwardOffset<0x035e7a28u, -544>));
BOTW_EXPORT(0x035e667c, (&forwardOffset<0x035e799cu, -544>));
BOTW_EXPORT(0x035e6684, (&forwardOffset<0x035e7b24u, -544>));
BOTW_EXPORT(0x035e668c, (&forwardOffset<0x035e7b28u, -544>));
BOTW_EXPORT(0x035e71d0, (&forwardOffset<0x035e68a8u, -544>));
BOTW_EXPORT(0x035e7ff0, (&forwardOffset<0x035e8aa4u, -544>));
BOTW_EXPORT(0x035e7ff8, (&forwardOffset<0x035e8a18u, -544>));
BOTW_EXPORT(0x035e8000, (&forwardOffset<0x035e8ba0u, -544>));
BOTW_EXPORT(0x035e8008, (&forwardOffset<0x035e8ba4u, -544>));
BOTW_EXPORT(0x035e88ec, (&forwardOffset<0x035e8220u, -544>));
BOTW_EXPORT(0x035e8f9c, (&forwardOffset<0x035e9950u, -544>));
BOTW_EXPORT(0x035e8fa4, (&forwardOffset<0x035e9878u, -544>));
BOTW_EXPORT(0x035e8fac, (&forwardOffset<0x035e9a4cu, -544>));
BOTW_EXPORT(0x035e8fb4, (&forwardOffset<0x035e9a50u, -544>));
BOTW_EXPORT(0x035e96f0, (&forwardOffset<0x035e8fbcu, -544>));
BOTW_EXPORT(0x035e9f10, (&forwardOffset<0x035eafacu, -544>));
BOTW_EXPORT(0x035e9f18, (&forwardOffset<0x035eaf20u, -544>));
BOTW_EXPORT(0x035e9f20, (&forwardOffset<0x035eb0a8u, -544>));
BOTW_EXPORT(0x035e9f28, (&forwardOffset<0x035eb0acu, -544>));
BOTW_EXPORT(0x035eabc0, (&forwardOffset<0x035ea4ecu, -544>));
BOTW_EXPORT(0x035ec7c4, (&forwardOffset<0x035eca4cu, -164>));
BOTW_EXPORT(0x035ec7dc, (&forwardOffset<0x035ecc20u, -4>));
BOTW_EXPORT(0x035ec7e4, (&forwardOffset<0x035ecc28u, -4>));
BOTW_EXPORT(0x035ec7ec, (&forwardOffset<0x035ecc80u, -4>));
BOTW_EXPORT(0x035ecc20, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x035ed608, (&forwardOffset<0x035ed7a8u, -164>));
BOTW_EXPORT(0x035ed610, (&forwardOffset<0x035ed7b0u, -4>));
BOTW_EXPORT(0x035ed618, (&forwardOffset<0x035ed944u, -4>));
BOTW_EXPORT(0x035ed628, (&forwardOffset<0x035ed984u, -4>));
BOTW_EXPORT(0x035ed630, (&forwardOffset<0x035ed9dcu, -4>));
BOTW_EXPORT(0x035ed97c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x035ee930, (&forwardOffset<0x035ef04cu, -164>));
BOTW_EXPORT(0x035ee938, (&forwardOffset<0x035ef054u, -4>));
BOTW_EXPORT(0x035ee940, (&forwardOffset<0x035ef1e8u, -4>));
BOTW_EXPORT(0x035ee948, (&forwardOffset<0x035ef220u, -4>));
BOTW_EXPORT(0x035ee958, (&forwardOffset<0x035ef280u, -4>));
BOTW_EXPORT(0x035ef220, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x035efdbc, (&forwardOffset<0x035f18a4u, -164>));
BOTW_EXPORT(0x035efdc4, (&forwardOffset<0x035f18acu, -4>));
BOTW_EXPORT(0x035efdcc, (&forwardOffset<0x035f1a40u, -4>));
BOTW_EXPORT(0x035efdd4, (&forwardOffset<0x035f1a78u, -4>));
BOTW_EXPORT(0x035efddc, (&forwardOffset<0x035f1a80u, -4>));
BOTW_EXPORT(0x035efde4, (&forwardOffset<0x035f1ad8u, -4>));
BOTW_EXPORT(0x035f1a78, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x035f27a8, (&forwardOffset<0x035f2fccu, -164>));
BOTW_EXPORT(0x035f27b0, (&forwardOffset<0x035f2fd4u, -4>));
BOTW_EXPORT(0x035f27b8, (&forwardOffset<0x035f3168u, -4>));
BOTW_EXPORT(0x035f27c0, (&forwardOffset<0x035f31a0u, -4>));
BOTW_EXPORT(0x035f27c8, (&forwardOffset<0x035f31a8u, -4>));
BOTW_EXPORT(0x035f2e58, (&forwardGlobal<0x037dd394u, 0x1047c390u>));
BOTW_EXPORT(0x035f31a0, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x035f3b7c, (&forwardOffset<0x035f5cc4u, -164>));
BOTW_EXPORT(0x035f3b84, (&forwardOffset<0x035f5cccu, -4>));
BOTW_EXPORT(0x035f3b8c, (&forwardOffset<0x035f5e60u, -4>));
BOTW_EXPORT(0x035f3b94, (&forwardOffset<0x035f5e98u, -4>));
BOTW_EXPORT(0x035f3b9c, (&forwardOffset<0x035f5ea0u, -4>));
BOTW_EXPORT(0x035f3d34, (&forwardTail<0x036066ecu>));
BOTW_EXPORT(0x035f5168, (&forwardTail<0x03607a30u>));
BOTW_EXPORT(0x035f5e98, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x035f6cbc, (&forwardOffset<0x035f6ed8u, -164>));
BOTW_EXPORT(0x035f6cc4, (&forwardOffset<0x035f6ee0u, -4>));
BOTW_EXPORT(0x035f6ccc, (&forwardOffset<0x035f7074u, -4>));
BOTW_EXPORT(0x035f6cd4, (&forwardOffset<0x035f70acu, -4>));
BOTW_EXPORT(0x035f6cdc, (&forwardOffset<0x035f70b4u, -4>));
BOTW_EXPORT(0x035f6ce4, (&forwardOffset<0x035f710cu, -4>));
BOTW_EXPORT(0x035f70ac, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x035f998c, (&forwardOffset<0x035fa0c4u, -164>));
BOTW_EXPORT(0x035f9994, (&forwardOffset<0x035fa0ccu, -4>));
BOTW_EXPORT(0x035f999c, (&forwardOffset<0x035fa260u, -4>));
BOTW_EXPORT(0x035f99a4, (&forwardOffset<0x035fa298u, -4>));
BOTW_EXPORT(0x035f99ac, (&forwardOffset<0x035fa2a0u, -4>));
BOTW_EXPORT(0x035fa298, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x035facf4, (&forwardOffset<0x035fc314u, -164>));
BOTW_EXPORT(0x035facfc, (&forwardOffset<0x035fc31cu, -4>));
BOTW_EXPORT(0x035fad0c, (&forwardOffset<0x035fc4e8u, -4>));
BOTW_EXPORT(0x035fad14, (&forwardOffset<0x035fc4f0u, -4>));
BOTW_EXPORT(0x035fad1c, (&forwardOffset<0x035fc548u, -4>));
BOTW_EXPORT(0x035fbe64, (&forwardTail<0x03603e80u, u32>));
BOTW_EXPORT(0x035fc4e8, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x03601278, (&forwardOffset<0x03601b04u, -164>));
BOTW_EXPORT(0x03601280, (&forwardOffset<0x03601b0cu, -4>));
BOTW_EXPORT(0x03601290, (&forwardOffset<0x03601cd8u, -4>));
BOTW_EXPORT(0x03601298, (&forwardOffset<0x03601ce0u, -4>));
BOTW_EXPORT(0x036012a0, (&forwardOffset<0x03601d38u, -4>));
BOTW_EXPORT(0x03601a50, (&forwardTail<0x03607a30u>));
BOTW_EXPORT(0x03601cd8, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x036026c0, (&forwardOffset<0x03603250u, -44>));
BOTW_EXPORT(0x036026c8, (&forwardOffset<0x03603340u, -44>));
BOTW_EXPORT(0x03602a90, (&forwardMemberExact<0x03605cf0u, 156, u32, u32>));
BOTW_EXPORT(0x03603ab8, (&forwardOffset<0x03604788u, -4>));
BOTW_EXPORT(0x03603ac0, (&forwardOffset<0x036047c8u, -4>));
BOTW_EXPORT(0x03603ac8, (&forwardOffset<0x036047d8u, -4>));
BOTW_EXPORT(0x03603ad8, (&forwardOffset<0x03604800u, -4>));
BOTW_EXPORT(0x03603ae0, (&forwardOffset<0x03604818u, -4>));
BOTW_EXPORT(0x03603ae8, (&forwardOffset<0x03604830u, -4>));
BOTW_EXPORT(0x03603af0, (&forwardOffset<0x036049c4u, -4>));
BOTW_EXPORT(0x03603b00, (&forwardOffset<0x03604a04u, -4>));
BOTW_EXPORT(0x03603b08, (&forwardOffset<0x03604a5cu, -4>));
BOTW_EXPORT(0x036047c8, (&forwardMemberIfNonNull<0x03ba0058u, 8>));
BOTW_EXPORT(0x036049fc, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x03605640, (&forwardOffset<0x03608424u, -44>));
BOTW_EXPORT(0x03605648, (&forwardOffset<0x03608514u, -44>));
BOTW_EXPORT(0x0360586c, (&forwardOffset<0x03608530u, -164>));
BOTW_EXPORT(0x03605874, (&forwardOffset<0x03608538u, -4>));
BOTW_EXPORT(0x0360587c, (&forwardOffset<0x036086ccu, -4>));
BOTW_EXPORT(0x03605884, (&forwardOffset<0x03608704u, -4>));
BOTW_EXPORT(0x0360588c, (&forwardOffset<0x0360870cu, -4>));
BOTW_EXPORT(0x03605894, (&forwardOffset<0x03608764u, -4>));
BOTW_EXPORT(0x03607658, (&forwardTail<0x03607560u>));
BOTW_EXPORT(0x036076e4, (&forwardTail<0x0360765cu>));
BOTW_EXPORT(0x03607770, (&forwardTail<0x036076e8u>));
BOTW_EXPORT(0x036077fc, (&forwardTail<0x03607774u>));
BOTW_EXPORT(0x03607888, (&forwardTail<0x03607800u>));
BOTW_EXPORT(0x03607914, (&forwardTail<0x0360788cu>));
BOTW_EXPORT(0x036079a0, (&forwardTail<0x03607918u>));
BOTW_EXPORT(0x03607a2c, (&forwardTail<0x036079a4u>));
BOTW_EXPORT(0x03607a30, (&forwardTailExact<0x03a409d4u, void, void*, u32>));
BOTW_EXPORT(0x03608704, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x036098f4, (&forwardOffset<0x0360be88u, -164>));
BOTW_EXPORT(0x036098fc, (&forwardOffset<0x0360be90u, -4>));
BOTW_EXPORT(0x03609904, (&forwardOffset<0x0360c024u, -4>));
BOTW_EXPORT(0x0360990c, (&forwardOffset<0x0360c05cu, -4>));
BOTW_EXPORT(0x03609914, (&forwardOffset<0x0360c064u, -4>));
BOTW_EXPORT(0x0360991c, (&forwardOffset<0x0360c0bcu, -4>));
BOTW_EXPORT(0x0360b530, (&forwardTail<0x03607a30u>));
BOTW_EXPORT(0x0360c05c, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x0360f90c, (&forwardGlobal<0x03600030u, 0x1047b054u>));
BOTW_EXPORT(0x0360f918, (&forwardGlobal<0x0360003cu, 0x1047b054u, f32>));
BOTW_EXPORT(0x0360fef0, (&forwardOffset<0x0361586cu, -164>));
BOTW_EXPORT(0x0360fef8, (&forwardOffset<0x03615874u, -4>));
BOTW_EXPORT(0x0360ff00, (&forwardOffset<0x03615a08u, -4>));
BOTW_EXPORT(0x0360ff08, (&forwardOffset<0x03615a40u, -4>));
BOTW_EXPORT(0x0360ff10, (&forwardOffset<0x03615a48u, -4>));
BOTW_EXPORT(0x0360ff18, (&forwardOffset<0x03615aa0u, -4>));
BOTW_EXPORT(0x03611c30, (&forwardTail<0x03603e80u, u32>));
BOTW_EXPORT(0x03614c6c, (&forwardTail<0x03607a30u>));
BOTW_EXPORT(0x03615a40, (&forwardMember<0x03ba0058u, 8>));
BOTW_EXPORT(0x0361fc08, (&forwardTailExact<0x0361f8ecu, u32, void*>));
BOTW_EXPORT(0x0361fdd8, (&forwardConstArg2Exact<0x0361faa0u, 0x00000001u, void>));
BOTW_EXPORT(0x0361fde0, (&forwardConstArg2Exact<0x0361fcc0u, 0x00000001u, void>));
BOTW_EXPORT(0x036243c0, (&forwardTail<0x03624108u, u32, u32, u32>));
BOTW_EXPORT(0x03625220, (&forwardTail7Ret<0x03624facu>));
BOTW_EXPORT(0x03625224, (&forwardTailExact<0x030a7dccu, u32, void*>));
BOTW_EXPORT(0x03625228, (&forwardTailExact<0x030a7e80u, u32, void*, u32>));
BOTW_EXPORT(0x03628168, (&forwardConstArg2Exact<0x0362810cu, 0x00000000u, void>));
BOTW_EXPORT(0x036282e4, (&forwardConstArg2Exact<0x0362810cu, 0x00000001u, void>));
BOTW_EXPORT(0x03630f38, (&forwardTailExact<0x03630e94u, void, void*>));
BOTW_EXPORT(0x036322e4, (&forwardOffset<0x03632298u, -16>));
BOTW_EXPORT(0x03632474, (&forwardOffset<0x036322ecu, -16>));
BOTW_EXPORT(0x03632488, (&forwardOffset<0x0363247cu, -16>));
BOTW_EXPORT(0x03635dac, (&forwardOffsetExact<0x03630f3cu, 1864, void, u32>));
BOTW_EXPORT(0x03635db4, (&forwardOffsetExact<0x0363108cu, 1864, void, u32>));
BOTW_EXPORT(0x0369f530, (&forwardOffset<0x036f5480u, 20>));
BOTW_EXPORT(0x0369ff44, (&forwardConstArg0<0x036f22bcu, 0x10305a08u, u32>));
BOTW_EXPORT(0x0369ff50, (&forwardConstArg0<0x036f5448u, 0x10305a08u>));
BOTW_EXPORT(0x0369ff5c, (&forwardConstArg0<0x036f226cu, 0x10305a08u, u32>));
BOTW_EXPORT(0x0369ff68, (&forwardConstArg0<0x036f5464u, 0x10305a08u>));
BOTW_EXPORT(0x036a05c0, (&forwardConstArg0<0x036f22bcu, 0x10305a10u, u32>));
BOTW_EXPORT(0x036a05cc, (&forwardConstArg0<0x036f5448u, 0x10305a10u>));
BOTW_EXPORT(0x036a05d8, (&forwardConstArg0<0x036f226cu, 0x10305a10u, u32>));
BOTW_EXPORT(0x036a05e4, (&forwardConstArg0<0x036f5464u, 0x10305a10u>));
BOTW_EXPORT(0x036a0658, (&forwardOffset<0x036f5480u, 20>));
BOTW_EXPORT(0x036a7f70, (&forwardOffset<0x03994fc8u, -120>));
BOTW_EXPORT(0x036af5bc, (&forwardTailExact<0x036af4a4u, u32, void*, u32>));
BOTW_EXPORT(0x036bb390, (&forwardTail<0x036bb0f8u>));
BOTW_EXPORT(0x036bb534, (&forwardTail<0x036bb394u>));
BOTW_EXPORT(0x036bcb30, (&forwardConstArg2<0x03a4fe90u, 0x00000000u>));
BOTW_EXPORT(0x036bddd4, (&forwardTail<0x03a51e78u>));
BOTW_EXPORT(0x036c6840, (&forwardTailExact<0x036c669cu, void, void*, u32>));
BOTW_EXPORT(0x036ceef4, (&forwardWithSixthArg<0x03a83f6cu, 1u>));
BOTW_EXPORT(0x036ceefc, (&forwardWithSixthArg<0x03a83f6cu, 1u>));
BOTW_EXPORT(0x036d66a8, (&forwardTailExact<0x036d65b8u, void, void*>));
BOTW_EXPORT(0x036f3450, (&forwardMemberExact<0x03942b78u, 696, void, u32, u32>));
BOTW_EXPORT(0x036f3458, (&forwardMemberExact<0x03942c34u, 696, void, u32>));
BOTW_EXPORT(0x036f347c, (&forwardMemberIfNonNullExact<0x03942d98u, 696, 0u, void, u32>));
BOTW_EXPORT(0x036f3768, (&forwardMember<0x0394338cu, 696>));
BOTW_EXPORT(0x036f3bfc, (&forwardMemberExact<0x036e87a8u, 704, u32>));
BOTW_EXPORT(0x036f3cbc, (&forwardMemberExact<0x03942e04u, 696, void, u32>));
BOTW_EXPORT(0x036faa90, (&forwardMemberExact<0x036d66a8u, 708, void>));
BOTW_EXPORT(0x036fd9d4, (&forwardMemberExact<0x03912ae8u, 28, void>));
BOTW_EXPORT(0x036fd9dc, (&forwardMemberExact<0x03913368u, 28, void>));
BOTW_EXPORT(0x036fd9e4, (&forwardMember<0x03914c90u, 28>));
BOTW_EXPORT(0x036ff684, (&forwardMemberExact<0x035ad164u, 24, u32, u32, f32>));
BOTW_EXPORT(0x036ffb40, (&forwardMemberExact<0x035ad30cu, 24, u32, u32, f32, f32>));
BOTW_EXPORT(0x03700a30, (&forwardMemberExact<0x035ad1d4u, 24, u32>));
BOTW_EXPORT(0x0370dcf8,
            (&forwardTailExact<0x0370dbdcu, void, void*, u32, u32, u32, u32, f32, f32>));
BOTW_EXPORT(0x0370ea10, (&forwardConstArg1Only<0x0370e85cu, 0x10549fecu>));
BOTW_EXPORT(0x03716e34, (&forwardMemberExact<0x0385e8b4u, 0, void, u32, f32>));
BOTW_EXPORT(0x03717304, (&forwardOffset<0x037179c0u, -4>));
BOTW_EXPORT(0x03719f90, (&forwardOffset<0x0371b364u, -544>));
BOTW_EXPORT(0x03719f98, (&forwardOffset<0x0371b2b8u, -544>));
BOTW_EXPORT(0x03719fa0, (&forwardOffset<0x0371b460u, -544>));
BOTW_EXPORT(0x0371a224, (&forwardOffset<0x03719fb0u, -544>));
BOTW_EXPORT(0x0371a2dc, (&forwardOffset<0x0371a22cu, -544>));
BOTW_EXPORT(0x0371bdc8, (&forwardOffsetExact<0x03721254u, -16, void, u32>));
BOTW_EXPORT(0x0371bdd0, (&forwardOffsetExact<0x03721344u, -16, void, u32>));
BOTW_EXPORT(0x0371bdd8, (&forwardOffsetExact<0x03721458u, -16, void, u32>));
BOTW_EXPORT(0x0371bde0, (&forwardOffsetExact<0x0372154cu, -16, void, u32>));
BOTW_EXPORT(0x0371bde8, (&forwardOffsetExact<0x037215f8u, -16, void, u32>));
BOTW_EXPORT(0x0371bdf0, (&forwardOffsetExact<0x037216a4u, -16, void, u32>));
BOTW_EXPORT(0x0371bdf8, (&forwardOffsetExact<0x03721750u, -16, void, u32>));
BOTW_EXPORT(0x0371be00, (&forwardOffsetExact<0x03721850u, -16, void, u32>));
BOTW_EXPORT(0x0371be08, (&forwardOffsetExact<0x03721950u, -16, void, u32>));
BOTW_EXPORT(0x0371be10, (&forwardOffsetExact<0x037219fcu, -16, void, u32>));
BOTW_EXPORT(0x0371be18, (&forwardOffsetExact<0x03721aa8u, -16, void, u32>));
BOTW_EXPORT(0x0371be20, (&forwardOffsetExact<0x03721b54u, -16, void, u32>));
BOTW_EXPORT(0x0371be28, (&forwardOffsetExact<0x03721c84u, -16, void, u32>));
BOTW_EXPORT(0x0371be30, (&forwardOffsetExact<0x03721d78u, -16, void, u32>));
BOTW_EXPORT(0x0371be38, (&forwardOffsetExact<0x03721e24u, -16, void, u32>));
BOTW_EXPORT(0x0371be40, (&forwardOffsetExact<0x03721ed0u, -16, void, u32>));
BOTW_EXPORT(0x0371be48, (&forwardOffsetExact<0x03722024u, -16, void, u32>));
BOTW_EXPORT(0x0371be50, (&forwardOffsetExact<0x03722118u, -16, void, u32>));
BOTW_EXPORT(0x0371be58, (&forwardOffsetExact<0x0372220cu, -16, void, u32>));
BOTW_EXPORT(0x0371be60, (&forwardOffsetExact<0x03722300u, -16, void, u32>));
BOTW_EXPORT(0x0371be68, (&forwardOffsetExact<0x037223f4u, -16, void, u32>));
BOTW_EXPORT(0x0371be70, (&forwardOffsetExact<0x037224e8u, -16, void, u32>));
BOTW_EXPORT(0x0371be78, (&forwardOffsetExact<0x03722594u, -16, void, u32>));
BOTW_EXPORT(0x0371be80, (&forwardOffsetExact<0x03722688u, -16, void, u32>));
BOTW_EXPORT(0x0371be88, (&forwardOffsetExact<0x03722734u, -16, void, u32>));
BOTW_EXPORT(0x0371be90, (&forwardOffsetExact<0x037227e0u, -16, void, u32>));
BOTW_EXPORT(0x0371be98, (&forwardOffsetExact<0x0372288cu, -16, void, u32>));
BOTW_EXPORT(0x0371bea0, (&forwardOffsetExact<0x037229acu, -16, void, u32>));
BOTW_EXPORT(0x03743d7c, (&forwardOffsetExact<0x03626ff0u, 292, void>));
BOTW_EXPORT(0x03743d84, (&forwardOffsetExact<0x03626f68u, 292, void>));
BOTW_EXPORT(0x03743d8c, (&forwardOffsetExact<0x03627088u, 292, u32>));
BOTW_EXPORT(0x0374468c, (&forwardOffset<0x03771798u, -544>));
BOTW_EXPORT(0x03744694, (&forwardOffset<0x0377170cu, -544>));
BOTW_EXPORT(0x0374469c, (&forwardOffset<0x03771894u, -544>));
BOTW_EXPORT(0x037446a4, (&forwardOffset<0x03771898u, -544>));
BOTW_EXPORT(0x037716d4, (&forwardOffset<0x0376cf98u, -544>));
BOTW_EXPORT(0x037716dc, (&forwardOffset<0x03771cd0u, -544>));
BOTW_EXPORT(0x037716e4, (&forwardOffset<0x03771d8cu, -544>));
BOTW_EXPORT(0x037716ec, (&forwardOffset<0x03771cd4u, -544>));
BOTW_EXPORT(0x037716f8, (&forwardOffset<0x037716f4u, -544>));
BOTW_EXPORT(0x03771700, (&forwardTail<0x0376cf98u>));
BOTW_EXPORT(0x03771704, (&forwardOffset<0x03771700u, -544>));
BOTW_EXPORT(0x03772530, (&forwardOffset<0x037751d8u, -544>));
BOTW_EXPORT(0x03772538, (&forwardOffset<0x037724a4u, -544>));
BOTW_EXPORT(0x03772584, (&forwardOffset<0x03772540u, -544>));
BOTW_EXPORT(0x037748b8, (&forwardOffset<0x037743bcu, -544>));
BOTW_EXPORT(0x03774d34, (&forwardOffset<0x03774c04u, -544>));
BOTW_EXPORT(0x03775ec4, (&forwardOffset<0x03776e9cu, -544>));
BOTW_EXPORT(0x03775ecc, (&forwardOffset<0x03775e38u, -544>));
BOTW_EXPORT(0x03775ed4, (&forwardOffset<0x03776f98u, -544>));
BOTW_EXPORT(0x03775edc, (&forwardOffset<0x03776f9cu, -544>));
BOTW_EXPORT(0x03776a1c, (&forwardOffset<0x03775f04u, -544>));
BOTW_EXPORT(0x03777654, (&forwardOffset<0x03779dccu, -544>));
BOTW_EXPORT(0x0377765c, (&forwardOffset<0x03777434u, -544>));
BOTW_EXPORT(0x03777664, (&forwardOffset<0x03779ec8u, -544>));
BOTW_EXPORT(0x0377766c, (&forwardOffset<0x03779eccu, -544>));
BOTW_EXPORT(0x03779110, (&forwardOffset<0x03777674u, -544>));
BOTW_EXPORT(0x03779118, (&forwardOffset<0x0377a76cu, -544>));
BOTW_EXPORT(0x03779168, (&forwardOffset<0x03779120u, -544>));
BOTW_EXPORT(0x0377afb0, (&forwardOffset<0x0377e72cu, -544>));
BOTW_EXPORT(0x0377afb8, (&forwardOffset<0x0377add8u, -544>));
BOTW_EXPORT(0x0377afc0, (&forwardOffset<0x0377e828u, -544>));
BOTW_EXPORT(0x0377afc8, (&forwardOffset<0x0377e82cu, -544>));
BOTW_EXPORT(0x0377d4b4, (&forwardOffset<0x0377c9b8u, -544>));
BOTW_EXPORT(0x0377f19c, (&forwardOffset<0x0377f2c0u, -544>));
BOTW_EXPORT(0x0377f1a4, (&forwardOffset<0x0377f228u, -544>));
BOTW_EXPORT(0x0377f1ac, (&forwardOffset<0x0377f3bcu, -544>));
BOTW_EXPORT(0x0377f1b4, (&forwardOffset<0x0377f3c0u, -544>));
BOTW_EXPORT(0x0377f220, (&forwardOffset<0x0377f1bcu, -544>));
BOTW_EXPORT(0x0377fb6c, (&forwardOffset<0x0377f404u, -4>));
BOTW_EXPORT(0x0377fbec, (&forwardOffset<0x0377fb74u, -4>));
BOTW_EXPORT(0x03780020, (&forwardOffset<0x0377fca0u, -4, void, u32, u32, u32, u32>));
BOTW_EXPORT(0x03780b7c, (&forwardOffset<0x037805d8u, -4, void, u32, u32, u32, u32>));
BOTW_EXPORT(0x03780e5c, (&forwardOffset<0x03780bb0u, -4, void, u32, u32, u32, u32>));
BOTW_EXPORT(0x03788f10, (&forwardOffset<0x030bb7f0u, 4>));
BOTW_EXPORT(0x03788f18, (&forwardOffset<0x030bb7f8u, 4>));
BOTW_EXPORT(0x0378f904, (&forwardMember<0x03948cb8u, 264, u32>));
BOTW_EXPORT(0x0378f90c, (&forwardMemberExact<0x03948ed8u, 264, u32, u32>));
BOTW_EXPORT(0x0378f914, (&forwardMemberExact<0x038913dcu, 268, u32, u32>));
BOTW_EXPORT(0x0378f91c, (&forwardMemberExact<0x0389149cu, 268, void, u32>));
BOTW_EXPORT(0x0378fc90, (&forwardMemberExact<0x03949094u, 264, void>));
BOTW_EXPORT(0x0378fc98, (&forwardMemberExact<0x039490e0u, 264, void>));
BOTW_EXPORT(0x0378fca0, (&forwardMemberExact<0x0394931cu, 264, void>));
BOTW_EXPORT(0x0378fce0, (&forwardMemberExact<0x03949368u, 264, void>));
BOTW_EXPORT(0x0378fce8, (&forwardMemberExact<0x03949408u, 264, void>));
BOTW_EXPORT(0x0378fd28, (&forwardMemberExact<0x039494f4u, 264, void>));
BOTW_EXPORT(0x0378fd30, (&forwardMemberExact<0x03949540u, 264, void>));
BOTW_EXPORT(0x0378fd38, (&forwardMemberExact<0x03949674u, 264, u32>));
BOTW_EXPORT(0x0378fd4c, (&forwardMember<0x039497b8u, 264>));
BOTW_EXPORT(0x0378fd54, (&forwardMemberExact<0x03949874u, 264, void, u32>));
BOTW_EXPORT(0x03796398, (&forwardOffset<0x037b3810u, -16>));
BOTW_EXPORT(0x03796620, (&forwardOffset<0x037965c0u, -240>));
BOTW_EXPORT(0x03798590, (&forwardOffset<0x0379851cu, -236>));
BOTW_EXPORT(0x03798750, (&forwardTailExact<0x03394320u, u32, void*>));
BOTW_EXPORT(0x03798bfc, (&forwardConstArg1Only<0x03797790u, 0x00000008u>));
BOTW_EXPORT(0x03799670, (&forwardMemberIfNonNull<0x03799014u, 1160, void, 0u, f32>));
BOTW_EXPORT(0x03799ccc, (&forwardConstArg1Exact<0x037977dcu, 0x00000000u, void>));
BOTW_EXPORT(0x03799d74, (&forwardConstArg1Exact<0x037978e4u, 0x00000001u, u32>));
BOTW_EXPORT(0x03799f3c, (&forwardOffset<0x03626870u, 980, void, u32>));
BOTW_EXPORT(0x03799f44, (&forwardOffset<0x0362692cu, 980, void, u32>));
BOTW_EXPORT(0x03799f4c, (&forwardOffset<0x036269e8u, 980, void, u32>));
BOTW_EXPORT(0x0379b9e4, (&forwardTail<0x0378a864u>));
BOTW_EXPORT(0x0379dd60, (&forwardMemberIfNonNullExact<0x0382a0b4u, 920, 0u, void>));
BOTW_EXPORT(0x037a44e8, (&forwardMemberIfNonNullExact<0x0382c12cu, 920, 0u, void, u32>));
BOTW_EXPORT(0x037a5ce4, (&forwardConstArg12<0x037968c8u, 0x0000000du, 0x00000001u>));
BOTW_EXPORT(0x037ad814, (&forwardMemberIfNonNullExact<0x034bfb4cu, 928, 0u, void>));
BOTW_EXPORT(0x037b13f0, (&forwardTailExact<0x0379d554u, void, void*>));
BOTW_EXPORT(0x037b2dc0, (&forwardOffsetExact<0x038408d0u, 1288, void, u32, u32>));
BOTW_EXPORT(0x037b2dc8, (&forwardOffsetExact<0x03840958u, 1288, u32>));
BOTW_EXPORT(0x037b4c5c, (&forwardOffset<0x037e56e0u, 88>));
BOTW_EXPORT(0x037b4e70, (&forwardTail<0x037988c4u, u32>));
BOTW_EXPORT(0x037b4e94, (&forwardTail<0x0379c1c4u, u32>));
BOTW_EXPORT(0x037b922c, (&forwardConstArg1<0x037b7cd4u, 0x0000ffffu>));
BOTW_EXPORT(0x037c6718, (&forwardMemberIfNonNullExact<0x03844428u, 1600, 0u, void>));
BOTW_EXPORT(0x037c6828, (&forwardMemberIfNonNull<0x03844c08u, 1600, void, 0u, f32>));
BOTW_EXPORT(0x037c6844, (&forwardMemberExact<0x03142364u, 284, void, u32>));
BOTW_EXPORT(0x037c6868, (&forwardMember<0x03135db4u, 296, u32>));
BOTW_EXPORT(0x037c6870, (&forwardMemberExact<0x03136090u, 296, u32, u32, u32>));
BOTW_EXPORT(0x037c6888, (&forwardMember<0x031368e4u, 296, u32>));
BOTW_EXPORT(0x037c6890, (&forwardMemberExact<0x03136b04u, 296, u32, u32>));
BOTW_EXPORT(0x037c9790, (&forwardTail<0x037c3354u>));
BOTW_EXPORT(0x037d2f24, (&forwardOffset<0x03625e00u, 24>));
BOTW_EXPORT(0x037d3224, (&forwardOffset<0x0308f328u, 80>));
BOTW_EXPORT(0x037d3768, (&forwardGlobalExact<0x030aa1acu, 0x1046c8b0u, u32>));
BOTW_EXPORT(0x037d3964, (&forwardOffsetExact<0x037d38ecu, -20, void, u32>));
BOTW_EXPORT(0x037d4034, (&forwardOffset<0x037d4accu, -28>));
BOTW_EXPORT(0x037d4ac4, (&forwardMemberExact<0x0309fab4u, 1000, void>));
BOTW_EXPORT(0x037d68e0, (&forwardTailExact<0x037d6cdcu, void, void*>));
BOTW_EXPORT(0x037d71e4, (&forwardMemberExact<0x03627be4u, 300, void>));
BOTW_EXPORT(0x037d71ec, (&forwardMemberExact<0x03627ddcu, 300, void, u32>));
BOTW_EXPORT(0x037d71fc, (&forwardMemberExact<0x036282ecu, 300, void, u32>));
BOTW_EXPORT(0x037d7260, (&forwardConstArg1Exact<0x037d7210u, 0x00000001u, u32>));
BOTW_EXPORT(0x037d7738, (&forwardConstArg1Exact<0x037d7210u, 0x00000002u, u32>));
BOTW_EXPORT(0x037d7740, (&forwardConstArg1Exact<0x037d7210u, 0x00000003u, u32>));
BOTW_EXPORT(0x037d81a0, (&forwardTailExact<0x037d8188u, void, void*>));
BOTW_EXPORT(0x037d82f0, (&forwardMemberExact<0x036282fcu, 12, u32>));
BOTW_EXPORT(0x037da5fc, (&forwardTail<0x030dfd24u>));
BOTW_EXPORT(0x037dda0c, (&forwardOffset<0x030bb7f0u, 4>));
BOTW_EXPORT(0x037dda14, (&forwardOffset<0x030bb7f8u, 4>));
BOTW_EXPORT(0x037ddb9c, (&forwardTailExact<0x037e61fcu, u32, void*>));
BOTW_EXPORT(0x037e0554, (&forwardOffset<0x037e0538u, -32>));
BOTW_EXPORT(0x037e05c8, (&forwardOffset<0x037e055cu, -32>));
BOTW_EXPORT(0x037e697c, (&forwardTailExact<0x037e68e0u, void, void*, void*>));
BOTW_EXPORT(0x037e6ad4, (&forwardTailExact<0x037e68e0u, void, void*, void*>));
BOTW_EXPORT(0x037e6ad8, (&forwardTailExact<0x037e68e0u, void, void*, void*>));
BOTW_EXPORT(0x037e6b20, (&forwardTailExact<0x037e68e0u, void, void*, void*>));
BOTW_EXPORT(0x037e6fbc, (&forwardTailExact<0x037e5f68u, void, void*>));
BOTW_EXPORT(0x037e8760, (&forwardConstArg0Exact<0x030bb668u, 0x10580738u, void>));
BOTW_EXPORT(0x037e876c, (&forwardConstArg0Exact<0x030bb69cu, 0x10580738u, void>));
BOTW_EXPORT(0x037e8e70, (&forwardOffset<0x037f3420u, -16>));
BOTW_EXPORT(0x037e94b4, (&forwardOffset<0x037e8ea4u, -20>));
BOTW_EXPORT(0x037ea6a8, (&forwardConstArg1<0x037f9984u, 0x00000000u, u32>));
BOTW_EXPORT(0x037ea6c4, (&forwardConstArg1<0x037f8a5cu, 0x00000000u, u32>));
BOTW_EXPORT(0x037ea6cc, (&forwardConstArg1<0x037f9ca0u, 0x00000000u>));
BOTW_EXPORT(0x037ea6d4, (&forwardTail<0x037f9cfcu>));
BOTW_EXPORT(0x037ea708, (&forwardConstArg1<0x037f9f94u, 0x00000000u>));
BOTW_EXPORT(0x037f02d0, (&forwardMemberExact<0x037d71dcu, 224, u32>));
BOTW_EXPORT(0x037f0948, (&forwardOffsetExact<0x030bb69cu, 340, void>));
BOTW_EXPORT(0x037f61cc, (&forwardOffsetExact<0x037d88b8u, 140, u32, u32>));
BOTW_EXPORT(0x037f61d4, (&forwardOffsetExact<0x03626f68u, 524, void>));
BOTW_EXPORT(0x037fbbe8, (&forwardGlobalExact<0x037f0b30u, 0x1047c3c8u, u32>));
BOTW_EXPORT(0x037fbc2c, (&forwardGlobalExact<0x037ef830u, 0x1047c3c8u, void>));
BOTW_EXPORT(0x037fbc38, (&forwardGlobal<0x037ef950u, 0x1047c3c8u>));
BOTW_EXPORT(0x037fbc44, (&forwardGlobal<0x037efa64u, 0x1047c3c8u>));
BOTW_EXPORT(0x037fbcdc, (&forwardGlobalExact<0x037ec1d8u, 0x1047c3c8u, void>));
BOTW_EXPORT(0x037fbd18, (&forwardGlobalExact<0x037f4400u, 0x1047c3c8u, u32>));
BOTW_EXPORT(0x037fc530, (&forwardOffset<0x0403141cu, -16>));
BOTW_EXPORT(0x037fc538, (&forwardOffset<0x0403150cu, -20>));
BOTW_EXPORT(0x037fca28, (&forwardOffset<0x038017b8u, -16>));
BOTW_EXPORT(0x037fca30, (&forwardOffset<0x03801844u, -16>));
BOTW_EXPORT(0x037fca38, (&forwardOffset<0x038018f0u, -16>));
BOTW_EXPORT(0x037fca40, (&forwardOffset<0x0380199cu, -16>));
BOTW_EXPORT(0x037fca48, (&forwardOffset<0x03801a48u, -16>));
BOTW_EXPORT(0x037fca58, (&forwardOffset<0x03801ba0u, -16>));
BOTW_EXPORT(0x037fca60, (&forwardOffset<0x03801c4cu, -16>));
BOTW_EXPORT(0x037ff8fc, (&forwardMemberIfNonNullExact<0x034d4338u, 240, 0u, void>));
BOTW_EXPORT(0x037fffe0, (&forwardTailExact<0x037fef70u, u32, void*, u32, u32>));
BOTW_EXPORT(0x03800088, (&forwardMemberExact<0x034b6188u, 232, u32, u32, u32, u32, u32, u32, u32>));
BOTW_EXPORT(0x03800098,
            (&forwardMemberExact<0x034b6298u, 232, u32, u32, u32, u32, u32, u32, u32, u32>));
BOTW_EXPORT(0x03800108, (&forwardMemberExact<0x034b6214u, 232, void, u32>));
BOTW_EXPORT(0x03800110, (&forwardMemberExact<0x034b8618u, 232, void, u32>));
BOTW_EXPORT(0x038002e8, (&forwardMemberExact<0x038ccea0u, 236, void, u32>));
BOTW_EXPORT(0x038002f0, (&forwardMemberExact<0x038ccf24u, 236, void, u32>));
BOTW_EXPORT(0x038002f8, (&forwardMemberExact<0x038ccfa4u, 236, void, u32>));
BOTW_EXPORT(0x03800300, (&forwardMemberExact<0x038cd010u, 236, void, u32>));
BOTW_EXPORT(0x0380e8ec, (&forwardTailExact<0x0380df00u, u32, void*, u32, u32, u32, u32>));
BOTW_EXPORT(0x038156a0, (&forwardMemberIfNonNullExact<0x03485e4cu, 0, 0u, void>));
BOTW_EXPORT(0x038156b0, (&forwardMemberIfNonNullExact<0x03485f68u, 0, 0u, void>));
BOTW_EXPORT(0x038156d4, (&forwardMemberIfNonNullExact<0x03485c18u, 0, 0u, u32>));
BOTW_EXPORT(0x038156ec, (&forwardMemberIfNonNullExact<0x034874dcu, 0, 0u, void, u32>));
BOTW_EXPORT(0x03818d80, (&forwardMemberIfNonNullExact<0x0381d71cu, 8, 0xffffffffu, u32, u32>));
BOTW_EXPORT(0x0382b120, (&forwardMemberIfNonNullExact<0x03b913a4u, 68, 0u, void, u32>));
BOTW_EXPORT(0x0382b8d8, (&forwardMemberIfNonNullExact<0x03b9f57cu, 64, 0u, void>));
BOTW_EXPORT(0x0382c6f4, (&forwardConstArg2Exact<0x0382bebcu, 0x00000000u, void>));
BOTW_EXPORT(0x03834b48, (&forwardTailExact<0x03834a14u, void, void*, u32>));
BOTW_EXPORT(0x0383eb7c, (&forwardConstArg2Exact<0x0383eae8u, 0xffffffffu, void>));
BOTW_EXPORT(0x03848f5c, (&forwardTail<0x03848b70u>));
BOTW_EXPORT(0x0385807c, (&forwardTailExact<0x03857a88u, void, void*>));
BOTW_EXPORT(0x0385be80, (&forwardConstArg1<0x037b7cd4u, 0x0000ffffu>));
BOTW_EXPORT(0x0385cf48, (&forwardConstArg0<0x03945040u, 0x10580d8cu>));
BOTW_EXPORT(0x0385de50, (&forwardMemberExact<0x0385cdacu, 104, void, u32, u32>));
BOTW_EXPORT(0x0385de58, (&forwardMemberExact<0x0385ce9cu, 104, void, u32>));
BOTW_EXPORT(0x038642dc, (&forwardTail<0x038641f8u>));
BOTW_EXPORT(0x0386fe60, (&forwardOffset<0x03870550u, -428>));
BOTW_EXPORT(0x0386fe68, (&forwardOffset<0x03870558u, -428>));
BOTW_EXPORT(0x0386fe70, (&forwardOffset<0x03870560u, -428>));
BOTW_EXPORT(0x0386fe78, (&forwardOffset<0x03870568u, -428>));
BOTW_EXPORT(0x03873914, (&forwardConstArg1<0x0387225cu, 0x00000000u>));
BOTW_EXPORT(0x0387391c, (&forwardConstArg1<0x0387225cu, 0x00000001u>));
BOTW_EXPORT(0x03873924, (&forwardConstArg1<0x038714c4u, 0x00000000u>));
BOTW_EXPORT(0x0387392c, (&forwardConstArg1<0x038714c4u, 0x00000001u>));
BOTW_EXPORT(0x0387fbe8, (&forwardTailExact<0x0387fab4u, void, void*, u32>));
BOTW_EXPORT(0x03881138, (&forwardOffset<0x0388219cu, -16>));
BOTW_EXPORT(0x038852e4, (&forwardOffset<0x038880a8u, -16>));
BOTW_EXPORT(0x038852ec, (&forwardOffset<0x03888134u, -16>));
BOTW_EXPORT(0x0388a14c, (&forwardOffset<0x0388b020u, -16>));
BOTW_EXPORT(0x0388a1b4, (&forwardOffset<0x0388b0acu, -16>));
BOTW_EXPORT(0x0388a21c, (&forwardOffset<0x0388b158u, -16>));
BOTW_EXPORT(0x038953e4, (&forwardOffset<0x03898a8cu, -36>));
BOTW_EXPORT(0x03896188, (&forwardOffset<0x038960e8u, -36>));
BOTW_EXPORT(0x038bf22c, (&forwardTailExact<0x03b245e8u, void, void*, u32>));
BOTW_EXPORT(0x038c1f70, (&forwardTailExact<0x038c1ee8u, void, void*, u32>));
BOTW_EXPORT(0x038cec00, (&forwardOffset<0x038cea7cu, -8>));
BOTW_EXPORT(0x038cecdc, (&forwardOffset<0x038cec08u, -8>));
BOTW_EXPORT(0x038d37d0, (&forwardMemberExact<0x03f7332cu, 48, void>));
BOTW_EXPORT(0x038d4b4c, (&forwardTailExact<0x038d4d34u, u32, void*, u32>));
BOTW_EXPORT(0x038db660, (&forwardMemberExact<0x034b21a0u, 4, u32, u32>));
BOTW_EXPORT(0x038dbdb4, (&forwardOffset<0x03f7cc38u, -4>));
BOTW_EXPORT(0x038dbdbc, (&forwardOffset<0x03f7cd88u, -4>));
BOTW_EXPORT(0x038dbdc4, (&forwardOffset<0x03f7ce18u, -4>));
BOTW_EXPORT(0x038dbf98, (&forwardTail<0x03f7d748u>));
BOTW_EXPORT(0x038dbf9c, (&forwardTail<0x03f7dcbcu>));
BOTW_EXPORT(0x038de528, (&forwardTail<0x038de4a8u>));
BOTW_EXPORT(0x038e7a68, (&forwardTailExact<0x03c07520u, void*, void*>));
BOTW_EXPORT(0x038e7b9c, (&forwardTailExact<0x03a64794u, void, void*>));
BOTW_EXPORT(0x038e7fb0, (&forwardTailExact<0x038e7c98u, u32, void*>));
BOTW_EXPORT(0x038e7fb4, (&forwardTailExact<0x038e7fb0u, u32, void*>));
BOTW_EXPORT(0x038e85d0, (&forwardTailExact<0x038e7fb8u, void, void*, u32, u32>));
BOTW_EXPORT(0x038ea99c, (&forwardTailExact<0x038ea924u, u32, void*>));
BOTW_EXPORT(0x038ea9e8, (&forwardTailExact<0x038ea9a0u, void, void*, u32>));
BOTW_EXPORT(0x038eaa98, (&forwardOffsetExact<0x034fbaa8u, 32, u32>));
BOTW_EXPORT(0x038eb048, (&forwardOffset<0x038eb5b0u, -12>));
BOTW_EXPORT(0x038eb050, (&forwardOffset<0x038eb6ccu, -12>));
BOTW_EXPORT(0x038eb0c4, (&forwardOffset<0x038eb058u, -12>));
BOTW_EXPORT(0x038eb0cc, (&forwardOffset<0x038eb74cu, -12>));
BOTW_EXPORT(0x038eba80, (&forwardOffset<0x0354f038u, 12>));
BOTW_EXPORT(0x038ebb24, (&forwardTail<0x038eb2c8u, void, u32, u32, u32, u32>));
BOTW_EXPORT(0x03901e08, (&forwardTail<0x03901d60u>));
BOTW_EXPORT(0x03902078, (&forwardTail<0x0390201cu>));
BOTW_EXPORT(0x03902128, (&forwardTail<0x0390207cu>));
BOTW_EXPORT(0x03902660, (&forwardMember<0x03906170u, 440>));
BOTW_EXPORT(0x03914c80, (&forwardMemberIfNonNull<0x03914be8u, 52>));
BOTW_EXPORT(0x03923868, (&forwardTailExact<0x03c6fd44u, f32, void*, u32>));
BOTW_EXPORT(0x039269dc, (&forwardTail<0x039299ccu, void, u32, u32>));
BOTW_EXPORT(0x039299a4, (&forwardMember<0x03a84740u, 0>));
BOTW_EXPORT(0x0392aad4, (&forwardOffset<0x0392ab88u, -544>));
BOTW_EXPORT(0x0392aadc, (&forwardOffset<0x0392aafcu, -544>));
BOTW_EXPORT(0x0392aaec, (&forwardOffset<0x0392aae4u, -544>));
BOTW_EXPORT(0x0392aaf4, (&forwardOffset<0x0392ac84u, -544>));
BOTW_EXPORT(0x0392ae58, (&forwardOffset<0x0392bc64u, -544>));
BOTW_EXPORT(0x0392ae60, (&forwardOffset<0x0392acc8u, -544>));
BOTW_EXPORT(0x0392ae68, (&forwardOffset<0x0392bd60u, -544>));
BOTW_EXPORT(0x0392ae70, (&forwardOffset<0x0392bd64u, -544>));
BOTW_EXPORT(0x0392b85c, (&forwardOffset<0x0392ae78u, -544>));
BOTW_EXPORT(0x0392f678, (&forwardOffset<0x0393305cu, -396>));
BOTW_EXPORT(0x0392f688, (&forwardOffset<0x03933158u, -396>));
BOTW_EXPORT(0x0392f690, (&forwardOffset<0x0393315cu, -396>));
BOTW_EXPORT(0x03930260, (&forwardOffset<0x0392fb70u, -396>));
BOTW_EXPORT(0x03934628, (&forwardOffset<0x03935d90u, -544>));
BOTW_EXPORT(0x03934630, (&forwardOffset<0x03935d04u, -544>));
BOTW_EXPORT(0x03934638, (&forwardOffset<0x03935e8cu, -544>));
BOTW_EXPORT(0x03934640, (&forwardOffset<0x03935e90u, -544>));
BOTW_EXPORT(0x03935ce8, (&forwardOffset<0x03934648u, -544>));
BOTW_EXPORT(0x03936684, (&forwardOffset<0x03939bb8u, -544>));
BOTW_EXPORT(0x0393668c, (&forwardOffset<0x039364a0u, -544>));
BOTW_EXPORT(0x03936694, (&forwardOffset<0x03939cb4u, -544>));
BOTW_EXPORT(0x0393669c, (&forwardOffset<0x03939cb8u, -544>));
BOTW_EXPORT(0x03939060, (&forwardOffset<0x039366a4u, -544>));
BOTW_EXPORT(0x0393b0e8, (&forwardOffset<0x0393b434u, -544>));
BOTW_EXPORT(0x0393b0f0, (&forwardOffset<0x0393b39cu, -544>));
BOTW_EXPORT(0x0393b0f8, (&forwardOffset<0x0393b530u, -544>));
BOTW_EXPORT(0x0393b100, (&forwardOffset<0x0393b534u, -544>));
BOTW_EXPORT(0x0393b1d0, (&forwardOffset<0x0393b108u, -544>));
BOTW_EXPORT(0x0393b734, (&forwardOffset<0x0393ba48u, -544>));
BOTW_EXPORT(0x0393b73c, (&forwardOffset<0x0393b9bcu, -544>));
BOTW_EXPORT(0x0393b744, (&forwardOffset<0x0393bb44u, -544>));
BOTW_EXPORT(0x0393b74c, (&forwardOffset<0x0393bb48u, -544>));
BOTW_EXPORT(0x0393b9b4, (&forwardOffset<0x0393b754u, -544>));
BOTW_EXPORT(0x0393bcd0, (&forwardOffset<0x0393c7f4u, -544>));
BOTW_EXPORT(0x0393bcd8, (&forwardOffset<0x0393bb8cu, -544>));
BOTW_EXPORT(0x0393bce0, (&forwardOffset<0x0393c8f0u, -544>));
BOTW_EXPORT(0x0393bce8, (&forwardOffset<0x0393c8f4u, -544>));
BOTW_EXPORT(0x0393c480, (&forwardOffset<0x0393bcf0u, -544>));
BOTW_EXPORT(0x0393c488, (&forwardOffset<0x0393ca80u, -544>));
BOTW_EXPORT(0x0393c4c4, (&forwardOffset<0x0393c490u, -544>));
BOTW_EXPORT(0x0393d010, (&forwardOffset<0x0393d288u, -544>));
BOTW_EXPORT(0x0393d020, (&forwardOffset<0x0393d384u, -544>));
BOTW_EXPORT(0x0393d028, (&forwardOffset<0x0393d388u, -544>));
BOTW_EXPORT(0x0393d0dc, (&forwardOffset<0x0393d030u, -544>));
BOTW_EXPORT(0x0393d588, (&forwardOffset<0x0393deecu, -544>));
BOTW_EXPORT(0x0393d590, (&forwardOffset<0x0393de60u, -544>));
BOTW_EXPORT(0x0393d598, (&forwardOffset<0x0393dfe8u, -544>));
BOTW_EXPORT(0x0393d5a0, (&forwardOffset<0x0393dfecu, -544>));
BOTW_EXPORT(0x0393e4fc, (&forwardOffset<0x0393e724u, -544>));
BOTW_EXPORT(0x0393e504, (&forwardOffset<0x0393e470u, -544>));
BOTW_EXPORT(0x0393e50c, (&forwardOffset<0x0393e820u, -544>));
BOTW_EXPORT(0x0393e514, (&forwardOffset<0x0393e824u, -544>));
BOTW_EXPORT(0x0393e560, (&forwardOffset<0x0393e51cu, -544>));
BOTW_EXPORT(0x0393f080, (&forwardOffset<0x030bb668u, 112>));
BOTW_EXPORT(0x0393f088, (&forwardOffset<0x030bb69cu, 112>));
BOTW_EXPORT(0x0394b010, (&forwardOffsetExact<0x0394afa4u, -16, void, u32>));
BOTW_EXPORT(0x0394b318, (&forwardMember<0x03096c70u, 84, u32>));
BOTW_EXPORT(0x0394b32c, (&forwardMember<0x03096af8u, 84, u32>));
BOTW_EXPORT(0x0394b334, (&forwardMember<0x03096d7cu, 84>));
BOTW_EXPORT(0x0394b33c, (&forwardMember<0x03096e18u, 84, u32>));
BOTW_EXPORT(0x0394b344, (&forwardMember<0x03096e3cu, 84, u32, u32>));
BOTW_EXPORT(0x0394b34c, (&forwardMember<0x03096fa8u, 84, u32, u32>));
BOTW_EXPORT(0x0394b354, (&forwardMember<0x03097058u, 84, u32>));
BOTW_EXPORT(0x0394b35c, (&forwardMember<0x0309711cu, 84>));
BOTW_EXPORT(0x0394b364, (&forwardMember<0x030971d4u, 84, u32>));
BOTW_EXPORT(0x0394b36c, (&forwardMember<0x03097200u, 84, u32>));
BOTW_EXPORT(0x0394b374, (&forwardMember<0x03097234u, 84, u32>));
BOTW_EXPORT(0x0394b37c, (&forwardMember<0x03097260u, 84, u32>));
BOTW_EXPORT(0x0394b384, (&forwardMember<0x0309728cu, 84, u32>));
BOTW_EXPORT(0x0394b38c, (&forwardMember<0x03096bb4u, 84>));
BOTW_EXPORT(0x0394b394, (&forwardMember<0x03097338u, 84, u32, u32>));
BOTW_EXPORT(0x0394b39c, (&forwardMember<0x03097400u, 84, u32>));
BOTW_EXPORT(0x0394b3b8, (&forwardMember<0x03097e18u, 84, u32>));
BOTW_EXPORT(0x0394b8d8, (&forwardOffset<0x0394b7f8u, -4, void, f32>));
BOTW_EXPORT(0x0396b514, (&forwardOffset<0x04068b10u, -8>));
BOTW_EXPORT(0x0396b51c, (&forwardOffset<0x04068bb4u, -12>));
BOTW_EXPORT(0x0396b524, (&forwardOffset<0x04068cccu, -12>));
BOTW_EXPORT(0x0396b52c, (&forwardOffset<0x04068cd8u, -16>));
BOTW_EXPORT(0x0396b938, (&forwardTail<0x03f7b0c4u>));
BOTW_EXPORT(0x039732cc, (&forwardConstArg1Exact<0x030c5c8cu, 0x0000000cu, u32>));
BOTW_EXPORT(0x0397a208, (&forwardOffset<0x0397af70u, 876>));
BOTW_EXPORT(0x0397dad8, (&forwardTail<0x0397daa0u>));
BOTW_EXPORT(0x0397dd34, (&forwardOffsetExact<0x0397dc74u, 116, u32, u32>));
BOTW_EXPORT(0x0397e94c, (&forwardOffsetExact<0x0397e658u, 352, void, u32, u32>));

} // namespace ksys

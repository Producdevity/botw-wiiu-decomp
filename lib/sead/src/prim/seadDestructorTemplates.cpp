// Adapted from open-ead/sead and open-ead/agl (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace sead {

namespace {

constexpr u32 kOperatorDeleteAddr = 0x0308e6d0u;
#if BOTW_GUEST_LAYOUT
constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
#endif
constexpr s32 kMaxStringLength = 0x80000;

template <u32 Count, s32 Stride> [[maybe_unused]] void* safeArrayAt(void* self, u32 index) {
    if (index >= Count)
        return self;
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(botw::host_to_guest(self) + index * static_cast<u32>(Stride));
#else
    return static_cast<u8*>(self) + static_cast<size_t>(index) * static_cast<size_t>(Stride);
#endif
}

[[maybe_unused]] void* assignParamFixedString(void* self, const SafeString& other) {
    auto* str = reinterpret_cast<BufferedSafeString*>(static_cast<u8*>(self) + 0x0C);
#if BOTW_GUEST_LAYOUT
    const u32 dst_raw = str->mStringTop.raw();
#else
    auto* dst = const_cast<char*>(static_cast<const char*>(str->mStringTop));
#endif
    other.callAssureTermination();
#if BOTW_GUEST_LAYOUT
    const u32 src_raw = other.mStringTop.raw();
    if (dst_raw == src_raw)
        return self;
#else
    const char* src = other.mStringTop;
    if (dst == src)
        return self;
#endif
    other.callAssureTermination();
    const char* scan = other.mStringTop;
    s32 length = 0;
    if (scan[0] != '\0') {
        while (true) {
            ++length;
            if (length > kMaxStringLength) {
                length = 0;
                break;
            }
            ++scan;
            if (*scan == '\0')
                break;
        }
    }
    const s32 buf_size = static_cast<s32>(str->mBufferSize);
    if (length >= buf_size)
        length = static_cast<s32>(static_cast<u32>(buf_size) - 1u);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kOSBlockMoveAddr, dst_raw, src_raw, length, 0);
    *botw::guest_to_host<char>(dst_raw + static_cast<u32>(length)) = '\0';
#else
    if (length > 0)
        std::memmove(dst, src, static_cast<size_t>(length));
    dst[length] = '\0';
#endif
    return self;
}

template <s32 MemberOff, s32 MemberFlags, u32 MemberDtor>
[[maybe_unused]] void destroyWithMember(void* self, s32 flags) {
    if (self == nullptr)
        return;
    botw::abi::call<void>(MemberDtor, static_cast<u8*>(self) + MemberOff, MemberFlags);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDeleteAddr, self);
}

template <s32 VtableOff, u32 VtableAddr, u32 BaseDtor>
[[maybe_unused]] void destroyWithVtableNoFlag(void* self, s32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(static_cast<u8*>(self) + VtableOff) = VtableAddr;
#endif
    botw::abi::call<void>(BaseDtor, self);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDeleteAddr, self);
}

template <s32 VtableOff, u32 VtableAddr, u32 BaseDtor>
[[maybe_unused]] void destroyWithVtableFlag0(void* self, s32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(static_cast<u8*>(self) + VtableOff) = VtableAddr;
#endif
    botw::abi::call<void>(BaseDtor, self, 0);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDeleteAddr, self);
}

template <s32 Off1, u32 V1, s32 Off2, u32 V2, u32 BaseDtor>
[[maybe_unused]] void destroyWithTwoVtablesBase(void* self, s32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(static_cast<u8*>(self) + Off1) = V1;
    *reinterpret_cast<be<u32>*>(static_cast<u8*>(self) + Off2) = V2;
#endif
    botw::abi::call<void>(BaseDtor, self, 0);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDeleteAddr, self);
}

template <s32 Off1, u32 V1, s32 Off2, u32 V2, u32 Fn1, s32 MemberOff2, u32 Fn2>
[[maybe_unused]] void destroyWithTwoVtablesTwoCalls(void* self, s32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(static_cast<u8*>(self) + Off1) = V1;
    *reinterpret_cast<be<u32>*>(static_cast<u8*>(self) + Off2) = V2;
#endif
    botw::abi::call<void>(Fn1, self);
    botw::abi::call<void>(Fn2, static_cast<u8*>(self) + MemberOff2, 0);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDeleteAddr, self);
}

template <u32 VtableAddr, u32 CheckFn>
[[maybe_unused]] void destroyBufferParameter(void* self, s32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(static_cast<u8*>(self) + 8) = VtableAddr;
#endif
    if (botw::abi::call<u32>(CheckFn, self) != 0) {
        void* buf = *reinterpret_cast<gptr<void>*>(static_cast<u8*>(self) + 12);
        botw::abi::call<void>(kOperatorDeleteAddr, buf);
        *(static_cast<u8*>(self) + 20) = 0;
    }
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDeleteAddr, self);
}

} // namespace

BOTW_EXPORT(0x030feedc, &safeArrayAt<26u, 4>);
BOTW_EXPORT(0x030ff3bc, &safeArrayAt<512u, 332>);
BOTW_EXPORT(0x030ff3d0, &safeArrayAt<16u, 92>);
BOTW_EXPORT(0x030ff468, &safeArrayAt<6u, 12>);
BOTW_EXPORT(0x030ff47c, &safeArrayAt<6000u, 292>);
BOTW_EXPORT(0x030ff490, &safeArrayAt<64u, 32>);
BOTW_EXPORT(0x0313cca0, &safeArrayAt<2u, 4>);
BOTW_EXPORT(0x0313ccb4, &safeArrayAt<2u, 12>);
BOTW_EXPORT(0x0320587c, &safeArrayAt<9u, 8>);
BOTW_EXPORT(0x0364e118, &safeArrayAt<207u, 1128>);
BOTW_EXPORT(0x0364e12c, &safeArrayAt<3u, 160>);
BOTW_EXPORT(0x0364e140, &safeArrayAt<3u, 16>);
BOTW_EXPORT(0x0365bfe8, &safeArrayAt<2u, 652>);
BOTW_EXPORT(0x0365bffc, &safeArrayAt<3u, 1304>);
BOTW_EXPORT(0x0365cc08, &safeArrayAt<3u, 280>);
BOTW_EXPORT(0x0365cc1c, &safeArrayAt<8u, 156>);
BOTW_EXPORT(0x0365cc30, &safeArrayAt<3u, 124>);
BOTW_EXPORT(0x0365cc44, &safeArrayAt<3u, 60>);
BOTW_EXPORT(0x0367be2c, &safeArrayAt<11u, 16>);

BOTW_EXPORT(0x030c0da8, &destroyWithMember<16, 2, 0x030a5120u>);
BOTW_EXPORT(0x034ca8a0, &destroyWithMember<88, 2, 0x0333bcecu>);
BOTW_EXPORT(0x0392d584, &destroyWithMember<40, 2, 0x039323e0u>);
BOTW_EXPORT(0x0392dafc, &destroyWithMember<40, 2, 0x039323e0u>);
BOTW_EXPORT(0x03933e34, &destroyWithMember<20, 2, 0x037e6024u>);
BOTW_EXPORT(0x03aa1c54, &destroyWithMember<400, 2, 0x03a774c4u>);
BOTW_EXPORT(0x03ab42e4, &destroyWithMember<540, 0, 0x03a4da8cu>);
BOTW_EXPORT(0x03ac5284, &destroyWithMember<8, 2, 0x03a74748u>);
BOTW_EXPORT(0x03b3f3b4, &destroyWithMember<288, 2, 0x030bb614u>);
BOTW_EXPORT(0x03b88304, &destroyWithMember<4, 2, 0x030bc668u>);
BOTW_EXPORT(0x03b89014, &destroyWithMember<60, 2, 0x03b9d0b4u>);
BOTW_EXPORT(0x03b910dc, &destroyWithMember<4, 2, 0x030bc668u>);
BOTW_EXPORT(0x03b93c70, &destroyWithMember<60, 2, 0x03b9d0b4u>);
BOTW_EXPORT(0x03b962d0, &destroyWithMember<8, 2, 0x030bb614u>);
BOTW_EXPORT(0x03ba12fc, &destroyWithMember<60, 2, 0x03b9d0b4u>);
BOTW_EXPORT(0x03be0fb8, &destroyWithMember<32, 2, 0x030bb614u>);

BOTW_EXPORT(0x034c8f20, &destroyWithVtableNoFlag<32, 0x102cccd8u, 0x034c8d78u>);
BOTW_EXPORT(0x037db2c8, &destroyWithVtableNoFlag<0, 0x1031e504u, 0x037daf6cu>);
BOTW_EXPORT(0x038091d4, &destroyWithVtableNoFlag<0, 0x103212fcu, 0x03808c68u>);
BOTW_EXPORT(0x0380de2c, &destroyWithVtableNoFlag<0, 0x10321dc4u, 0x0380db24u>);
BOTW_EXPORT(0x038156fc, &destroyWithVtableNoFlag<8, 0x10321ff8u, 0x03815650u>);
BOTW_EXPORT(0x03818f50, &destroyWithVtableNoFlag<0, 0x1032246cu, 0x03818e80u>);
BOTW_EXPORT(0x03823210, &destroyWithVtableNoFlag<0, 0x103231f4u, 0x03823094u>);
BOTW_EXPORT(0x0394c48c, &destroyWithVtableNoFlag<0, 0x10340068u, 0x0394c26cu>);
BOTW_EXPORT(0x03abd2c8, &destroyWithVtableNoFlag<84, 0x10369f2cu, 0x03abd270u>);
BOTW_EXPORT(0x03b4ce1c, &destroyWithVtableNoFlag<64, 0x103a4b10u, 0x03b4cdbcu>);
BOTW_EXPORT(0x03bb0714, &destroyWithVtableNoFlag<0, 0x103c8a14u, 0x03bb034cu>);
BOTW_EXPORT(0x03bb4ffc, &destroyWithVtableNoFlag<20, 0x103cba7cu, 0x03bb4f3cu>);
BOTW_EXPORT(0x03bbfee4, &destroyWithVtableNoFlag<0, 0x103cd6b0u, 0x03bbfe98u>);
BOTW_EXPORT(0x03bc57ec, &destroyWithVtableNoFlag<0, 0x103cda30u, 0x03bc572cu>);
BOTW_EXPORT(0x03bc7364, &destroyWithVtableNoFlag<0, 0x103cdedcu, 0x03bc72b8u>);
BOTW_EXPORT(0x03bcb000, &destroyWithVtableNoFlag<0, 0x103ce390u, 0x03bcae7cu>);
BOTW_EXPORT(0x03bd5dcc, &destroyWithVtableNoFlag<24, 0x103cec8cu, 0x03bd5d04u>);
BOTW_EXPORT(0x03bd6494, &destroyWithVtableNoFlag<32, 0x103ceca8u, 0x03bd642cu>);
BOTW_EXPORT(0x03bde9d0, &destroyWithVtableNoFlag<0, 0x103cf280u, 0x03bde924u>);
BOTW_EXPORT(0x03be6f68, &destroyWithVtableNoFlag<40, 0x103cfc40u, 0x03be6ed4u>);

BOTW_EXPORT(0x030944bc, &destroyWithVtableFlag0<28, 0x1025f3ecu, 0x03096a5cu>);
BOTW_EXPORT(0x03095ec4, &destroyWithVtableFlag0<28, 0x1025f6acu, 0x03096a5cu>);
BOTW_EXPORT(0x03096964, &destroyWithVtableFlag0<28, 0x1025f814u, 0x03096a5cu>);
BOTW_EXPORT(0x030b75a8, &destroyWithVtableFlag0<28, 0x1027a664u, 0x030b6ff0u>);
BOTW_EXPORT(0x030bc218, &destroyWithVtableFlag0<24, 0x1027ad2cu, 0x030bbd6cu>);
BOTW_EXPORT(0x030be468, &destroyWithVtableFlag0<320, 0x1027b05cu, 0x030be524u>);
BOTW_EXPORT(0x030bea80, &destroyWithVtableFlag0<320, 0x1027b19cu, 0x030be524u>);
BOTW_EXPORT(0x0323ecd8, &destroyWithVtableFlag0<0, 0x10298eb0u, 0x030b7184u>);
BOTW_EXPORT(0x03492048, &destroyWithVtableFlag0<16, 0x102ca24cu, 0x03485a50u>);
BOTW_EXPORT(0x0353ac8c, &destroyWithVtableFlag0<52, 0x102db5f4u, 0x030b7184u>);
BOTW_EXPORT(0x03670f78, &destroyWithVtableFlag0<12, 0x10302a38u, 0x030dfefcu>);
BOTW_EXPORT(0x03814da8, &destroyWithVtableFlag0<16, 0x10322108u, 0x03814cb0u>);
BOTW_EXPORT(0x03888048, &destroyWithVtableFlag0<52, 0x1032cf18u, 0x030b7184u>);
BOTW_EXPORT(0x0388a154, &destroyWithVtableFlag0<24, 0x1032d498u, 0x037e58bcu>);
BOTW_EXPORT(0x0388a1bc, &destroyWithVtableFlag0<24, 0x1032d518u, 0x037e58bcu>);
BOTW_EXPORT(0x03b29828, &destroyWithVtableFlag0<28, 0x10373efcu, 0x03b29504u>);
BOTW_EXPORT(0x03b301ec, &destroyWithVtableFlag0<28, 0x10372e3cu, 0x03a90c4cu>);
BOTW_EXPORT(0x03b30274, &destroyWithVtableFlag0<28, 0x10372ea4u, 0x03b296fcu>);
BOTW_EXPORT(0x03b96480, &destroyWithVtableFlag0<20, 0x103c6658u, 0x03ba3634u>);

BOTW_EXPORT(0x03aac544, &destroyWithTwoVtablesBase<28, 0x10367ff8u, 204, 0x10368030u, 0x03a90c4cu>);
BOTW_EXPORT(0x03abdcd8, &destroyWithTwoVtablesBase<12, 0x10369da0u, 16, 0x10369db0u, 0x030a5ab4u>);
BOTW_EXPORT(0x03bbf47c, &destroyWithTwoVtablesBase<56, 0x103cd5fcu, 80, 0x103cd624u, 0x03bbe610u>);
BOTW_EXPORT(0x03be2494, &destroyWithTwoVtablesBase<28, 0x103cf468u, 32, 0x103cf480u, 0x03be1408u>);
BOTW_EXPORT(0x03be2914, &destroyWithTwoVtablesBase<28, 0x103cf520u, 32, 0x103cf538u, 0x03be1408u>);
BOTW_EXPORT(0x03be30e0, &destroyWithTwoVtablesBase<28, 0x103cf574u, 32, 0x103cf58cu, 0x03be1408u>);
BOTW_EXPORT(0x03be4150, &destroyWithTwoVtablesBase<28, 0x103cf7c8u, 32, 0x103cf7e0u, 0x03be1408u>);
BOTW_EXPORT(0x03be4c30, &destroyWithTwoVtablesBase<28, 0x103cf898u, 32, 0x103cf8b0u, 0x03be1408u>);

BOTW_EXPORT(
    0x0309d740,
    &destroyWithTwoVtablesTwoCalls<80, 0x1025fef0u, 40, 0x1025ff10u, 0x0309f8ccu, 28, 0x030a5ab4u>);
BOTW_EXPORT(
    0x0309eab8,
    &destroyWithTwoVtablesTwoCalls<80, 0x10260064u, 40, 0x10260084u, 0x0309f8ccu, 28, 0x030a5ab4u>);
BOTW_EXPORT(
    0x0309f038,
    &destroyWithTwoVtablesTwoCalls<80, 0x10260204u, 40, 0x10260224u, 0x0309f8ccu, 28, 0x030a5ab4u>);
BOTW_EXPORT(
    0x030a044c,
    &destroyWithTwoVtablesTwoCalls<80, 0x10260520u, 40, 0x10260540u, 0x0309f8ccu, 28, 0x030a5ab4u>);
BOTW_EXPORT(
    0x030a2b8c,
    &destroyWithTwoVtablesTwoCalls<80, 0x102607a0u, 40, 0x102607c0u, 0x0309f8ccu, 28, 0x030a5ab4u>);
BOTW_EXPORT(
    0x030a8060,
    &destroyWithTwoVtablesTwoCalls<12, 0x10260d2cu, 24, 0x10260c94u, 0x030a98a8u, 0, 0x030a96a8u>);
BOTW_EXPORT(
    0x030a9100,
    &destroyWithTwoVtablesTwoCalls<12, 0x10260ed4u, 24, 0x10260e3cu, 0x030a98a8u, 0, 0x030a96a8u>);
BOTW_EXPORT(
    0x030ab374,
    &destroyWithTwoVtablesTwoCalls<12, 0x1026125cu, 24, 0x102611b4u, 0x030a98a8u, 0, 0x030a96a8u>);
BOTW_EXPORT(0x030be524, &destroyWithTwoVtablesTwoCalls<304, 0x1027b08cu, 320, 0x1027b0c4u,
                                                       0x030be4c8u, 308, 0x030a5ab4u>);
BOTW_EXPORT(
    0x030c79cc,
    &destroyWithTwoVtablesTwoCalls<4, 0x1027bd00u, 724, 0x1027bd30u, 0x030c798cu, 8, 0x03c16db0u>);
BOTW_EXPORT(
    0x030db53c,
    &destroyWithTwoVtablesTwoCalls<80, 0x1027cb9cu, 40, 0x1027cbbcu, 0x0309f8ccu, 28, 0x030a5ab4u>);
BOTW_EXPORT(
    0x032051ec,
    &destroyWithTwoVtablesTwoCalls<80, 0x10296778u, 40, 0x10296798u, 0x0309f8ccu, 28, 0x030a5ab4u>);
BOTW_EXPORT(
    0x035eb778,
    &destroyWithTwoVtablesTwoCalls<12, 0x102f27e4u, 16, 0x102f27f4u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03aa1bcc,
    &destroyWithTwoVtablesTwoCalls<12, 0x103662bcu, 16, 0x103662ccu, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03aab8bc,
    &destroyWithTwoVtablesTwoCalls<12, 0x10367300u, 16, 0x10367310u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03ab4270,
    &destroyWithTwoVtablesTwoCalls<12, 0x1036814cu, 16, 0x1036815cu, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03ab68fc,
    &destroyWithTwoVtablesTwoCalls<12, 0x10368c18u, 16, 0x10368c28u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03aba828,
    &destroyWithTwoVtablesTwoCalls<12, 0x103693d8u, 16, 0x103693e8u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03abc004,
    &destroyWithTwoVtablesTwoCalls<12, 0x10369a88u, 16, 0x10369a98u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03ade33c,
    &destroyWithTwoVtablesTwoCalls<12, 0x1036cdccu, 16, 0x1036cddcu, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03af1ff4,
    &destroyWithTwoVtablesTwoCalls<12, 0x1036e388u, 16, 0x1036e398u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03af5ff0,
    &destroyWithTwoVtablesTwoCalls<12, 0x1036e790u, 16, 0x1036e7a0u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03b00ba8,
    &destroyWithTwoVtablesTwoCalls<12, 0x1036f5c0u, 16, 0x1036f5d0u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03b06378,
    &destroyWithTwoVtablesTwoCalls<12, 0x1036fb08u, 16, 0x1036fb18u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03b09e60,
    &destroyWithTwoVtablesTwoCalls<12, 0x1036fec8u, 16, 0x1036fed8u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03b1769c,
    &destroyWithTwoVtablesTwoCalls<12, 0x10370edcu, 16, 0x10370eecu, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03b19c6c,
    &destroyWithTwoVtablesTwoCalls<12, 0x10371490u, 16, 0x103714a0u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03b1d634,
    &destroyWithTwoVtablesTwoCalls<12, 0x10371534u, 16, 0x10371544u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03b22770,
    &destroyWithTwoVtablesTwoCalls<12, 0x10371f7cu, 16, 0x10371f8cu, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03b24390,
    &destroyWithTwoVtablesTwoCalls<12, 0x103725a0u, 16, 0x103725b0u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03b27f48,
    &destroyWithTwoVtablesTwoCalls<12, 0x10372914u, 16, 0x10372924u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03b29330,
    &destroyWithTwoVtablesTwoCalls<12, 0x10372bd8u, 16, 0x10372be8u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03b3a2f4,
    &destroyWithTwoVtablesTwoCalls<12, 0x10374b10u, 16, 0x10374b20u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03b3d528,
    &destroyWithTwoVtablesTwoCalls<12, 0x10374c60u, 16, 0x10374c70u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03b49108,
    &destroyWithTwoVtablesTwoCalls<12, 0x10377f94u, 16, 0x10377fa4u, 0x03abdcd4u, 0, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03b4b12c,
    &destroyWithTwoVtablesTwoCalls<12, 0x103a3f80u, 16, 0x103a3f90u, 0x03abdcd4u, 0, 0x030a5ab4u>);

} // namespace sead

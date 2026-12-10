// Verified against Wii U v208.
#include "botw/abi.h"
#include "stream/seadStreamSpan64.h"

namespace sead::detail {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kMemcpyAddr = 0x04005298u;
constexpr u32 kZeroQwordAddr = 0x103e515cu;
#endif

template <u32 Vtbl1Addr, u32 Init1Addr, u32 Vtbl2Addr, u32 Init2Addr>
[[maybe_unused]] void initStreamPair(u8* self) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(self + 0x28u) = Vtbl1Addr;
    botw::abi::call<void>(Init1Addr, self);
    *reinterpret_cast<be<u32>*>(self + 0x28u) = Vtbl2Addr;
    botw::abi::call<void>(Init2Addr, self);
#else
    (void)Init1Addr;
    (void)Init2Addr;
    *reinterpret_cast<be<u32>*>(self + 0x28u) = Vtbl1Addr;
    *reinterpret_cast<be<u32>*>(self + 0x28u) = Vtbl2Addr;
#endif
}

template <u32 Vtbl1Addr, u32 Init1Addr, u32 Vtbl2Addr, u32 Init2Addr>
[[maybe_unused]] u8* initStreamPairRet(u8* self) {
    initStreamPair<Vtbl1Addr, Init1Addr, Vtbl2Addr, Init2Addr>(self);
    return self;
}

template <u32 CheckFnAddr, u32 SkipFnAddr, u32 ReadByteFnAddr>
[[maybe_unused]] s32 readU64Stream64(void* self, be<u64>* dst, u32 count, StreamSpan64* stream) {
    botw::GuestLocal<be<u64>> tmp;
#if BOTW_GUEST_LAYOUT
    *tmp.ptr() = *botw::guest_to_host<be<u64>>(kZeroQwordAddr);
#else
    *tmp.ptr() = 0ull;
#endif

    if (stream == nullptr)
        return 0;

#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(CheckFnAddr, self, static_cast<s32>(count), stream) != 0)
        return -128;

    if (botw::abi::call<u32>(SkipFnAddr, self, static_cast<s32>(count), stream) == count)
        return 0;

    u8* tmp_bytes = reinterpret_cast<u8*>(tmp.ptr());
    s32 idx = static_cast<s32>(8u - count);
    s32 ok = 0;
    for (; idx < 8; ++idx) {
        ok = botw::abi::call<s32>(ReadByteFnAddr, stream, tmp_bytes + idx);
    }
    if (dst != nullptr && ok == 0) {
        botw::abi::call<void>(kMemcpyAddr, dst, tmp_bytes, 8u);
    }
#else
    (void)self;
    (void)dst;
    (void)count;
    (void)CheckFnAddr;
    (void)SkipFnAddr;
    (void)ReadByteFnAddr;
#endif
    return 0;
}

} // namespace

BOTW_EXPORT(0x03c940c0, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e43e8u, 0x03c9409cu>);
BOTW_EXPORT(0x03c9db84, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e46d4u, 0x03c9db60u>);
BOTW_EXPORT(0x03ca0e58, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e4bc8u, 0x03ca0e10u>);
BOTW_EXPORT(0x03ca1b38, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e4c44u, 0x03ca1b24u>);
BOTW_EXPORT(0x03ca63e0, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e4f38u, 0x03ca63ccu>);
BOTW_EXPORT(0x03ca75f0, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e5034u, 0x03ca75dcu>);
BOTW_EXPORT(0x03cb4210, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e57d0u, 0x03cb4204u>);
BOTW_EXPORT(0x03cb7ccc, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e59ecu, 0x03cb7cb8u>);
BOTW_EXPORT(0x03cb8e68, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e5b28u, 0x03cb8e58u>);
BOTW_EXPORT(0x03cba710, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e5cccu, 0x03cba6f4u>);
BOTW_EXPORT(0x03cbadec, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e5d50u, 0x03cbadd8u>);
BOTW_EXPORT(0x03cbb628, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e5dd0u, 0x03cbb60cu>);
BOTW_EXPORT(0x03cbcd24, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e5f10u, 0x03cbcd00u>);
BOTW_EXPORT(0x03cbd5dc, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e5fa0u, 0x03cbd59cu>);
BOTW_EXPORT(0x03cbdfec, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e6034u, 0x03cbdfd4u>);
BOTW_EXPORT(0x03cc03a8, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e61b8u, 0x03cc0398u>);
BOTW_EXPORT(0x03cc18a8, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e62d4u, 0x03cc1888u>);
BOTW_EXPORT(0x03cc53a8, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e6778u, 0x03cc5380u>);
BOTW_EXPORT(0x03cc62a4, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e6968u, 0x03cc6294u>);
BOTW_EXPORT(0x03cc6d10, &initStreamPair<0x103e4380u, 0x03c92f6cu, 0x103e6ab4u, 0x03cc6cecu>);
BOTW_EXPORT(0x03c9ad7c, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e44c8u, 0x03c9ad28u>);
BOTW_EXPORT(0x03c9ec04, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e4804u, 0x03c9eb8cu>);
BOTW_EXPORT(0x03c9f2fc, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e4884u, 0x03c9f2bcu>);
BOTW_EXPORT(0x03c9fa04, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e49a8u, 0x03c9f9c4u>);
BOTW_EXPORT(0x03ca08c0, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e4b1cu, 0x03ca0874u>);
BOTW_EXPORT(0x03ca387c, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e4ce0u, 0x03ca384cu>);
BOTW_EXPORT(0x03ca4768, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e4d60u, 0x03ca4718u>);
BOTW_EXPORT(0x03ca7de4, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e50b8u, 0x03ca7d98u>);
BOTW_EXPORT(0x03cac328, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e5230u, 0x03cac2d4u>);
BOTW_EXPORT(0x03caf82c, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e535cu, 0x03caf7dcu>);
BOTW_EXPORT(0x03cb3024, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e5540u, 0x03cb2fe0u>);
BOTW_EXPORT(0x03cb4ac0, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e5860u, 0x03cb4a3cu>);
BOTW_EXPORT(0x03cbfcf4, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e6130u, 0x03cbfcd0u>);
BOTW_EXPORT(0x03cc3acc, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e6564u, 0x03cc3a68u>);
BOTW_EXPORT(0x03cc5a94, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e67f8u, 0x03cc5a58u>);
BOTW_EXPORT(0x03cc5cc4, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e68acu, 0x03cc5c88u>);
BOTW_EXPORT(0x03cc6464, &initStreamPairRet<0x103e4380u, 0x03c92f6cu, 0x103e69f0u, 0x03cc642cu>);
BOTW_EXPORT(0x03cbcc18, &readU64Stream64<0x03cbc9b8u, 0x03cbca5cu, 0x03cbc704u>);

} // namespace sead::detail

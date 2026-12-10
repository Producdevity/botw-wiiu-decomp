// Verified against Wii U v208.
#include "botw/abi.h"
#include "stream/seadStreamSpan64.h"

namespace sead::detail {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kMemcpyAddr = 0x04005298u;
constexpr u32 kZeroWordAddr = 0x103e437cu;
#endif

template <u32 CheckFnAddr, u32 SkipFnAddr, u32 ReadFnAddr, u32 ReadByteFnAddr>
s32 readU32Stream64(void* self, be<u32>* dst, u32 count, StreamSpan64* stream) {
    botw::GuestLocal<be<u32>> tmp;
#if BOTW_GUEST_LAYOUT
    *tmp.ptr() = *botw::guest_to_host<be<u32>>(kZeroWordAddr);
#else
    *tmp.ptr() = 0u;
#endif

    if (stream == nullptr)
        return 0;

#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(CheckFnAddr, self, static_cast<s32>(count), stream) != 0)
        return -128;

    if (botw::abi::call<u32>(SkipFnAddr, self, static_cast<s32>(count), stream) == count)
        return 0;

    if (dst == nullptr)
        return 0;

    const u32 avail = static_cast<u32>(stream->mBaseOffset) + static_cast<u32>(stream->mSize) -
                      static_cast<u32>(stream->mPosition);
    const u32 bytes = count < avail ? count : avail;
    const u32 words = bytes >> 2;
    if (words != 0u) {
        botw::abi::call<void>(ReadFnAddr, stream, dst, words << 2);
        for (u32 i = 0; i < words; ++i) {
            dst[i] = static_cast<u32>(dst[i]);
        }
    } else {
        u8* tmp_bytes = reinterpret_cast<u8*>(tmp.ptr());
        s32 idx = static_cast<s32>(4u - count);
        s32 ok = 0;
        for (; idx < 4; ++idx) {
            ok = botw::abi::call<s32>(ReadByteFnAddr, stream, tmp_bytes + idx);
        }
        if (ok == 0) {
            botw::abi::call<void>(kMemcpyAddr, dst, tmp_bytes, 4u);
        }
    }
#else
    (void)self;
    (void)dst;
    (void)count;
    (void)CheckFnAddr;
    (void)SkipFnAddr;
    (void)ReadFnAddr;
    (void)ReadByteFnAddr;
#endif
    return 0;
}

} // namespace

BOTW_EXPORT(0x03c93104, &readU32Stream64<0x03c92fe4u, 0x03c93088u, 0x03c92d30u, 0x03c92cb8u>);
BOTW_EXPORT(0x03c9abe8, &readU32Stream64<0x03c9aac8u, 0x03c9ab6cu, 0x03c9a88cu, 0x03c9a814u>);
BOTW_EXPORT(0x03c9c2ec, &readU32Stream64<0x03c9c1ccu, 0x03c9c270u, 0x03c9bf90u, 0x03c9bf18u>);
BOTW_EXPORT(0x03c9da20, &readU32Stream64<0x03c9d900u, 0x03c9d9a4u, 0x03c9d6c4u, 0x03c9d64cu>);
BOTW_EXPORT(0x03c9ea4c, &readU32Stream64<0x03c9e84cu, 0x03c9e8f0u, 0x03c9e610u, 0x03c9e598u>);
BOTW_EXPORT(0x03ca45d8, &readU32Stream64<0x03ca4424u, 0x03ca455cu, 0x03ca41e8u, 0x03ca4170u>);
BOTW_EXPORT(0x03ca5630, &readU32Stream64<0x03ca5510u, 0x03ca55b4u, 0x03ca52d4u, 0x03ca525cu>);
BOTW_EXPORT(0x03ca7c58, &readU32Stream64<0x03ca7b38u, 0x03ca7bdcu, 0x03ca78fcu, 0x03ca7884u>);
BOTW_EXPORT(0x03ca84d8, &readU32Stream64<0x03ca83b8u, 0x03ca845cu, 0x03ca817cu, 0x03ca8104u>);
BOTW_EXPORT(0x03cac194, &readU32Stream64<0x03cac074u, 0x03cac118u, 0x03cabe38u, 0x03cabdc0u>);
BOTW_EXPORT(0x03cb2db8, &readU32Stream64<0x03cb2bb8u, 0x03cb2c5cu, 0x03cb297cu, 0x03cb2904u>);
BOTW_EXPORT(0x03cb40c4, &readU32Stream64<0x03cb3fa4u, 0x03cb4048u, 0x03cb3d68u, 0x03cb3cf0u>);
BOTW_EXPORT(0x03cb4814, &readU32Stream64<0x03cb4614u, 0x03cb46b8u, 0x03cb43d8u, 0x03cb4360u>);
BOTW_EXPORT(0x03cb5264, &readU32Stream64<0x03cb5064u, 0x03cb5108u, 0x03cb4e28u, 0x03cb4db0u>);
BOTW_EXPORT(0x03cb5b1c, &readU32Stream64<0x03cb5968u, 0x03cb5aa0u, 0x03cb572cu, 0x03cb56b4u>);
BOTW_EXPORT(0x03cb8488, &readU32Stream64<0x03cb81f4u, 0x03cb832cu, 0x03cb7fb8u, 0x03cb7f40u>);
BOTW_EXPORT(0x03cb8d18, &readU32Stream64<0x03cb8bf8u, 0x03cb8c9cu, 0x03cb89bcu, 0x03cb8944u>);
BOTW_EXPORT(0x03cb95fc, &readU32Stream64<0x03cb94dcu, 0x03cb9580u, 0x03cb92a0u, 0x03cb9228u>);
BOTW_EXPORT(0x03cbb4cc, &readU32Stream64<0x03cbb3acu, 0x03cbb450u, 0x03cbb170u, 0x03cbb0f8u>);
BOTW_EXPORT(0x03cbcad8, &readU32Stream64<0x03cbc9b8u, 0x03cbca5cu, 0x03cbc77cu, 0x03cbc704u>);
BOTW_EXPORT(0x03cbd374, &readU32Stream64<0x03cbd254u, 0x03cbd2f8u, 0x03cbd018u, 0x03cbcfa0u>);
BOTW_EXPORT(0x03cbde94, &readU32Stream64<0x03cbdd74u, 0x03cbde18u, 0x03cbdb38u, 0x03cbdac0u>);
BOTW_EXPORT(0x03cbf444, &readU32Stream64<0x03cbf290u, 0x03cbf3c8u, 0x03cbf054u, 0x03cbefdcu>);
BOTW_EXPORT(0x03cc0258, &readU32Stream64<0x03cc0138u, 0x03cc01dcu, 0x03cbfefcu, 0x03cbfe84u>);
BOTW_EXPORT(0x03cc08d4, &readU32Stream64<0x03cc07b4u, 0x03cc0858u, 0x03cc0578u, 0x03cc0500u>);
BOTW_EXPORT(0x03cc1fe0, &readU32Stream64<0x03cc1ec0u, 0x03cc1f64u, 0x03cc1c84u, 0x03cc1c0cu>);
BOTW_EXPORT(0x03cc265c, &readU32Stream64<0x03cc253cu, 0x03cc25e0u, 0x03cc2300u, 0x03cc2288u>);
BOTW_EXPORT(0x03cc5240, &readU32Stream64<0x03cc508cu, 0x03cc51c4u, 0x03cc4e50u, 0x03cc4dd8u>);
BOTW_EXPORT(0x03cc6bac, &readU32Stream64<0x03cc6918u, 0x03cc6a50u, 0x03cc66dcu, 0x03cc6664u>);
BOTW_EXPORT(0x03cc76b4, &readU32Stream64<0x03cc7500u, 0x03cc7638u, 0x03cc72c4u, 0x03cc724cu>);

} // namespace sead::detail

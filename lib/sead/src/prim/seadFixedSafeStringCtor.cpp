// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace sead {

namespace {

constexpr u32 kOperatorNewAddr = 0x0308e578u;
#if BOTW_GUEST_LAYOUT
constexpr u32 kBufferedSafeStringInitAddr = 0x030b0fbcu;
constexpr u32 kBufferedSafeStringFormatVAddr = 0x030b0df8u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
#endif

template <s32 N, u32 Vtbl1, u32 Vtbl2>
[[maybe_unused]] FixedSafeString<N>* constructEmptyFixedSafeString(FixedSafeString<N>* self) {
    if (!self) {
        self = botw::abi::call<FixedSafeString<N>*>(kOperatorNewAddr,
                                                    static_cast<u32>(sizeof(FixedSafeString<N>)));
        if (!self)
            return nullptr;
    }
#if BOTW_GUEST_LAYOUT
    self->mStringTop = self->mBuffer;
    self->mVtable = gptr<const void>::from_raw(kBufferedSafeStringVtable);
    self->mBufferSize = N;
    botw::abi::call<void>(kBufferedSafeStringInitAddr, self);
    self->mVtable = gptr<const void>::from_raw(Vtbl1);
    const u8 nul = *botw::guest_to_host<u8>(kNullCharAddr);
    *const_cast<char*>(self->cstr()) = static_cast<char>(nul);
    self->mVtable = gptr<const void>::from_raw(Vtbl2);
#else
    (void)Vtbl1;
    (void)Vtbl2;
    self->mBuffer[0] = '\0';
#endif
    return self;
}

template <s32 N, u32 Vtbl1, u32 Vtbl2>
[[maybe_unused]] FixedSafeString<N>* constructFormatFixedSafeStringVar(FixedSafeString<N>* self,
                                                                       const char* fmt) {
    if (!self) {
        self = botw::abi::call<FixedSafeString<N>*>(kOperatorNewAddr,
                                                    static_cast<u32>(sizeof(FixedSafeString<N>)));
        if (!self)
            return nullptr;
    }
#if BOTW_GUEST_LAYOUT
    self->mStringTop = self->mBuffer;
    self->mVtable = gptr<const void>::from_raw(kBufferedSafeStringVtable);
    self->mBufferSize = N;
    botw::abi::call<void>(kBufferedSafeStringInitAddr, self);
    self->mVtable = gptr<const void>::from_raw(Vtbl1);
    const u8 nul = *botw::guest_to_host<u8>(kNullCharAddr);
    *const_cast<char*>(self->cstr()) = static_cast<char>(nul);
    self->mVtable = gptr<const void>::from_raw(Vtbl2);
    struct VaList {
        u8 gpr;
        u8 fpr;
        u8 pad[2];
        be<u32> overflow_arg_area;
        be<u32> reg_save_area;
    };
    botw::GuestLocal<VaList> va_list;
    va_list->gpr = 2;
    va_list->fpr = 0;
    botw::abi::call<void>(kBufferedSafeStringFormatVAddr, self, fmt, va_list.ptr());
#else
    (void)fmt;
    (void)Vtbl1;
    (void)Vtbl2;
#endif
    return self;
}

} // namespace

BOTW_EXPORT(0x0200b8b0, &constructEmptyFixedSafeString<64, 0x1000284cu, 0x1000287cu>);
BOTW_EXPORT(0x02016fe0, &constructEmptyFixedSafeString<64, 0x10002e90u, 0x10002ec0u>);
BOTW_EXPORT(0x0206a540, &constructEmptyFixedSafeString<64, 0x1000a958u, 0x1000a988u>);
BOTW_EXPORT(0x023a089c, &constructEmptyFixedSafeString<64, 0x1009a0c8u, 0x1009a0f8u>);
BOTW_EXPORT(0x023e5568, &constructEmptyFixedSafeString<32, 0x100a5f2cu, 0x100a5f5cu>);
BOTW_EXPORT(0x024650e0, &constructEmptyFixedSafeString<64, 0x100bc980u, 0x100bc9b0u>);
BOTW_EXPORT(0x025571f0, &constructEmptyFixedSafeString<64, 0x100dda34u, 0x100dda64u>);
BOTW_EXPORT(0x027bf2e8, &constructEmptyFixedSafeString<64, 0x10130c4cu, 0x10130c7cu>);
BOTW_EXPORT(0x029ec660, &constructEmptyFixedSafeString<16, 0x10184860u, 0x10184890u>);
BOTW_EXPORT(0x029f4aec, &constructEmptyFixedSafeString<64, 0x10184d5cu, 0x10184d8cu>);
BOTW_EXPORT(0x02a0224c, &constructEmptyFixedSafeString<64, 0x10185b0cu, 0x10185b3cu>);
BOTW_EXPORT(0x02a34978, &constructEmptyFixedSafeString<64, 0x101884a8u, 0x101884d8u>);
BOTW_EXPORT(0x02a4e598, &constructEmptyFixedSafeString<64, 0x1018bae8u, 0x1018bb18u>);
BOTW_EXPORT(0x02b7c984, &constructEmptyFixedSafeString<64, 0x101afdb8u, 0x101afde8u>);
BOTW_EXPORT(0x02d790a4, &constructEmptyFixedSafeString<32, 0x101e4d28u, 0x101e4d58u>);
BOTW_EXPORT(0x02db54b4, &constructEmptyFixedSafeString<256, 0x101e9af0u, 0x101e9b20u>);
BOTW_EXPORT(0x02dbbac4, &constructEmptyFixedSafeString<64, 0x101ea2b4u, 0x101ea2e4u>);
BOTW_EXPORT(0x02e4990c, &constructEmptyFixedSafeString<256, 0x10214f60u, 0x10214f90u>);
BOTW_EXPORT(0x02e830cc, &constructEmptyFixedSafeString<64, 0x10217b44u, 0x10217b74u>);
BOTW_EXPORT(0x02ee7700, &constructEmptyFixedSafeString<64, 0x1021e45cu, 0x1021e48cu>);
BOTW_EXPORT(0x02f7a524, &constructEmptyFixedSafeString<64, 0x10230f54u, 0x10230f84u>);
BOTW_EXPORT(0x03028b64, &constructEmptyFixedSafeString<32, 0x102544f8u, 0x10254528u>);
BOTW_EXPORT(0x0302f71c, &constructEmptyFixedSafeString<32, 0x10255378u, 0x102553a8u>);
BOTW_EXPORT(0x0310a374, &constructEmptyFixedSafeString<256, 0x1027ec70u, 0x1027eca0u>);
BOTW_EXPORT(0x031d7090, &constructEmptyFixedSafeString<64, 0x10291a4cu, 0x10291a7cu>);
BOTW_EXPORT(0x0325a4f0, &constructEmptyFixedSafeString<256, 0x10298f10u, 0x10298f40u>);
BOTW_EXPORT(0x03300480, &constructEmptyFixedSafeString<32, 0x102aca24u, 0x102aca54u>);
BOTW_EXPORT(0x0338c114, &constructEmptyFixedSafeString<128, 0x102b7128u, 0x102b7158u>);
BOTW_EXPORT(0x033a3a50, &constructEmptyFixedSafeString<64, 0x102b91bcu, 0x102b91ecu>);
BOTW_EXPORT(0x033abfe0, &constructEmptyFixedSafeString<32, 0x102b9d00u, 0x102b9d30u>);
BOTW_EXPORT(0x033c410c, &constructEmptyFixedSafeString<1024, 0x102bbb28u, 0x102bbb58u>);
BOTW_EXPORT(0x033c4998, &constructEmptyFixedSafeString<256, 0x102bba08u, 0x102bba38u>);
BOTW_EXPORT(0x033d3128, &constructEmptyFixedSafeString<1024, 0x102bbec0u, 0x102bbef0u>);
BOTW_EXPORT(0x0341b968, &constructEmptyFixedSafeString<128, 0x102c0f64u, 0x102c0f94u>);
BOTW_EXPORT(0x034205f4, &constructEmptyFixedSafeString<64, 0x102c2a58u, 0x102c2a88u>);
BOTW_EXPORT(0x035bca70, &constructEmptyFixedSafeString<256, 0x102e93a0u, 0x102e93d0u>);
BOTW_EXPORT(0x0367bb98, &constructEmptyFixedSafeString<64, 0x10302bb8u, 0x10302be8u>);
BOTW_EXPORT(0x0377ab40, &constructEmptyFixedSafeString<128, 0x1031798cu, 0x103179bcu>);
BOTW_EXPORT(0x0378850c, &constructEmptyFixedSafeString<64, 0x10318b0cu, 0x10318b3cu>);
BOTW_EXPORT(0x037b3ee8, &constructEmptyFixedSafeString<16, 0x1031a0f8u, 0x1031a128u>);
BOTW_EXPORT(0x037caa7c, &constructEmptyFixedSafeString<256, 0x1031bd54u, 0x1031bd84u>);
BOTW_EXPORT(0x037cad5c, &constructEmptyFixedSafeString<64, 0x1031bcdcu, 0x1031bd0cu>);
BOTW_EXPORT(0x0383da88, &constructEmptyFixedSafeString<64, 0x10325174u, 0x103251a4u>);
BOTW_EXPORT(0x0388eebc, &constructEmptyFixedSafeString<64, 0x1032d58cu, 0x1032d5bcu>);
BOTW_EXPORT(0x0396ba64, &constructEmptyFixedSafeString<64, 0x103464b0u, 0x103464e0u>);
BOTW_EXPORT(0x039fe7b4, &constructEmptyFixedSafeString<64, 0x10355598u, 0x103555c8u>);

BOTW_EXPORT(0x02065014, &constructFormatFixedSafeStringVar<16, 0x1000a0a4u, 0x1000a13cu>);
BOTW_EXPORT(0x02065198, &constructFormatFixedSafeStringVar<64, 0x1000a03cu, 0x1000a174u>);
BOTW_EXPORT(0x02065330, &constructFormatFixedSafeStringVar<32, 0x10009fd4u, 0x1000a1acu>);
BOTW_EXPORT(0x020732c0, &constructFormatFixedSafeStringVar<32, 0x1000c254u, 0x1000c2ecu>);
BOTW_EXPORT(0x02105ed8, &constructFormatFixedSafeStringVar<128, 0x10021940u, 0x10021a00u>);
BOTW_EXPORT(0x0223a814, &constructFormatFixedSafeStringVar<32, 0x1005e5bcu, 0x1005e6a4u>);
BOTW_EXPORT(0x02242708, &constructFormatFixedSafeStringVar<64, 0x1005f97cu, 0x1005fa54u>);
BOTW_EXPORT(0x022b4b28, &constructFormatFixedSafeStringVar<64, 0x10072c40u, 0x10072dd8u>);
BOTW_EXPORT(0x022cf8e8, &constructFormatFixedSafeStringVar<64, 0x1007707cu, 0x10077134u>);
BOTW_EXPORT(0x02377134, &constructFormatFixedSafeStringVar<32, 0x10092b80u, 0x10092ce8u>);
BOTW_EXPORT(0x023c6418, &constructFormatFixedSafeStringVar<32, 0x100a16a4u, 0x100a178cu>);
BOTW_EXPORT(0x023ded4c, &constructFormatFixedSafeStringVar<64, 0x100a4f04u, 0x100a4fccu>);
BOTW_EXPORT(0x023dfd5c, &constructFormatFixedSafeStringVar<16, 0x100a53ccu, 0x100a5484u>);
BOTW_EXPORT(0x0243e844, &constructFormatFixedSafeStringVar<128, 0x100b55ecu, 0x100b5674u>);
BOTW_EXPORT(0x02490da4, &constructFormatFixedSafeStringVar<128, 0x100c2844u, 0x100c297cu>);
BOTW_EXPORT(0x024e4890, &constructFormatFixedSafeStringVar<128, 0x100cc25cu, 0x100cc2d4u>);
BOTW_EXPORT(0x0252b468, &constructFormatFixedSafeStringVar<64, 0x100d6a30u, 0x100d6b60u>);
BOTW_EXPORT(0x0263d79c, &constructFormatFixedSafeStringVar<64, 0x100fd704u, 0x100fd7bcu>);
BOTW_EXPORT(0x0265064c, &constructFormatFixedSafeStringVar<32, 0x100ffef8u, 0x100fffb0u>);
BOTW_EXPORT(0x026b2768, &constructFormatFixedSafeStringVar<256, 0x1010ef78u, 0x1010f020u>);
BOTW_EXPORT(0x026e8a34, &constructFormatFixedSafeStringVar<64, 0x10117560u, 0x10117680u>);
BOTW_EXPORT(0x027199ec, &constructFormatFixedSafeStringVar<16, 0x1011c2b0u, 0x1011c388u>);
BOTW_EXPORT(0x02722898, &constructFormatFixedSafeStringVar<32, 0x1011d9e8u, 0x1011dab0u>);
BOTW_EXPORT(0x02725518, &constructFormatFixedSafeStringVar<32, 0x1011dc90u, 0x1011dd58u>);
BOTW_EXPORT(0x02779948, &constructFormatFixedSafeStringVar<32, 0x1012a650u, 0x1012a728u>);
BOTW_EXPORT(0x02836034, &constructFormatFixedSafeStringVar<256, 0x10141614u, 0x1014168cu>);
BOTW_EXPORT(0x028e0544, &constructFormatFixedSafeStringVar<32, 0x1015a518u, 0x1015a5e0u>);
BOTW_EXPORT(0x028e06dc, &constructFormatFixedSafeStringVar<64, 0x1015a4b0u, 0x1015a618u>);
BOTW_EXPORT(0x02a14754, &constructFormatFixedSafeStringVar<128, 0x101871e8u, 0x10187250u>);
BOTW_EXPORT(0x02af7f00, &constructFormatFixedSafeStringVar<128, 0x101a8ef8u, 0x101a9060u>);
BOTW_EXPORT(0x02b431c0, &constructFormatFixedSafeStringVar<64, 0x101adec8u, 0x101adfd8u>);
BOTW_EXPORT(0x02b4bc7c, &constructFormatFixedSafeStringVar<256, 0x101ae984u, 0x101aeac4u>);
BOTW_EXPORT(0x02b59f84, &constructFormatFixedSafeStringVar<32, 0x101af6b4u, 0x101af794u>);
BOTW_EXPORT(0x02b7c6dc, &constructFormatFixedSafeStringVar<128, 0x101afe30u, 0x101aff48u>);
BOTW_EXPORT(0x02c0d40c, &constructFormatFixedSafeStringVar<128, 0x101bf5c0u, 0x101bf6b8u>);
BOTW_EXPORT(0x02c47dac, &constructFormatFixedSafeStringVar<64, 0x101c4db8u, 0x101c4e98u>);
BOTW_EXPORT(0x02c55c28, &constructFormatFixedSafeStringVar<64, 0x101c639cu, 0x101c6574u>);
BOTW_EXPORT(0x02c56538, &constructFormatFixedSafeStringVar<32, 0x101c6404u, 0x101c653cu>);
BOTW_EXPORT(0x02c566a8, &constructFormatFixedSafeStringVar<128, 0x101c630cu, 0x101c64d4u>);
BOTW_EXPORT(0x02d48ed4, &constructFormatFixedSafeStringVar<256, 0x101e43e8u, 0x101e44b0u>);
BOTW_EXPORT(0x02db47b4, &constructFormatFixedSafeStringVar<1024, 0x101e9c60u, 0x101e9cd8u>);
BOTW_EXPORT(0x02db4938, &constructFormatFixedSafeStringVar<128, 0x101e9b68u, 0x101e9d10u>);
BOTW_EXPORT(0x02db4abc, &constructFormatFixedSafeStringVar<256, 0x101e9af0u, 0x101e9d48u>);
BOTW_EXPORT(0x02db4e10, &constructFormatFixedSafeStringVar<512, 0x101e9d80u, 0x101e9de8u>);
BOTW_EXPORT(0x031583d4, &constructFormatFixedSafeStringVar<128, 0x102873fcu, 0x10287464u>);
BOTW_EXPORT(0x0316355c, &constructFormatFixedSafeStringVar<128, 0x10288f08u, 0x10288f70u>);
BOTW_EXPORT(0x031ae548, &constructFormatFixedSafeStringVar<128, 0x1028dd70u, 0x1028ddf8u>);
BOTW_EXPORT(0x033401b0, &constructFormatFixedSafeStringVar<128, 0x102b339cu, 0x102b3404u>);
BOTW_EXPORT(0x03340334, &constructFormatFixedSafeStringVar<32, 0x102b32ccu, 0x102b344cu>);
BOTW_EXPORT(0x03722aa8, &constructFormatFixedSafeStringVar<256, 0x1030be50u, 0x1030c0f8u>);
BOTW_EXPORT(0x0384ab04, &constructFormatFixedSafeStringVar<32, 0x10325dc8u, 0x10325f08u>);
BOTW_EXPORT(0x0384acdc, &constructFormatFixedSafeStringVar<128, 0x10325cf8u, 0x10325f80u>);

} // namespace sead

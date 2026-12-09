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
[[maybe_unused]] FixedSafeString<N>* constructFormatFixedSafeString(FixedSafeString<N>* self,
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

BOTW_EXPORT(0x02016d50, &constructFormatFixedSafeString<128, 0x10002fc8u, 0x10003098u>);
BOTW_EXPORT(0x02021b3c, &constructFormatFixedSafeString<512, 0x10004054u, 0x100040bcu>);
BOTW_EXPORT(0x0204dfec, &constructFormatFixedSafeString<128, 0x100080e4u, 0x100082e4u>);
BOTW_EXPORT(0x02054228, &constructFormatFixedSafeString<16, 0x10009034u, 0x1000919cu>);
BOTW_EXPORT(0x02057740, &constructFormatFixedSafeString<32, 0x10009ba8u, 0x10009c60u>);
BOTW_EXPORT(0x0205903c, &constructFormatFixedSafeString<64, 0x10009da8u, 0x10009e10u>);
BOTW_EXPORT(0x02e33170, &constructFormatFixedSafeString<32, 0x10212ffcu, 0x1021319cu>);
BOTW_EXPORT(0x02e43790, &constructFormatFixedSafeString<32, 0x10214180u, 0x10214498u>);
BOTW_EXPORT(0x02e43914, &constructFormatFixedSafeString<128, 0x10214270u, 0x102144d0u>);
BOTW_EXPORT(0x02e49e00, &constructFormatFixedSafeString<256, 0x10214f60u, 0x10215118u>);
BOTW_EXPORT(0x02e4a154, &constructFormatFixedSafeString<96, 0x10215150u, 0x102151b8u>);
BOTW_EXPORT(0x02e4a42c, &constructFormatFixedSafeString<64, 0x102150a0u, 0x10215240u>);
BOTW_EXPORT(0x02e6fee4, &constructFormatFixedSafeString<16, 0x102175c8u, 0x10217630u>);
BOTW_EXPORT(0x02e85ec8, &constructFormatFixedSafeString<32, 0x102181bcu, 0x10218254u>);
BOTW_EXPORT(0x02eac084, &constructFormatFixedSafeString<64, 0x10218dccu, 0x10219014u>);
BOTW_EXPORT(0x02eac21c, &constructFormatFixedSafeString<128, 0x10218eacu, 0x1021904cu>);
BOTW_EXPORT(0x02ed5c00, &constructFormatFixedSafeString<32, 0x1021dcd8u, 0x1021dd78u>);
BOTW_EXPORT(0x02ee7110, &constructFormatFixedSafeString<32, 0x1021e3f4u, 0x1021e6c4u>);
BOTW_EXPORT(0x02ee72c4, &constructFormatFixedSafeString<64, 0x1021e45cu, 0x1021e794u>);
BOTW_EXPORT(0x02f05244, &constructFormatFixedSafeString<64, 0x1022125cu, 0x1022146cu>);
BOTW_EXPORT(0x02f1546c, &constructFormatFixedSafeString<128, 0x102233ccu, 0x102234ccu>);
BOTW_EXPORT(0x02f157e8, &constructFormatFixedSafeString<5, 0x1022356cu, 0x102235d4u>);
BOTW_EXPORT(0x02f1edf4, &constructFormatFixedSafeString<64, 0x10225e64u, 0x10226014u>);
BOTW_EXPORT(0x02f2a9c0, &constructFormatFixedSafeString<16, 0x10227f5cu, 0x10227ffcu>);
BOTW_EXPORT(0x02f2cd78, &constructFormatFixedSafeString<64, 0x10228784u, 0x10228864u>);
BOTW_EXPORT(0x02f2db24, &constructFormatFixedSafeString<32, 0x10228cc8u, 0x10228d30u>);
BOTW_EXPORT(0x02f2fbe4, &constructFormatFixedSafeString<128, 0x10228e60u, 0x10228f40u>);
BOTW_EXPORT(0x02f3418c, &constructFormatFixedSafeString<16, 0x10229b14u, 0x10229c1cu>);
BOTW_EXPORT(0x02f3c118, &constructFormatFixedSafeString<64, 0x1022b23cu, 0x1022b314u>);
BOTW_EXPORT(0x02f43928, &constructFormatFixedSafeString<32, 0x1022ba40u, 0x1022bc58u>);
BOTW_EXPORT(0x02f43ac0, &constructFormatFixedSafeString<25, 0x1022bc28u, 0x1022bc90u>);
BOTW_EXPORT(0x02f4b2b0, &constructFormatFixedSafeString<8, 0x1022cc90u, 0x1022ce70u>);
BOTW_EXPORT(0x02f4b434, &constructFormatFixedSafeString<128, 0x1022cd60u, 0x1022cea8u>);
BOTW_EXPORT(0x02f5b058, &constructFormatFixedSafeString<64, 0x1022e374u, 0x1022e52cu>);
BOTW_EXPORT(0x02f5b1f0, &constructFormatFixedSafeString<16, 0x1022e444u, 0x1022e564u>);
BOTW_EXPORT(0x02f6d4d8, &constructFormatFixedSafeString<32, 0x1022f328u, 0x1022f5f0u>);
BOTW_EXPORT(0x02f6d670, &constructFormatFixedSafeString<64, 0x1022f390u, 0x1022f698u>);
BOTW_EXPORT(0x02f799b0, &constructFormatFixedSafeString<16, 0x10230fbcu, 0x1023116cu>);
BOTW_EXPORT(0x02f79b34, &constructFormatFixedSafeString<128, 0x10231024u, 0x102311a4u>);
BOTW_EXPORT(0x02f79d20, &constructFormatFixedSafeString<8, 0x10230eecu, 0x102311dcu>);
BOTW_EXPORT(0x02f79ea4, &constructFormatFixedSafeString<64, 0x10230f54u, 0x10231214u>);
BOTW_EXPORT(0x02f7a1f8, &constructFormatFixedSafeString<5, 0x1023124cu, 0x102312b4u>);
BOTW_EXPORT(0x02f7df8c, &constructFormatFixedSafeString<64, 0x10232a9cu, 0x10232b74u>);
BOTW_EXPORT(0x02f8cf4c, &constructFormatFixedSafeString<64, 0x102365d4u, 0x102366acu>);
BOTW_EXPORT(0x02f9a7ac, &constructFormatFixedSafeString<16, 0x10239decu, 0x10239ec4u>);
BOTW_EXPORT(0x02fb72f0, &constructFormatFixedSafeString<64, 0x10240da0u, 0x10240fa0u>);
BOTW_EXPORT(0x02fb7488, &constructFormatFixedSafeString<8, 0x10240d38u, 0x10240fd8u>);
BOTW_EXPORT(0x02fc62c8, &constructFormatFixedSafeString<256, 0x10242ae0u, 0x10242c50u>);
BOTW_EXPORT(0x02fc644c, &constructFormatFixedSafeString<32, 0x10242a78u, 0x10242c88u>);
BOTW_EXPORT(0x02fd7cdc, &constructFormatFixedSafeString<32, 0x102468e4u, 0x10246a24u>);
BOTW_EXPORT(0x02fdd85c, &constructFormatFixedSafeString<64, 0x10247904u, 0x10247a74u>);
BOTW_EXPORT(0x02ffcb44, &constructFormatFixedSafeString<32, 0x1024bd10u, 0x1024bee8u>);
BOTW_EXPORT(0x0301adc0, &constructFormatFixedSafeString<5, 0x102521a4u, 0x1025220cu>);
BOTW_EXPORT(0x030285f0, &constructFormatFixedSafeString<8, 0x10254490u, 0x102546d0u>);
BOTW_EXPORT(0x03028774, &constructFormatFixedSafeString<16, 0x10254560u, 0x10254708u>);
BOTW_EXPORT(0x030288f8, &constructFormatFixedSafeString<32, 0x102544f8u, 0x10254740u>);
BOTW_EXPORT(0x0302f1a8, &constructFormatFixedSafeString<8, 0x10255310u, 0x10255550u>);
BOTW_EXPORT(0x0302f32c, &constructFormatFixedSafeString<16, 0x102553e0u, 0x10255588u>);
BOTW_EXPORT(0x0302f4b0, &constructFormatFixedSafeString<32, 0x10255378u, 0x102555c0u>);
BOTW_EXPORT(0x0303d4d0, &constructFormatFixedSafeString<64, 0x10257620u, 0x102577c8u>);
BOTW_EXPORT(0x0303d668, &constructFormatFixedSafeString<16, 0x10257688u, 0x10257800u>);
BOTW_EXPORT(0x0305b848, &constructFormatFixedSafeString<64, 0x10259ba8u, 0x10259f78u>);
BOTW_EXPORT(0x0305b9e0, &constructFormatFixedSafeString<128, 0x10259c10u, 0x10259fb0u>);
BOTW_EXPORT(0x03065c00, &constructFormatFixedSafeString<64, 0x1025b490u, 0x1025b4f8u>);
BOTW_EXPORT(0x03070bc4, &constructFormatFixedSafeString<64, 0x1025c8ecu, 0x1025c954u>);
BOTW_EXPORT(0x0307f8e4, &constructFormatFixedSafeString<128, 0x1025cc00u, 0x1025ccb8u>);
BOTW_EXPORT(0x0307fa7c, &constructFormatFixedSafeString<16, 0x1025cb98u, 0x1025ccf0u>);
BOTW_EXPORT(0x0308cf10, &constructFormatFixedSafeString<16, 0x1025d870u, 0x1025d9b8u>);
BOTW_EXPORT(0x0308d094, &constructFormatFixedSafeString<128, 0x1025d6d0u, 0x1025da28u>);
BOTW_EXPORT(0x0308d22c, &constructFormatFixedSafeString<8, 0x1025d668u, 0x1025da60u>);
BOTW_EXPORT(0x03094a3c, &constructFormatFixedSafeString<64, 0x1025f0fcu, 0x1025f164u>);
BOTW_EXPORT(0x0310a0cc, &constructFormatFixedSafeString<256, 0x1027ec70u, 0x1027eeb0u>);
BOTW_EXPORT(0x031264d8, &constructFormatFixedSafeString<128, 0x10284020u, 0x10284088u>);
BOTW_EXPORT(0x0312f84c, &constructFormatFixedSafeString<32, 0x10284538u, 0x10284648u>);
BOTW_EXPORT(0x03170f34, &constructFormatFixedSafeString<512, 0x1028a980u, 0x1028a9e8u>);
BOTW_EXPORT(0x031710b8, &constructFormatFixedSafeString<64, 0x1028a918u, 0x1028aa20u>);
BOTW_EXPORT(0x03175d7c, &constructFormatFixedSafeString<128, 0x1028ab78u, 0x1028abf8u>);
BOTW_EXPORT(0x031a0680, &constructFormatFixedSafeString<1024, 0x1028c7a0u, 0x1028c808u>);
BOTW_EXPORT(0x031a6b68, &constructFormatFixedSafeString<256, 0x1028d248u, 0x1028d2b0u>);
BOTW_EXPORT(0x031ab324, &constructFormatFixedSafeString<256, 0x1028d6d8u, 0x1028d7b8u>);
BOTW_EXPORT(0x031ab4bc, &constructFormatFixedSafeString<128, 0x1028d740u, 0x1028d7f0u>);
BOTW_EXPORT(0x031b274c, &constructFormatFixedSafeString<64, 0x1028e73cu, 0x1028e7b4u>);
BOTW_EXPORT(0x031c5e68, &constructFormatFixedSafeString<512, 0x1028ff7cu, 0x1028ffe4u>);
BOTW_EXPORT(0x031c6000, &constructFormatFixedSafeString<256, 0x1028fe14u, 0x1029001cu>);
BOTW_EXPORT(0x031c6198, &constructFormatFixedSafeString<128, 0x1028fee4u, 0x10290054u>);
BOTW_EXPORT(0x031cd5f0, &constructFormatFixedSafeString<128, 0x10290cf0u, 0x10290e58u>);
BOTW_EXPORT(0x031cd788, &constructFormatFixedSafeString<256, 0x10290c38u, 0x10290e90u>);
BOTW_EXPORT(0x031e39a0, &constructFormatFixedSafeString<96, 0x10293574u, 0x102935dcu>);
BOTW_EXPORT(0x031e6504, &constructFormatFixedSafeString<128, 0x1029392cu, 0x102939b4u>);
BOTW_EXPORT(0x031e8368, &constructFormatFixedSafeString<128, 0x10293cd4u, 0x10293d5cu>);
BOTW_EXPORT(0x031ed30c, &constructFormatFixedSafeString<128, 0x10294200u, 0x102942a8u>);
BOTW_EXPORT(0x031f2ae8, &constructFormatFixedSafeString<128, 0x102949acu, 0x10294a74u>);
BOTW_EXPORT(0x031f4b50, &constructFormatFixedSafeString<128, 0x10294e54u, 0x10294efcu>);
BOTW_EXPORT(0x031f92f4, &constructFormatFixedSafeString<128, 0x10295ac4u, 0x10295b4cu>);
BOTW_EXPORT(0x032058a0, &constructFormatFixedSafeString<128, 0x10296958u, 0x10296af0u>);
BOTW_EXPORT(0x03259fcc, &constructFormatFixedSafeString<256, 0x10298f10u, 0x102991a8u>);
BOTW_EXPORT(0x03287c20, &constructFormatFixedSafeString<128, 0x102a1010u, 0x102a10a8u>);
BOTW_EXPORT(0x03297110, &constructFormatFixedSafeString<256, 0x102a2474u, 0x102a25bcu>);
BOTW_EXPORT(0x032ab358, &constructFormatFixedSafeString<16, 0x102a3908u, 0x102a3970u>);
BOTW_EXPORT(0x032f09f0, &constructFormatFixedSafeString<256, 0x102ab648u, 0x102ab7a8u>);
BOTW_EXPORT(0x03319f08, &constructFormatFixedSafeString<256, 0x102adf98u, 0x102ae040u>);
BOTW_EXPORT(0x0338badc, &constructFormatFixedSafeString<64, 0x102b70b0u, 0x102b7208u>);
BOTW_EXPORT(0x0338bc74, &constructFormatFixedSafeString<128, 0x102b7128u, 0x102b7240u>);
BOTW_EXPORT(0x033c1ec4, &constructFormatFixedSafeString<256, 0x102bb41cu, 0x102bb584u>);
BOTW_EXPORT(0x033c205c, &constructFormatFixedSafeString<128, 0x102bb484u, 0x102bb5bcu>);
BOTW_EXPORT(0x033c23c4, &constructFormatFixedSafeString<4, 0x102bb5f4u, 0x102bb65cu>);
BOTW_EXPORT(0x033c434c, &constructFormatFixedSafeString<1024, 0x102bbb28u, 0x102bbb90u>);
BOTW_EXPORT(0x033d3344, &constructFormatFixedSafeString<256, 0x102bbe28u, 0x102bbf50u>);
BOTW_EXPORT(0x033dec4c, &constructFormatFixedSafeString<64, 0x102bcf70u, 0x102bd0c0u>);
BOTW_EXPORT(0x033e5104, &constructFormatFixedSafeString<256, 0x102bdac4u, 0x102bdb6cu>);
BOTW_EXPORT(0x0340c0b4, &constructFormatFixedSafeString<1024, 0x102bfdb8u, 0x102bff58u>);
BOTW_EXPORT(0x0341b4ec, &constructFormatFixedSafeString<1024, 0x102c1074u, 0x102c1324u>);
BOTW_EXPORT(0x0341b670, &constructFormatFixedSafeString<256, 0x102c0e94u, 0x102c135cu>);
BOTW_EXPORT(0x0343f1d0, &constructFormatFixedSafeString<128, 0x102c5b44u, 0x102c5bbcu>);
BOTW_EXPORT(0x0343f368, &constructFormatFixedSafeString<8, 0x102c59ecu, 0x102c5bf4u>);
BOTW_EXPORT(0x0343f4ec, &constructFormatFixedSafeString<256, 0x102c5abcu, 0x102c5c2cu>);
BOTW_EXPORT(0x0343f684, &constructFormatFixedSafeString<64, 0x102c5a54u, 0x102c5c64u>);
BOTW_EXPORT(0x03442a10, &constructFormatFixedSafeString<128, 0x102c696cu, 0x102c69d4u>);
BOTW_EXPORT(0x03442b94, &constructFormatFixedSafeString<32, 0x102c6814u, 0x102c6a0cu>);
BOTW_EXPORT(0x034c4f04, &constructFormatFixedSafeString<256, 0x102cc3bcu, 0x102cc4a4u>);
BOTW_EXPORT(0x034c50f0, &constructFormatFixedSafeString<128, 0x102cc344u, 0x102cc4dcu>);
BOTW_EXPORT(0x034c8214, &constructFormatFixedSafeString<32, 0x102cc72cu, 0x102cc794u>);
BOTW_EXPORT(0x034ef7c0, &constructFormatFixedSafeString<256, 0x102cf9ecu, 0x102cfabcu>);
BOTW_EXPORT(0x034f204c, &constructFormatFixedSafeString<32, 0x102cfcdcu, 0x102cfd84u>);
BOTW_EXPORT(0x034f23b4, &constructFormatFixedSafeString<16, 0x102cfdbcu, 0x102cfe24u>);
BOTW_EXPORT(0x034f38e0, &constructFormatFixedSafeString<256, 0x102cfec4u, 0x102d00bcu>);
BOTW_EXPORT(0x034f96e8, &constructFormatFixedSafeString<256, 0x102d0248u, 0x102d0488u>);
BOTW_EXPORT(0x03521690, &constructFormatFixedSafeString<32, 0x102d6cc4u, 0x102d6d5cu>);
BOTW_EXPORT(0x0352e574, &constructFormatFixedSafeString<32, 0x102d85b4u, 0x102d88a4u>);
BOTW_EXPORT(0x0353b010, &constructFormatFixedSafeString<32, 0x102db094u, 0x102db14cu>);
BOTW_EXPORT(0x0354655c, &constructFormatFixedSafeString<64, 0x102db8e0u, 0x102dba18u>);
BOTW_EXPORT(0x035466f4, &constructFormatFixedSafeString<32, 0x102db878u, 0x102dba50u>);
BOTW_EXPORT(0x0354c39c, &constructFormatFixedSafeString<16, 0x102dffe0u, 0x102e0048u>);
BOTW_EXPORT(0x03554a90, &constructFormatFixedSafeString<64, 0x102e1294u, 0x102e130cu>);
BOTW_EXPORT(0x0358f33c, &constructFormatFixedSafeString<256, 0x102e5ff4u, 0x102e60e4u>);
BOTW_EXPORT(0x0358f4d4, &constructFormatFixedSafeString<64, 0x102e607cu, 0x102e611cu>);
BOTW_EXPORT(0x035de4a0, &constructFormatFixedSafeString<32, 0x102eeaf0u, 0x102eeb98u>);
BOTW_EXPORT(0x035e0650, &constructFormatFixedSafeString<32, 0x102eefc4u, 0x102ef13cu>);
BOTW_EXPORT(0x035e60a0, &constructFormatFixedSafeString<128, 0x102ef7dcu, 0x102ef914u>);
BOTW_EXPORT(0x035e7b30, &constructFormatFixedSafeString<64, 0x102f14e8u, 0x102f1590u>);
BOTW_EXPORT(0x035e8bac, &constructFormatFixedSafeString<64, 0x102f1a34u, 0x102f1adcu>);
BOTW_EXPORT(0x035e9a58, &constructFormatFixedSafeString<32, 0x102f1de8u, 0x102f1e90u>);
BOTW_EXPORT(0x035eb0b4, &constructFormatFixedSafeString<64, 0x102f226cu, 0x102f2314u>);
BOTW_EXPORT(0x035f1cb4, &constructFormatFixedSafeString<16, 0x102f3d2cu, 0x102f3d94u>);
BOTW_EXPORT(0x035f5f04, &constructFormatFixedSafeString<64, 0x102f56a4u, 0x102f576cu>);
BOTW_EXPORT(0x035fc554, &constructFormatFixedSafeString<128, 0x102f71e4u, 0x102f72acu>);
BOTW_EXPORT(0x03608770, &constructFormatFixedSafeString<64, 0x102f8fb4u, 0x102f90d4u>);
BOTW_EXPORT(0x03615e4c, &constructFormatFixedSafeString<64, 0x102fac84u, 0x102faeacu>);
BOTW_EXPORT(0x03615fe4, &constructFormatFixedSafeString<16, 0x102fada4u, 0x102faf1cu>);
BOTW_EXPORT(0x0361e6ac, &constructFormatFixedSafeString<64, 0x102fc424u, 0x102fc48cu>);
BOTW_EXPORT(0x03622470, &constructFormatFixedSafeString<128, 0x102fca48u, 0x102fcab0u>);
BOTW_EXPORT(0x036238e8, &constructFormatFixedSafeString<128, 0x102fcb90u, 0x102fcbf8u>);
BOTW_EXPORT(0x03628f0c, &constructFormatFixedSafeString<128, 0x102fd2d4u, 0x102fd33cu>);
BOTW_EXPORT(0x036314c4, &constructFormatFixedSafeString<256, 0x102fdf08u, 0x102fdfe0u>);
BOTW_EXPORT(0x0367b1ec, &constructFormatFixedSafeString<128, 0x10302c40u, 0x10302d40u>);
BOTW_EXPORT(0x036ddad4, &constructFormatFixedSafeString<260, 0x103064f0u, 0x10306558u>);
BOTW_EXPORT(0x036ef770, &constructFormatFixedSafeString<1024, 0x10306bf0u, 0x10306c58u>);
BOTW_EXPORT(0x03701fe4, &constructFormatFixedSafeString<256, 0x1030a2c4u, 0x1030a3d4u>);
BOTW_EXPORT(0x0377e920, &constructFormatFixedSafeString<128, 0x10317f80u, 0x10318018u>);
BOTW_EXPORT(0x0377eaac, &constructFormatFixedSafeString<32, 0x10317f08u, 0x10318050u>);
BOTW_EXPORT(0x03788250, &constructFormatFixedSafeString<128, 0x10318b94u, 0x10318c7cu>);
BOTW_EXPORT(0x0378995c, &constructFormatFixedSafeString<128, 0x103194dcu, 0x10319544u>);
BOTW_EXPORT(0x037b414c, &constructFormatFixedSafeString<128, 0x1031a1a0u, 0x1031a320u>);
BOTW_EXPORT(0x037b42e4, &constructFormatFixedSafeString<16, 0x1031a0f8u, 0x1031a368u>);
BOTW_EXPORT(0x037ca664, &constructFormatFixedSafeString<128, 0x1031bdbcu, 0x1031bfccu>);
BOTW_EXPORT(0x037ca7fc, &constructFormatFixedSafeString<256, 0x1031bd54u, 0x1031c004u>);
BOTW_EXPORT(0x037d5f64, &constructFormatFixedSafeString<128, 0x1031d464u, 0x1031d4ccu>);
BOTW_EXPORT(0x037dff80, &constructFormatFixedSafeString<128, 0x1031e598u, 0x1031e620u>);
BOTW_EXPORT(0x037e437c, &constructFormatFixedSafeString<128, 0x1031e878u, 0x1031e928u>);
BOTW_EXPORT(0x037e4514, &constructFormatFixedSafeString<256, 0x1031e810u, 0x1031e960u>);
BOTW_EXPORT(0x037e487c, &constructFormatFixedSafeString<512, 0x1031e998u, 0x1031ea00u>);
BOTW_EXPORT(0x037e7774, &constructFormatFixedSafeString<512, 0x1031f088u, 0x1031f0f0u>);
BOTW_EXPORT(0x037e88ac, &constructFormatFixedSafeString<256, 0x1031f38cu, 0x1031f3f4u>);
BOTW_EXPORT(0x037f3768, &constructFormatFixedSafeString<256, 0x1031f5dcu, 0x1031f8d4u>);
BOTW_EXPORT(0x037f39e8, &constructFormatFixedSafeString<128, 0x1031f6d4u, 0x1031f944u>);
BOTW_EXPORT(0x037fb2ac, &constructFormatFixedSafeString<256, 0x10320030u, 0x10320218u>);
BOTW_EXPORT(0x037fb614, &constructFormatFixedSafeString<512, 0x10320250u, 0x103202b8u>);
BOTW_EXPORT(0x03809550, &constructFormatFixedSafeString<64, 0x10321074u, 0x103211d4u>);
BOTW_EXPORT(0x0380a9a8, &constructFormatFixedSafeString<32, 0x1032131cu, 0x103213ecu>);
BOTW_EXPORT(0x03813f64, &constructFormatFixedSafeString<64, 0x10321bf4u, 0x10321cd4u>);
BOTW_EXPORT(0x038140fc, &constructFormatFixedSafeString<256, 0x10321c5cu, 0x10321d0cu>);
BOTW_EXPORT(0x0381db4c, &constructFormatFixedSafeString<32, 0x10322608u, 0x103226d8u>);
BOTW_EXPORT(0x0382d92c, &constructFormatFixedSafeString<128, 0x10323774u, 0x10323934u>);
BOTW_EXPORT(0x0382dac4, &constructFormatFixedSafeString<32, 0x10323844u, 0x1032396cu>);
BOTW_EXPORT(0x0383d7f4, &constructFormatFixedSafeString<128, 0x103251dcu, 0x103252acu>);
BOTW_EXPORT(0x0384c6a8, &constructFormatFixedSafeString<128, 0x10326650u, 0x103266b8u>);
BOTW_EXPORT(0x03873974, &constructFormatFixedSafeString<128, 0x1032a938u, 0x1032a9b0u>);
BOTW_EXPORT(0x03877a20, &constructFormatFixedSafeString<128, 0x1032abd0u, 0x1032ac48u>);
BOTW_EXPORT(0x03879500, &constructFormatFixedSafeString<128, 0x1032acf0u, 0x1032ad58u>);
BOTW_EXPORT(0x0387ce40, &constructFormatFixedSafeString<256, 0x1032b0e0u, 0x1032b158u>);
BOTW_EXPORT(0x0388225c, &constructFormatFixedSafeString<128, 0x1032b970u, 0x1032ba08u>);
BOTW_EXPORT(0x03898cb4, &constructFormatFixedSafeString<32, 0x1032e338u, 0x1032e408u>);
BOTW_EXPORT(0x0389a594, &constructFormatFixedSafeString<32, 0x1032ecb0u, 0x1032ed18u>);
BOTW_EXPORT(0x0389c2d8, &constructFormatFixedSafeString<32, 0x1032f014u, 0x1032f07cu>);
BOTW_EXPORT(0x038a4dcc, &constructFormatFixedSafeString<1024, 0x1032fc44u, 0x1032fcacu>);
BOTW_EXPORT(0x038a66c0, &constructFormatFixedSafeString<1024, 0x1032ffc8u, 0x10330030u>);
BOTW_EXPORT(0x038a7dd0, &constructFormatFixedSafeString<1024, 0x103301c8u, 0x103302a8u>);
BOTW_EXPORT(0x038b02a4, &constructFormatFixedSafeString<32, 0x10330b38u, 0x10330c48u>);
BOTW_EXPORT(0x038b56dc, &constructFormatFixedSafeString<256, 0x1033131cu, 0x103313a4u>);
BOTW_EXPORT(0x038cc35c, &constructFormatFixedSafeString<128, 0x103324e0u, 0x10332548u>);
BOTW_EXPORT(0x038d2adc, &constructFormatFixedSafeString<4, 0x10332850u, 0x103328b8u>);
BOTW_EXPORT(0x038d5d30, &constructFormatFixedSafeString<32, 0x1033302cu, 0x10333094u>);
BOTW_EXPORT(0x038e6690, &constructFormatFixedSafeString<128, 0x10334498u, 0x10334500u>);
BOTW_EXPORT(0x03939f64, &constructFormatFixedSafeString<64, 0x1033c510u, 0x1033c620u>);
BOTW_EXPORT(0x0393c8fc, &constructFormatFixedSafeString<32, 0x1033dc60u, 0x1033dd70u>);
BOTW_EXPORT(0x0393dff4, &constructFormatFixedSafeString<64, 0x1033e51cu, 0x1033e5c4u>);
BOTW_EXPORT(0x03945ea0, &constructFormatFixedSafeString<128, 0x1033f4c4u, 0x1033f52cu>);
BOTW_EXPORT(0x03978cd0, &constructFormatFixedSafeString<32, 0x10348050u, 0x103480b8u>);
BOTW_EXPORT(0x0398b858, &constructFormatFixedSafeString<1024, 0x1034a274u, 0x1034a2dcu>);
BOTW_EXPORT(0x039a250c, &constructFormatFixedSafeString<1024, 0x1034b708u, 0x1034b770u>);
BOTW_EXPORT(0x039bad18, &constructFormatFixedSafeString<64, 0x1034c990u, 0x1034ca90u>);
BOTW_EXPORT(0x039bb268, &constructFormatFixedSafeString<32, 0x1034c928u, 0x1034cb98u>);
BOTW_EXPORT(0x039bb3fc, &constructFormatFixedSafeString<256, 0x1034c9f8u, 0x1034cbd0u>);
BOTW_EXPORT(0x039c8c54, &constructFormatFixedSafeString<260, 0x103507d4u, 0x10350a24u>);
BOTW_EXPORT(0x039e1754, &constructFormatFixedSafeString<32, 0x10353084u, 0x1035311cu>);
BOTW_EXPORT(0x03a14e1c, &constructFormatFixedSafeString<1024, 0x10357e1cu, 0x10357eb4u>);
BOTW_EXPORT(0x03a474ac, &constructFormatFixedSafeString<256, 0x1035e00cu, 0x1035e074u>);
BOTW_EXPORT(0x03a8fac8, &constructFormatFixedSafeString<32, 0x10362c5cu, 0x10362f24u>);
BOTW_EXPORT(0x03a8feec, &constructFormatFixedSafeString<260, 0x10362e4cu, 0x10362eecu>);
BOTW_EXPORT(0x03a94940, &constructFormatFixedSafeString<1024, 0x10364098u, 0x10364100u>);
BOTW_EXPORT(0x03ac987c, &constructFormatFixedSafeString<32, 0x1036a314u, 0x1036a44cu>);
BOTW_EXPORT(0x03ad3bdc, &constructFormatFixedSafeString<1024, 0x1036c820u, 0x1036c888u>);
BOTW_EXPORT(0x03af1704, &constructFormatFixedSafeString<1024, 0x1036e2b8u, 0x1036e3b8u>);
BOTW_EXPORT(0x03b304a4, &constructFormatFixedSafeString<16, 0x10372eecu, 0x10372f54u>);
BOTW_EXPORT(0x03b30628, &constructFormatFixedSafeString<256, 0x10372dd4u, 0x10372f8cu>);
BOTW_EXPORT(0x03b36de8, &constructFormatFixedSafeString<64, 0x1037441cu, 0x1037451cu>);
BOTW_EXPORT(0x03b36f6c, &constructFormatFixedSafeString<32, 0x103743b4u, 0x10374664u>);
BOTW_EXPORT(0x03b3e41c, &constructFormatFixedSafeString<1024, 0x10374e0cu, 0x10374e84u>);
BOTW_EXPORT(0x03b55710, &constructFormatFixedSafeString<1024, 0x103a4decu, 0x103a4e64u>);

} // namespace sead

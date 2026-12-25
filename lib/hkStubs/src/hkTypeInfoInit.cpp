// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "hkClass.h"

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kHkTypeInfoFinishAddr = 0x0420ce94u;
#endif

struct HkTypeInfoBlock {
    be<u32> mName;
    be<u32> mTypeName;
    be<u32> mFinishFn;
    be<u32> mCleanupFn;
    be<u32> mClassPtr;
    be<u32> mSize;
};
BOTW_CHECK_SIZE(HkTypeInfoBlock, 0x18);

template <u32 ClassAddr, u32 NameAddr, u32 ParentAddr, u32 Size, u32 TypeInfoAddr, u32 TypeNameAddr,
          u32 FinishFnAddr, u32 CleanupFnAddr, u32 ClassPtrAddr, u32 MembersAddr = 0,
          u32 NumMembers = 0, u32 Version = 0>
[[maybe_unused]] void initHkTypeInfo() {
#if BOTW_GUEST_LAYOUT
    hk::registerHkClass(ClassAddr, NameAddr, ParentAddr, Size, 0u, 0u, 0u, 0u, MembersAddr,
                        NumMembers, 0u, 0u, 0u, Version);
    const u32 result = botw::abi::call<u32>(kHkTypeInfoFinishAddr, ClassPtrAddr);
    auto* info = botw::guest_to_host<HkTypeInfoBlock>(TypeInfoAddr);
    info->mName = NameAddr;
    info->mTypeName = TypeNameAddr;
    info->mFinishFn = FinishFnAddr;
    info->mCleanupFn = CleanupFnAddr;
    info->mClassPtr = result;
    info->mSize = Size;
#else
    (void)ClassAddr;
    (void)NameAddr;
    (void)ParentAddr;
    (void)Size;
    (void)TypeInfoAddr;
    (void)TypeNameAddr;
    (void)FinishFnAddr;
    (void)CleanupFnAddr;
    (void)ClassPtrAddr;
#endif
}

template <u32 ClassAddr, u32 NameAddr, u32 ParentAddr, u32 Size, u32 MembersAddr = 0,
          u32 NumMembers = 0, u32 Version = 0>
[[maybe_unused]] void initHkClassOnly() {
#if BOTW_GUEST_LAYOUT
    hk::registerHkClass(ClassAddr, NameAddr, ParentAddr, Size, 0u, 0u, 0u, 0u, MembersAddr,
                        NumMembers, 0u, 0u, 0u, Version);
#else
    (void)ClassAddr;
    (void)NameAddr;
    (void)ParentAddr;
    (void)Size;
#endif
}

} // namespace

BOTW_EXPORT(0x03ce2164,
            &initHkTypeInfo<0x105b891cu, 0x103ed524u, 0x105bacb4u, 32u, 0x105b894cu, 0x103ed538u,
                            0x03ce2110u, 0x03ce2144u, 0x103ed584u, 0x103ed554u, 2u, 1u>);
BOTW_EXPORT(0x03ce5410,
            &initHkTypeInfo<0x105b8a84u, 0x103edc3cu, 0x105bacb4u, 128u, 0x105b8ab4u, 0x103edc4cu,
                            0x03ce5384u, 0x03ce53fcu, 0x103edc9cu, 0x103edd30u, 8u, 3u>);
BOTW_EXPORT(0x03ceb478,
            &initHkTypeInfo<0x105b8d6cu, 0x103ef2c4u, 0x105bacb4u, 20u, 0x105b8d9cu, 0x103ef2e0u,
                            0x03ceb3ecu, 0x03ceb464u, 0x103ef298u, 0x103ef31cu, 3u>);
BOTW_EXPORT(0x03cefe48,
            &initHkTypeInfo<0x105b8e74u, 0x103ef8a4u, 0x105bacb4u, 56u, 0x105b8ea4u, 0x103ef8b8u,
                            0x03cefd44u, 0x03cefe34u, 0x103ef880u, 0x103ef914u, 6u, 1u>);
BOTW_EXPORT(0x03e5ad74,
            &initHkTypeInfo<0x105b9210u, 0x103f38e0u, 0x105bacb4u, 44u, 0x105b9240u, 0x103f38f8u,
                            0x03e5ac80u, 0x03e5ad60u, 0x103f3940u, 0x103f39acu, 3u, 1u>);
BOTW_EXPORT(0x03e5ca20,
            &initHkTypeInfo<0x105b9258u, 0x103f3a48u, 0x105bacb4u, 72u, 0x105b9288u, 0x103f3a5cu,
                            0x03e5c8d0u, 0x03e5ca0cu, 0x103f3a24u, 0x103f3af4u, 6u>);
BOTW_EXPORT(0x03e5d13c,
            &initHkTypeInfo<0x105b92a0u, 0x103f3c30u, 0x105bacb4u, 24u, 0x105b92d0u, 0x103f3c4cu,
                            0x03e5d080u, 0x03e5d128u, 0x103f3c04u, 0x103f3c70u, 2u>);
BOTW_EXPORT(0x03e5d3ac,
            &initHkTypeInfo<0x105b92e8u, 0x103f3dbcu, 0x105b93a8u, 20u, 0x105b9318u, 0x103f3dd0u,
                            0x03e5d308u, 0x03e5d398u, 0x103f3d98u, 0x103f3e04u, 3u>);
BOTW_EXPORT(0x03e5d61c,
            &initHkTypeInfo<0x105b9330u, 0x103f3ef4u, 0x105b94f8u, 20u, 0x105b9360u, 0x103f3f14u,
                            0x03e5d578u, 0x03e5d608u, 0x103f3ec4u, 0x103f3f5cu, 3u>);
BOTW_EXPORT(0x03e5fae0,
            &initHkTypeInfo<0x105b9660u, 0x103f56e0u, 0x105bacb4u, 68u, 0x105b9690u, 0x103f56f8u,
                            0x03e5f998u, 0x03e5fac0u, 0x103f5748u, 0x103f57a0u, 5u, 1u>);
BOTW_EXPORT(0x03e60a24,
            &initHkTypeInfo<0x105b9768u, 0x103f5aa8u, 0x105bacb4u, 96u, 0x105b9798u, 0x103f5abcu,
                            0x03e60988u, 0x03e60a10u, 0x103f5b08u, 0x103f5b70u, 5u, 2u>);
BOTW_EXPORT(0x03f72594,
            &initHkTypeInfo<0x105bab64u, 0x103fc0d4u, 0x105bacb4u, 48u, 0x105bab94u, 0x103fc0e8u,
                            0x03f72540u, 0x03f72574u, 0x103fc0b0u, 0x103fc134u, 4u>);
BOTW_EXPORT(0x03f745b8,
            &initHkTypeInfo<0x105bacb4u, 0x103fc1d0u, 0x105bb544u, 8u, 0x105bace4u, 0x103fc1e4u,
                            0x03f7458cu, 0x03f745a4u, 0x103fe8d4u, 0x103fc1f8u, 1u>);
BOTW_EXPORT(0x03faf9a4,
            &initHkTypeInfo<0x105bb6f4u, 0x103ff39cu, 0x105bacb4u, 16u, 0x105bb724u, 0x103ff3b0u,
                            0x03faf95cu, 0x03faf990u, 0x103ff378u, 0x103ff3ccu, 2u, 1u>);
BOTW_EXPORT(0x04161440,
            &initHkTypeInfo<0x105c9b28u, 0x1040e528u, 0x105bacb4u, 24u, 0x105c9b58u, 0x1040e538u,
                            0x04161394u, 0x04161420u, 0x104115c0u, 0x1040e550u, 2u>);
BOTW_EXPORT(0x041c41dc,
            &initHkTypeInfo<0x105c9ce0u, 0x10411becu, 0x105bacb4u, 76u, 0x105c9d10u, 0x10411bfcu,
                            0x041c40a0u, 0x041c41c8u, 0x10411c3cu, 0x10411cd0u, 7u, 5u>);
BOTW_EXPORT(0x041c6694,
            &initHkTypeInfo<0x105c9d70u, 0x104120b8u, 0x105bacb4u, 112u, 0x105c9da0u, 0x104120c8u,
                            0x041c65b8u, 0x041c6674u, 0x10412110u, 0x1041215cu, 4u, 2u>);
BOTW_EXPORT(0x041c6d1c,
            &initHkTypeInfo<0x105c9e48u, 0x10412344u, 0x105bacb4u, 20u, 0x105c9e78u, 0x10412354u,
                            0x041c6c70u, 0x041c6d08u, 0x1041239cu, 0x104123dcu, 3u, 1u>);
BOTW_EXPORT(0x041c6f54,
            &initHkTypeInfo<0x105c9e90u, 0x10412424u, 0x105bacb4u, 32u, 0x105c9ec0u, 0x10412438u,
                            0x041c6e88u, 0x041c6f40u, 0x1041248cu, 0x104124d0u, 4u, 1u>);
BOTW_EXPORT(0x041c92b8,
            &initHkTypeInfo<0x105ca238u, 0x10413030u, 0x105bacb4u, 20u, 0x105ca268u, 0x10413048u,
                            0x041c9218u, 0x041c92a4u, 0x104130a8u, 0x10413090u, 1u, 2u>);
BOTW_EXPORT(0x041c998c,
            &initHkTypeInfo<0x105ca2c8u, 0x10413168u, 0x105bacb4u, 20u, 0x105ca2f8u, 0x1041317cu,
                            0x041c98ecu, 0x041c9978u, 0x1041198cu, 0x10413190u, 1u, 2u>);
BOTW_EXPORT(0x041c9c68,
            &initHkTypeInfo<0x105ca358u, 0x104132c0u, 0x105bacb4u, 80u, 0x105ca388u, 0x104132ccu,
                            0x041c9bf8u, 0x041c9c54u, 0x1041332cu, 0x10413354u, 7u, 1u>);
BOTW_EXPORT(0x041cc13c,
            &initHkTypeInfo<0x105ca598u, 0x10414168u, 0x105ca2c8u, 36u, 0x105ca5c8u, 0x1041417cu,
                            0x041cc00cu, 0x041cc128u, 0x104141fcu, 0x104141ccu, 2u>);
BOTW_EXPORT(0x041cc544,
            &initHkTypeInfo<0x105ca5e0u, 0x10414230u, 0x105bacb4u, 32u, 0x105ca610u, 0x10414248u,
                            0x041cc474u, 0x041cc530u, 0x104142d4u, 0x104142a4u, 2u, 1u>);
BOTW_EXPORT(0x041cd06c,
            &initHkTypeInfo<0x105ca700u, 0x104144d8u, 0x105bacb4u, 32u, 0x105ca730u, 0x104144f0u,
                            0x041ccf9cu, 0x041cd058u, 0x10414578u, 0x10414548u, 2u, 1u>);
BOTW_EXPORT(0x0421c92c,
            &initHkTypeInfo<0x105cb79cu, 0x1041c3e0u, 0x105cb76cu, 132u, 0x105cb7ccu, 0x1041c408u,
                            0x0421c6a8u, 0x0421c918u, 0x103f0cf0u, 0x1041c430u, 2u, 1u>);
BOTW_EXPORT(0x0421cc78,
            &initHkTypeInfo<0x105cb7e4u, 0x1041c480u, 0x105cb76cu, 132u, 0x105cb814u, 0x1041c4a8u,
                            0x0421c9f4u, 0x0421cc64u, 0x103f0ed0u, 0x1041c4d0u, 2u, 1u>);
BOTW_EXPORT(0x0421cfc4,
            &initHkTypeInfo<0x105cb82cu, 0x1041c520u, 0x105cb76cu, 132u, 0x105cb85cu, 0x1041c548u,
                            0x0421cd40u, 0x0421cfb0u, 0x103f1078u, 0x1041c570u, 2u, 1u>);
BOTW_EXPORT(0x0421d310,
            &initHkTypeInfo<0x105cb874u, 0x1041c5c0u, 0x105cb76cu, 132u, 0x105cb8a4u, 0x1041c5e4u,
                            0x0421d08cu, 0x0421d2fcu, 0x103f11b4u, 0x1041c614u, 2u, 1u>);
BOTW_EXPORT(0x0421d6c0,
            &initHkTypeInfo<0x105cb8ecu, 0x1041c71cu, 0x105cb8bcu, 128u, 0x105cb91cu, 0x1041c738u,
                            0x0421d44cu, 0x0421d6acu, 0x103f1390u, 0x1041c754u, 2u, 1u>);
BOTW_EXPORT(0x0421d9fc,
            &initHkTypeInfo<0x105cb934u, 0x1041c7a4u, 0x105cb8bcu, 128u, 0x105cb964u, 0x1041c7c4u,
                            0x0421d788u, 0x0421d9e8u, 0x103f1620u, 0x1041c7e4u, 2u, 1u>);
BOTW_EXPORT(0x0421dd38,
            &initHkTypeInfo<0x105cb97cu, 0x1041c834u, 0x105cb8bcu, 128u, 0x105cb9acu, 0x1041c850u,
                            0x0421dac4u, 0x0421dd24u, 0x103f1850u, 0x1041c870u, 2u, 1u>);
BOTW_EXPORT(0x0421e074,
            &initHkTypeInfo<0x105cb9c4u, 0x1041c8c0u, 0x105cb8bcu, 128u, 0x105cb9f4u, 0x1041c8dcu,
                            0x0421de00u, 0x0421e060u, 0x103f19c4u, 0x1041c900u, 2u, 1u>);
BOTW_EXPORT(0x0421e4d0,
            &initHkTypeInfo<0x105cba0cu, 0x1041ca18u, 0x105b8afcu, 80u, 0x105cba3cu, 0x1041ca28u,
                            0x0421e3fcu, 0x0421e4bcu, 0x1041cae4u, 0x1041cb30u, 5u, 1u>);
BOTW_EXPORT(0x04220218,
            &initHkTypeInfo<0x105cbcc4u, 0x1041d11cu, 0x105b8afcu, 256u, 0x105cbcf4u, 0x1041d134u,
                            0x042200c8u, 0x04220204u, 0x1041d0f4u, 0x1041d22cu, 9u>);
BOTW_EXPORT(0x0422260c,
            &initHkTypeInfo<0x105cbd0cu, 0x1041d42cu, 0x105b8afcu, 160u, 0x105cbd3cu, 0x1041d448u,
                            0x04222504u, 0x042225f8u, 0x1041d400u, 0x1041d528u, 7u, 1u>);
BOTW_EXPORT(0x0422318c,
            &initHkTypeInfo<0x105cbd54u, 0x1041d704u, 0x105b8afcu, 208u, 0x105cbd84u, 0x1041d71cu,
                            0x04223084u, 0x04223178u, 0x1041d6dcu, 0x1041d7e0u, 5u>);
BOTW_EXPORT(0x042233c0,
            &initHkTypeInfo<0x105cbd9cu, 0x1041d858u, 0x105b8accu, 40u, 0x105cbdccu, 0x1041d870u,
                            0x042232c8u, 0x042233acu, 0x103f1a80u, 0x1041d8ecu, 6u>);
BOTW_EXPORT(0x042235b4,
            &initHkTypeInfo<0x105cbde4u, 0x1041d97cu, 0x105b8accu, 40u, 0x105cbe14u, 0x1041d99cu,
                            0x04223484u, 0x042235a0u, 0x103f1b40u, 0x1041da18u, 5u, 1u>);
BOTW_EXPORT(0x04223a14,
            &initHkTypeInfo<0x105cbebcu, 0x1041dc08u, 0x105b8accu, 68u, 0x105cbeecu, 0x1041dc20u,
                            0x04223904u, 0x04223a00u, 0x103f1cd8u, 0x1041dc70u, 3u>);
BOTW_EXPORT(0x04225738,
            &initHkTypeInfo<0x105cc63cu, 0x1041f360u, 0x105cc60cu, 196u, 0x105cc66cu, 0x1041f388u,
                            0x04225400u, 0x04225724u, 0x103f1f2cu, 0x1041f3b0u, 2u, 1u>);
BOTW_EXPORT(0x04225b38,
            &initHkTypeInfo<0x105cc684u, 0x1041f400u, 0x105cc60cu, 196u, 0x105cc6b4u, 0x1041f42cu,
                            0x04225800u, 0x04225b24u, 0x103f2118u, 0x1041f458u, 2u, 1u>);
BOTW_EXPORT(0x04225f38,
            &initHkTypeInfo<0x105cc6ccu, 0x1041f4a8u, 0x105cc60cu, 196u, 0x105cc6fcu, 0x1041f4d0u,
                            0x04225c00u, 0x04225f24u, 0x103f22d4u, 0x1041f4fcu, 2u, 1u>);
BOTW_EXPORT(0x04226338,
            &initHkTypeInfo<0x105cc714u, 0x1041f54cu, 0x105cc60cu, 196u, 0x105cc744u, 0x1041f574u,
                            0x04226000u, 0x04226324u, 0x103f2428u, 0x1041f5a4u, 2u, 1u>);
BOTW_EXPORT(0x042267a0,
            &initHkTypeInfo<0x105cc78cu, 0x1041f6e0u, 0x105cc75cu, 188u, 0x105cc7bcu, 0x1041f700u,
                            0x04226474u, 0x0422678cu, 0x103f2618u, 0x1041f720u, 2u, 1u>);
BOTW_EXPORT(0x04226b94,
            &initHkTypeInfo<0x105cc7d4u, 0x1041f770u, 0x105cc75cu, 188u, 0x105cc804u, 0x1041f790u,
                            0x04226868u, 0x04226b80u, 0x103f28b8u, 0x1041f7b0u, 2u, 1u>);
BOTW_EXPORT(0x04226f88,
            &initHkTypeInfo<0x105cc81cu, 0x1041f800u, 0x105cc75cu, 188u, 0x105cc84cu, 0x1041f820u,
                            0x04226c5cu, 0x04226f74u, 0x103f2af8u, 0x1041f840u, 2u, 1u>);
BOTW_EXPORT(0x0422737c,
            &initHkTypeInfo<0x105cc864u, 0x1041f890u, 0x105cc75cu, 188u, 0x105cc894u, 0x1041f8acu,
                            0x04227050u, 0x04227368u, 0x103f2c84u, 0x1041f8d4u, 2u, 1u>);
BOTW_EXPORT(0x04227554,
            &initHkTypeInfo<0x105cc8acu, 0x1041f914u, 0x105b8accu, 68u, 0x105cc8dcu, 0x1041f930u,
                            0x04227444u, 0x04227540u, 0x103effd8u, 0x1041f980u, 3u>);
BOTW_EXPORT(0x04227954,
            &initHkTypeInfo<0x105cc8f4u, 0x1041fa94u, 0x105b8afcu, 32u, 0x105cc924u, 0x1041faa4u,
                            0x04227880u, 0x04227940u, 0x1041fb5cu, 0x1041fac4u, 1u>);
BOTW_EXPORT(0x042280bc,
            &initHkTypeInfo<0x105cc984u, 0x1041fcdcu, 0x105b8e74u, 72u, 0x105cc9b4u, 0x1041fcf8u,
                            0x04227f44u, 0x042280a8u, 0x1041fcb0u, 0x1041fd68u, 5u>);
BOTW_EXPORT(0x04228578,
            &initHkTypeInfo<0x105cca5cu, 0x1041ff84u, 0x105b8e44u, 80u, 0x105cca8cu, 0x1041ff98u,
                            0x04228508u, 0x04228564u, 0x10422878u, 0x10420014u, 7u>);
BOTW_EXPORT(0x0422876c,
            &initHkTypeInfo<0x105ccaa4u, 0x104200bcu, 0x105b8accu, 44u, 0x105ccad4u, 0x104200d0u,
                            0x0422863cu, 0x04228758u, 0x103f3628u, 0x1042014cu, 5u, 3u>);
BOTW_EXPORT(0x04228c08,
            &initHkTypeInfo<0x105ccb7cu, 0x10420594u, 0x105b8afcu, 32u, 0x105ccbacu, 0x104205a4u,
                            0x04228b34u, 0x04228bf4u, 0x10420664u, 0x104205ccu, 1u>);
BOTW_EXPORT(0x04229780,
            &initHkTypeInfo<0x105ccd2cu, 0x10420ad4u, 0x105b8e74u, 116u, 0x105ccd5cu, 0x10420af4u,
                            0x04229578u, 0x0422976cu, 0x10420aa4u, 0x10420b6cu, 5u>);
BOTW_EXPORT(0x0422b9d8,
            &initHkTypeInfo<0x105ccedcu, 0x104210ccu, 0x105b8afcu, 160u, 0x105ccf0cu, 0x104210e4u,
                            0x0422b904u, 0x0422b9c4u, 0x104211acu, 0x10421260u, 15u, 2u>);
BOTW_EXPORT(0x0422c008,
            &initHkTypeInfo<0x105ccfb4u, 0x1042161cu, 0x105b8accu, 100u, 0x105ccfe4u, 0x10421640u,
                            0x0422be28u, 0x0422bff4u, 0x103f06c4u, 0x10421724u, 11u, 3u>);
BOTW_EXPORT(0x0423d258,
            &initHkTypeInfo<0x105cd3d4u, 0x10422eacu, 0x105b95e8u, 64u, 0x105cd404u, 0x10422ec4u,
                            0x0423d14cu, 0x0423d244u, 0x10425c04u, 0x10422f4cu, 7u>);
BOTW_EXPORT(0x0423d3e8,
            &initHkTypeInfo<0x105cd41cu, 0x10422ff4u, 0x105b95e8u, 40u, 0x105cd44cu, 0x10423010u,
                            0x0423d31cu, 0x0423d3d4u, 0x10425cb8u, 0x1042307cu, 5u, 1u>);
BOTW_EXPORT(0x0423d57c,
            &initHkTypeInfo<0x105cd464u, 0x104230f4u, 0x105b9378u, 48u, 0x105cd494u, 0x10423108u,
                            0x0423d4b0u, 0x0423d568u, 0x10425d54u, 0x1042318cu, 10u, 1u>);
BOTW_EXPORT(0x0423dc10,
            &initHkTypeInfo<0x105cd5ccu, 0x1042375cu, 0x105b95b8u, 16u, 0x105cd5fcu, 0x10423778u,
                            0x0423db84u, 0x0423dbfcu, 0x10425eb8u, 0x104237a0u, 2u>);
BOTW_EXPORT(0x0423e0d8,
            &initHkTypeInfo<0x105cd6a4u, 0x104239c4u, 0x105b9378u, 48u, 0x105cd6d4u, 0x104239e4u,
                            0x0423dffcu, 0x0423e0c4u, 0x1045c9c0u, 0x10423a98u, 7u>);
BOTW_EXPORT(0x0423e3f8,
            &initHkTypeInfo<0x105cd734u, 0x10423c90u, 0x105b9378u, 20u, 0x105cd764u, 0x10423cb4u,
                            0x0423e36cu, 0x0423e3e4u, 0x10425ffcu, 0x10423d08u, 3u>);
BOTW_EXPORT(0x0423e630,
            &initHkTypeInfo<0x105cd77cu, 0x10423d50u, 0x105b93a8u, 144u, 0x105cd7acu, 0x10423d68u,
                            0x0423e4bcu, 0x0423e61cu, 0x103f409cu, 0x10423df8u, 8u, 2u>);
BOTW_EXPORT(0x0423e8c4,
            &initHkTypeInfo<0x105cd80cu, 0x10423f68u, 0x105b95b8u, 20u, 0x105cd83cu, 0x10423f84u,
                            0x0423e838u, 0x0423e8b0u, 0x104260c8u, 0x10423ff4u, 5u>);
BOTW_EXPORT(0x0423ecc4,
            &initHkTypeInfo<0x105cd914u, 0x104241dcu, 0x105b9378u, 40u, 0x105cd944u, 0x104241f4u,
                            0x0423ec08u, 0x0423ecb0u, 0x1042622cu, 0x104242a4u, 7u, 3u>);
BOTW_EXPORT(0x0423ee38,
            &initHkTypeInfo<0x105cd95cu, 0x1042434cu, 0x105b9378u, 36u, 0x105cd98cu, 0x10424360u,
                            0x0423ed8cu, 0x0423ee24u, 0x10426324u, 0x10424410u, 9u, 1u>);
BOTW_EXPORT(0x0423f02c,
            &initHkTypeInfo<0x105cd9a4u, 0x104244e8u, 0x105b95e8u, 72u, 0x105cd9d4u, 0x10424504u,
                            0x0423ef00u, 0x0423f018u, 0x104263c4u, 0x104245a0u, 8u, 2u>);
BOTW_EXPORT(0x0423f180,
            &initHkTypeInfo<0x105cd9ecu, 0x10424660u, 0x105b95b8u, 16u, 0x105cda1cu, 0x10424684u,
                            0x0423f0f4u, 0x0423f16cu, 0x10426488u, 0x104246b0u, 2u>);
BOTW_EXPORT(0x04240800,
            &initHkTypeInfo<0x105cdd94u, 0x104251d8u, 0x105b95e8u, 96u, 0x105cddc4u, 0x104251f4u,
                            0x042406f4u, 0x042407ecu, 0x10426be0u, 0x104252e0u, 11u, 2u>);
BOTW_EXPORT(0x04240b30,
            &initHkTypeInfo<0x105cde24u, 0x1042548cu, 0x105b95e8u, 72u, 0x105cde54u, 0x104254a8u,
                            0x04240a24u, 0x04240b1cu, 0x10426c88u, 0x1042554cu, 9u>);
BOTW_EXPORT(0x04240dd8,
            &initHkTypeInfo<0x105cdeb4u, 0x1042572cu, 0x105b9378u, 28u, 0x105cdee4u, 0x10425750u,
                            0x04240d2cu, 0x04240dc4u, 0x10426d38u, 0x104257c8u, 6u, 2u>);
BOTW_EXPORT(0x04240f2c,
            &initHkTypeInfo<0x105cdefcu, 0x10425858u, 0x105b9378u, 24u, 0x105cdf2cu, 0x10425874u,
                            0x04240ea0u, 0x04240f18u, 0x10426ddcu, 0x104258d4u, 4u>);
BOTW_EXPORT(0x042412ac,
            &initHkTypeInfo<0x105cdf8cu, 0x10425a5cu, 0x105b95e8u, 56u, 0x105cdfbcu, 0x10425a7cu,
                            0x042411a0u, 0x04241298u, 0x10426f50u, 0x10425af8u, 6u, 2u>);
BOTW_EXPORT(0x04244874,
            &initHkTypeInfo<0x105cdfe4u, 0x10426f80u, 0x105ce224u, 80u, 0x105ce014u, 0x10426f9cu,
                            0x0424482cu, 0x04244860u, 0x10428650u, 0x10426fc0u, 2u>);
BOTW_EXPORT(0x04244bb0,
            &initHkTypeInfo<0x105ce074u, 0x1042706cu, 0x105b9964u, 64u, 0x105ce0a4u, 0x10427090u,
                            0x04244a9cu, 0x04244b9cu, 0x10428890u, 0x10427158u, 4u>);
BOTW_EXPORT(0x04244d34,
            &initHkTypeInfo<0x105ce0bcu, 0x104271b8u, 0x105ce224u, 80u, 0x105ce0ecu, 0x104271d8u,
                            0x04244cecu, 0x04244d20u, 0x104289ccu, 0x104271f8u, 1u>);
BOTW_EXPORT(0x042451a0,
            &initHkTypeInfo<0x105ce194u, 0x104274a0u, 0x105b96a8u, 64u, 0x105ce1c4u, 0x104274c4u,
                            0x04245058u, 0x0424518cu, 0x10428b74u, 0x104274f4u, 2u>);
BOTW_EXPORT(0x04245c28,
            &initHkTypeInfo<0x105ce374u, 0x10427f8cu, 0x105b96a8u, 44u, 0x105ce3a4u, 0x10427fa8u,
                            0x04245b28u, 0x04245c14u, 0x10428e80u, 0x10427fc4u, 1u>);
BOTW_EXPORT(0x04272274,
            &initHkTypeInfo<0x105cedd8u, 0x1042c2e4u, 0x105d001cu, 16u, 0x105cee08u, 0x1042c304u,
                            0x0427222cu, 0x04272260u, 0x10434c28u, 0x1042c32cu, 2u>);
BOTW_EXPORT(0x04272d5c,
            &initHkTypeInfo<0x105cf0c8u, 0x1042cc1cu, 0x105bacb4u, 64u, 0x105cf0f8u, 0x1042cc38u,
                            0x04272d14u, 0x04272d48u, 0x10434c60u, 0x1042ccd0u, 8u>);
BOTW_EXPORT(0x042730f4,
            &initHkTypeInfo<0x105cf1dcu, 0x1042d2dcu, 0x105bacb4u, 80u, 0x105cf20cu, 0x1042d2f4u,
                            0x042730acu, 0x042730e0u, 0x1042d318u, 0x1042d37cu, 4u, 2u>);
BOTW_EXPORT(0x04274a04,
            &initHkTypeInfo<0x105cf94cu, 0x1042ebccu, 0x105baa1cu, 80u, 0x105cf97cu, 0x1042ebe4u,
                            0x04274978u, 0x042749f0u, 0x103f78f4u, 0x1042ec04u, 2u>);
BOTW_EXPORT(0x042750e0,
            &initHkTypeInfo<0x105cfb48u, 0x1042f698u, 0x105bacb4u, 16u, 0x105cfb78u, 0x1042f6acu,
                            0x04275098u, 0x042750ccu, 0x103f7a44u, 0x1042f6ccu, 2u>);
BOTW_EXPORT(0x04276618,
            &initHkTypeInfo<0x105d016cu, 0x104312f0u, 0x105bacb4u, 112u, 0x105d019cu, 0x10431308u,
                            0x042765d0u, 0x04276604u, 0x103f87d0u, 0x10431378u, 7u>);
BOTW_EXPORT(0x0427869c,
            &initHkTypeInfo<0x105d08e4u, 0x10433550u, 0x105d016cu, 144u, 0x105d0914u, 0x1043356cu,
                            0x0427863cu, 0x04278688u, 0x10435484u, 0x1043358cu, 1u>);
BOTW_EXPORT(0x0428a048,
            &initHkTypeInfo<0x105d0f98u, 0x10435634u, 0x105baa1cu, 112u, 0x105d0fc8u, 0x10435650u,
                            0x0428a000u, 0x0428a034u, 0x10435788u, 0x1043569cu, 4u, 2u>);
BOTW_EXPORT(0x0428f544,
            &initHkTypeInfo<0x105d20ecu, 0x10439490u, 0x105bacb4u, 12u, 0x105d211cu, 0x104394a0u,
                            0x0428f4b8u, 0x0428f530u, 0x10439500u, 0x104394e8u, 1u>);
BOTW_EXPORT(0x04290b50,
            &initHkTypeInfo<0x105d234cu, 0x10439ca4u, 0x105bacb4u, 20u, 0x105d237cu, 0x10439cbcu,
                            0x04290b08u, 0x04290b3cu, 0x1043ad8cu, 0x10439cf8u, 3u, 1u>);
BOTW_EXPORT(0x04290c90,
            &initHkTypeInfo<0x105d2394u, 0x10439d40u, 0x105bacb4u, 12u, 0x105d23c4u, 0x10439d54u,
                            0x04290c18u, 0x04290c7cu, 0x10439db8u, 0x10439d70u, 1u>);
BOTW_EXPORT(0x042910cc,
            &initHkTypeInfo<0x105d246cu, 0x1043a038u, 0x105bacb4u, 3456u, 0x105d249cu, 0x1043a064u,
                            0x0429105cu, 0x042910b8u, 0x1043a0d0u, 0x1043a140u, 4u>);
BOTW_EXPORT(0x04291368,
            &initHkTypeInfo<0x105d24fcu, 0x1043a22cu, 0x105d2394u, 24u, 0x105d252cu, 0x1043a240u,
                            0x04291320u, 0x04291354u, 0x1043af10u, 0x1043a270u, 3u>);
BOTW_EXPORT(0x042ac324,
            &initHkTypeInfo<0x105d396cu, 0x1043cfe0u, 0x105bacb4u, 16u, 0x105d399cu, 0x1043cff4u,
                            0x042ac2dcu, 0x042ac310u, 0x103ff2d4u, 0x1043d014u, 2u, 1u>);
BOTW_EXPORT(0x042d84ec,
            &initHkTypeInfo<0x105d3b68u, 0x1043d628u, 0x105d5220u, 48u, 0x105d3b98u, 0x1043d634u,
                            0x042d84a4u, 0x042d84d8u, 0x10400c8cu, 0x1043d644u, 1u>);
BOTW_EXPORT(0x042d8928,
            &initHkTypeInfo<0x105d3bf8u, 0x1043d7f4u, 0x105d5fd4u, 28u, 0x105d3c28u, 0x1043d800u,
                            0x042d88e0u, 0x042d8914u, 0x10442d14u, 0x1043d80cu, 2u>);
BOTW_EXPORT(0x042d9120,
            &initHkTypeInfo<0x105d3dc0u, 0x1043dec8u, 0x105d3e08u, 60u, 0x105d3df0u, 0x1043dee0u,
                            0x042d8fa0u, 0x042d910cu, 0x10442e08u, 0x1043def8u, 1u>);
BOTW_EXPORT(0x042dbdf8,
            &initHkTypeInfo<0x105d51d8u, 0x1043ea64u, 0x105d5ee4u, 36u, 0x105d5208u, 0x1043ea7cu,
                            0x042dbdb0u, 0x042dbde4u, 0x10443088u, 0x1043eac0u, 3u>);
BOTW_EXPORT(0x042dc0e0,
            &initHkTypeInfo<0x105d52c8u, 0x1043ecd8u, 0x105d5250u, 48u, 0x105d52f8u, 0x1043ecf0u,
                            0x042dc098u, 0x042dc0ccu, 0x104030e0u, 0x1043ed0cu, 1u>);
BOTW_EXPORT(0x042dc274,
            &initHkTypeInfo<0x105d5310u, 0x1043ed30u, 0x105bacb4u, 32u, 0x105d5340u, 0x1043ed50u,
                            0x042dc1a4u, 0x042dc260u, 0x104068b8u, 0x1043ed70u, 2u>);
BOTW_EXPORT(0x042e06a8,
            &initHkTypeInfo<0x105d5670u, 0x1043ff78u, 0x105d3e08u, 256u, 0x105d56a0u, 0x1043ff88u,
                            0x042e0560u, 0x042e0694u, 0x104039ecu, 0x1043ffccu, 3u>);
BOTW_EXPORT(0x042e6870,
            &initHkTypeInfo<0x105d56d0u, 0x10440348u, 0x105d57d8u, 160u, 0x105d5700u, 0x10440370u,
                            0x042e67c8u, 0x042e685cu, 0x10443048u, 0x104403c0u, 4u>);
BOTW_EXPORT(0x042e69e0,
            &initHkTypeInfo<0x105d5748u, 0x10440434u, 0x105d5718u, 64u, 0x105d5778u, 0x10440444u,
                            0x042e6998u, 0x042e69ccu, 0x10404898u, 0x10440478u, 3u>);
BOTW_EXPORT(0x042e6dd8,
            &initHkTypeInfo<0x105d5820u, 0x10440740u, 0x105d57d8u, 144u, 0x105d5850u, 0x10440764u,
                            0x042e6d30u, 0x042e6dc4u, 0x10442348u, 0x10440790u, 2u>);
BOTW_EXPORT(0x042e6ee4,
            &initHkTypeInfo<0x105d5868u, 0x104407d0u, 0x105d3c40u, 48u, 0x105d5898u, 0x104407f4u,
                            0x042e6e9cu, 0x042e6ed0u, 0x10442568u, 0x10440858u, 4u, 1u>);
BOTW_EXPORT(0x042e7000,
            &initHkTypeInfo<0x105d58b0u, 0x104408b8u, 0x105d5ee4u, 64u, 0x105d58e0u, 0x104408dcu,
                            0x042e6facu, 0x042e6fe0u, 0x104426c8u, 0x10440940u, 5u>);
BOTW_EXPORT(0x042e7f9c,
            &initHkTypeInfo<0x105d5c88u, 0x10441410u, 0x105d60acu, 160u, 0x105d5cb8u, 0x10441424u,
                            0x042e7f54u, 0x042e7f88u, 0x10444304u, 0x10441444u, 2u>);
BOTW_EXPORT(0x042e8f24,
            &initHkTypeInfo<0x105d5f8cu, 0x104418bcu, 0x105bacb4u, 112u, 0x105d5fbcu, 0x104418ccu,
                            0x042e8e54u, 0x042e8f10u, 0x10441914u, 0x1044198cu, 6u>);
BOTW_EXPORT(0x042e9a38,
            &initHkTypeInfo<0x105d60f4u, 0x10441d08u, 0x105d5220u, 32u, 0x105d6124u, 0x10441d18u,
                            0x042e99f0u, 0x042e9a24u, 0x10405e88u, 0x10441d30u, 1u>);
BOTW_EXPORT(0x042ef284,
            &initHkTypeInfo<0x105d613cu, 0x1044237cu, 0x105d5fd4u, 112u, 0x105d616cu, 0x10442390u,
                            0x042ef23cu, 0x042ef270u, 0x104066f8u, 0x104423d8u, 4u>);
BOTW_EXPORT(0x04305f3c,
            &initHkTypeInfo<0x105d7394u, 0x10448534u, 0x105d73dcu, 64u, 0x105d73c4u, 0x10448550u,
                            0x04305e6cu, 0x04305f28u, 0x1044a110u, 0x104485c4u, 5u>);
BOTW_EXPORT(0x0430663c,
            &initHkTypeInfo<0x105d74e4u, 0x104489d0u, 0x105d7244u, 36u, 0x105d7514u, 0x104489ecu,
                            0x04306570u, 0x04306628u, 0x1044a208u, 0x10448aacu, 4u>);
BOTW_EXPORT(0x04307968,
            &initHkTypeInfo<0x105d788cu, 0x10449614u, 0x105d7244u, 28u, 0x105d78bcu, 0x10449634u,
                            0x0430789cu, 0x04307954u, 0x1044a300u, 0x1044968cu, 2u>);
BOTW_EXPORT(0x04307ee0,
            &initHkTypeInfo<0x105d7964u, 0x10449928u, 0x105d7244u, 32u, 0x105d7994u, 0x10449944u,
                            0x04307e14u, 0x04307eccu, 0x1044a3fcu, 0x104499f8u, 3u>);
BOTW_EXPORT(0x0430f9a8,
            &initHkTypeInfo<0x105d7c64u, 0x1044aaacu, 0x105d8434u, 208u, 0x105d7c94u, 0x1044aabcu,
                            0x0430f7c8u, 0x0430f994u, 0x104079f0u, 0x1044aaf8u, 3u>);
BOTW_EXPORT(0x04310484,
            &initHkTypeInfo<0x105d7f84u, 0x1044b380u, 0x105bacb4u, 16u, 0x105d7fb4u, 0x1044b394u,
                            0x04310414u, 0x04310470u, 0x1044b408u, 0x1044b3b0u, 2u, 1u>);
BOTW_EXPORT(0x0431089c,
            &initHkTypeInfo<0x105d7fccu, 0x1044b448u, 0x105d8584u, 352u, 0x105d7ffcu, 0x1044b460u,
                            0x043106bcu, 0x04310888u, 0x1044ecacu, 0x1044b478u, 2u>);
BOTW_EXPORT(0x04310c4c,
            &initHkTypeInfo<0x105d808cu, 0x1044b508u, 0x105d7cacu, 28u, 0x105d80bcu, 0x1044b52cu,
                            0x04310b64u, 0x04310c38u, 0x1044ee40u, 0x1044b558u, 1u>);
BOTW_EXPORT(0x04310f14,
            &initHkTypeInfo<0x105d80d4u, 0x1044b5f0u, 0x105bd018u, 76u, 0x105d8104u, 0x1044b60cu,
                            0x04310d9cu, 0x04310f00u, 0x1044ed98u, 0x1044b654u, 3u, 1u>);
BOTW_EXPORT(0x043116d4,
            &initHkTypeInfo<0x105d823cu, 0x1044b7c8u, 0x105d6fa4u, 96u, 0x105d826cu, 0x1044b7e4u,
                            0x0431168cu, 0x043116c0u, 0x1044f0e0u, 0x1044b810u, 2u>);
BOTW_EXPORT(0x04311b9c,
            &initHkTypeInfo<0x105d835cu, 0x1044ba70u, 0x105d7b14u, 48u, 0x105d838cu, 0x1044ba8cu,
                            0x04311b54u, 0x04311b88u, 0x1040bc34u, 0x1044bab0u, 2u, 1u>);
BOTW_EXPORT(0x04326a50,
            &initHkTypeInfo<0x105d8e60u, 0x104506b4u, 0x105d7da0u, 64u, 0x105d8e90u, 0x104506ccu,
                            0x04326978u, 0x04326a3cu, 0x10454e44u, 0x1045077cu, 3u>);
BOTW_EXPORT(0x04327d48,
            &initHkTypeInfo<0x105d91c4u, 0x10452c90u, 0x105d7da0u, 96u, 0x105d91f4u, 0x10452ca4u,
                            0x04327c70u, 0x04327d34u, 0x104550d8u, 0x10452d00u, 4u>);
BOTW_EXPORT(0x04329674,
            &initHkTypeInfo<0x105d9430u, 0x10453884u, 0x105d3e08u, 180u, 0x105d9460u, 0x1045389cu,
                            0x04329548u, 0x04329660u, 0x104553dcu, 0x104538b8u, 2u>);
BOTW_EXPORT(0x04329810,
            &initHkTypeInfo<0x105d9478u, 0x10453910u, 0x105d883cu, 64u, 0x105d94a8u, 0x10453920u,
                            0x04329738u, 0x043297fcu, 0x1045545cu, 0x10453978u, 4u>);
BOTW_EXPORT(0x04329ec8,
            &initHkTypeInfo<0x105d951cu, 0x10453af8u, 0x105d883cu, 96u, 0x105d954cu, 0x10453b10u,
                            0x04329d74u, 0x04329eb4u, 0x104111fcu, 0x10453c2cu, 8u>);
BOTW_EXPORT(0x0432a1b8,
            &initHkTypeInfo<0x105d9564u, 0x10453cecu, 0x105d8464u, 80u, 0x105d9594u, 0x10453d0cu,
                            0x0432a018u, 0x0432a1a4u, 0x10411620u, 0x10453d2cu, 1u>);
BOTW_EXPORT(0x0432a958,
            &initHkTypeInfo<0x105d96ecu, 0x104540dcu, 0x105d883cu, 80u, 0x105d971cu, 0x104540f0u,
                            0x0432a880u, 0x0432a944u, 0x10455664u, 0x104541a4u, 4u>);
BOTW_EXPORT(0x0432afd0,
            &initHkTypeInfo<0x105d980cu, 0x10454528u, 0x105bacb4u, 20u, 0x105d983cu, 0x10454548u,
                            0x0432af30u, 0x0432afbcu, 0x104545b8u, 0x104545a0u, 1u>);
BOTW_EXPORT(0x0432b25c,
            &initHkTypeInfo<0x105d9854u, 0x104545e8u, 0x105bacb4u, 80u, 0x105d9884u, 0x10454604u,
                            0x0432b1ecu, 0x0432b248u, 0x10454668u, 0x10454650u, 1u>);
BOTW_EXPORT(0x04333128,
            &initHkTypeInfo<0x105d9ce8u, 0x10456220u, 0x105d9bc8u, 48u, 0x105d9d18u, 0x10456240u,
                            0x043330b8u, 0x04333114u, 0x10458538u, 0x104562a8u, 5u>);
BOTW_EXPORT(0x043336a8,
            &initHkTypeInfo<0x105d9e50u, 0x10456670u, 0x105da0a8u, 48u, 0x105d9e80u, 0x10456688u,
                            0x04333638u, 0x04333694u, 0x104587e0u, 0x1045675cu, 10u>);
BOTW_EXPORT(0x043337dc,
            &initHkTypeInfo<0x105d9e98u, 0x1045684cu, 0x105da3a8u, 84u, 0x105d9ec8u, 0x10456868u,
                            0x0433376cu, 0x043337c8u, 0x10458914u, 0x10456888u, 2u>);
BOTW_EXPORT(0x04333940,
            &initHkTypeInfo<0x105d9ee0u, 0x104568dcu, 0x105da420u, 28u, 0x105d9f10u, 0x104568f8u,
                            0x043338a0u, 0x0433392cu, 0x104589b4u, 0x10456954u, 3u>);
BOTW_EXPORT(0x04333e1c,
            &initHkTypeInfo<0x105d9fb8u, 0x10456b5cu, 0x105da4c8u, 52u, 0x105d9fe8u, 0x10456b7cu,
                            0x04333d4cu, 0x04333e08u, 0x10458b14u, 0x10456c18u, 7u>);
BOTW_EXPORT(0x04333f50,
            &initHkTypeInfo<0x105da000u, 0x10456cc0u, 0x105da4f8u, 20u, 0x105da030u, 0x10456ce0u,
                            0x04333ee0u, 0x04333f3cu, 0x10458bb0u, 0x10456d44u, 3u>);
BOTW_EXPORT(0x04334ca0,
            &initHkTypeInfo<0x105da240u, 0x104579b0u, 0x105bacb4u, 20u, 0x105da270u, 0x104579c4u,
                            0x04334c00u, 0x04334c8cu, 0x1045798cu, 0x104579d8u, 1u>);
BOTW_EXPORT(0x043353a8,
            &initHkTypeInfo<0x105da360u, 0x10457cfcu, 0x105da528u, 36u, 0x105da390u, 0x10457d1cu,
                            0x04335258u, 0x04335394u, 0x10459294u, 0x10457e1cu, 3u, 1u>);
BOTW_EXPORT(0x043355f0,
            &initHkTypeInfo<0x105da3d8u, 0x10457e7cu, 0x105da420u, 36u, 0x105da408u, 0x10457e98u,
                            0x04335550u, 0x043355dcu, 0x10459334u, 0x10457f10u, 5u>);
BOTW_EXPORT(0x0433e560,
            &initHkTypeInfo<0x105da678u, 0x104596dcu, 0x105da828u, 112u, 0x105da6a8u, 0x104596f0u,
                            0x0433e518u, 0x0433e54cu, 0x1045b298u, 0x10459740u, 5u>);
BOTW_EXPORT(0x0433e66c,
            &initHkTypeInfo<0x105da6c0u, 0x104597b8u, 0x105da858u, 112u, 0x105da6f0u, 0x104597d0u,
                            0x0433e624u, 0x0433e658u, 0x1045b3a4u, 0x10459878u, 9u, 2u>);
BOTW_EXPORT(0x0433ecec,
            &initHkTypeInfo<0x105da7e0u, 0x10459b4cu, 0x105da9c0u, 424u, 0x105da810u, 0x10459b68u,
                            0x0433eca4u, 0x0433ecd8u, 0x1045b61cu, 0x10459be0u, 8u, 1u>);
BOTW_EXPORT(0x0433f85c,
            &initHkTypeInfo<0x105daba0u, 0x1045ac8cu, 0x105da918u, 36u, 0x105dabd0u, 0x1045ac9cu,
                            0x0433f814u, 0x0433f848u, 0x1045b7b4u, 0x1045acd8u, 3u>);
BOTW_EXPORT(0x0433fd3c,
            &initHkTypeInfo<0x105dad38u, 0x1045b098u, 0x105da918u, 40u, 0x105dad68u, 0x1045b0b0u,
                            0x0433fcf4u, 0x0433fd28u, 0x1045b9d0u, 0x1045b104u, 4u, 1u>);
BOTW_EXPORT(0x043424c8,
            &initHkTypeInfo<0x105dadb0u, 0x1045ba08u, 0x105bacb4u, 24u, 0x105dade0u, 0x1045ba24u,
                            0x04342480u, 0x043424b4u, 0x1045ba50u, 0x1045bb04u, 9u, 2u>);
BOTW_EXPORT(0x043426a0,
            &initHkTypeInfo<0x105dadf8u, 0x1045bbdcu, 0x105da918u, 32u, 0x105dae28u, 0x1045bbf0u,
                            0x04342590u, 0x0434268cu, 0x1045bc8cu, 0x1045bc5cu, 2u>);
BOTW_EXPORT(0x04343480,
            &initHkTypeInfo<0x105daff0u, 0x1045c260u, 0x105bacb4u, 20u, 0x105db020u, 0x1045c27cu,
                            0x043433e0u, 0x0434346cu, 0x1045c2e0u, 0x1045c2c8u, 1u, 2u>);

BOTW_EXPORT(0x0407f1f8, &initHkTypeInfo<0x105bd480u, 0x1040a014u, 0x105bd138u, 544u, 0x105bd4b0u,
                                        0x1040a024u, 0x0407f1a4u, 0x0407f1d8u, 0x10409f88u>);
BOTW_EXPORT(0x04290fa4, &initHkTypeInfo<0x105d2424u, 0x10439f68u, 0x105d246cu, 3456u, 0x105d2454u,
                                        0x10439f8cu, 0x04290f5cu, 0x04290f90u, 0x10439fc4u>);
BOTW_EXPORT(0x042dc5d8, &initHkTypeInfo<0x105d53e8u, 0x1043f160u, 0x105d5160u, 8u, 0x105d5418u,
                                        0x1043f17cu, 0x042dc568u, 0x042dc5c4u, 0x10403864u>);
BOTW_EXPORT(0x042e75f8, &initHkTypeInfo<0x105d5a18u, 0x10440cb8u, 0x105d5aa8u, 96u, 0x105d5a48u,
                                        0x10440cccu, 0x042e75b0u, 0x042e75e4u, 0x10443ae4u>);
BOTW_EXPORT(0x042e82b8, &initHkTypeInfo<0x105d5d18u, 0x104414d0u, 0x105d3e08u, 48u, 0x105d5d48u,
                                        0x104414e8u, 0x042e8170u, 0x042e82a4u, 0x104045d8u>);
BOTW_EXPORT(0x042e8b74, &initHkTypeInfo<0x105d5e6cu, 0x104416b4u, 0x105d261cu, 12u, 0x105d5e9cu,
                                        0x104416c4u, 0x042e8b2cu, 0x042e8b60u, 0x10404f04u>);
BOTW_EXPORT(0x042e98b8, &initHkTypeInfo<0x105d60acu, 0x10441c1cu, 0x105d5fd4u, 16u, 0x105d60dcu,
                                        0x10441c30u, 0x042e9850u, 0x042e98a4u, 0x10441c4cu>);
BOTW_EXPORT(0x0430fed0, &initHkTypeInfo<0x105d7dd4u, 0x1044af4cu, 0x105bd450u, 288u, 0x105d7e04u,
                                        0x1044af5cu, 0x0430fde8u, 0x0430febcu, 0x10407b18u>);
BOTW_EXPORT(0x04310a48, &initHkTypeInfo<0x105d8014u, 0x1044b4c8u, 0x105bd450u, 288u, 0x105d8044u,
                                        0x1044b4dcu, 0x04310960u, 0x04310a34u, 0x1040b64cu>);
BOTW_EXPORT(0x04311434, &initHkTypeInfo<0x105d81acu, 0x1044b74cu, 0x105d7f54u, 36u, 0x105d81dcu,
                                        0x1044b774u, 0x043113ecu, 0x04311420u, 0x1044ef2cu>);
BOTW_EXPORT(0x043115d4, &initHkTypeInfo<0x105d81f4u, 0x1044b79cu, 0x105bd180u, 288u, 0x105d8224u,
                                        0x1044b7b0u, 0x043114ecu, 0x043115c0u, 0x10409170u>);
BOTW_EXPORT(0x04311a9c, &initHkTypeInfo<0x105d8314u, 0x1044ba30u, 0x105d7f54u, 36u, 0x105d8344u,
                                        0x1044ba50u, 0x04311a54u, 0x04311a88u, 0x1044f194u>);
BOTW_EXPORT(0x043123d0, &initHkTypeInfo<0x105d853cu, 0x1044c130u, 0x105d7f54u, 36u, 0x105d856cu,
                                        0x1044c158u, 0x04312388u, 0x043123bcu, 0x1044f394u>);
BOTW_EXPORT(0x04312540, &initHkTypeInfo<0x105d85b4u, 0x1044c1b8u, 0x105d7e94u, 20u, 0x105d85e4u,
                                        0x1044c1d4u, 0x043124f8u, 0x0431252cu, 0x1044f454u>);
BOTW_EXPORT(0x04312c6c, &initHkTypeInfo<0x105d871cu, 0x1044c684u, 0x105bd450u, 288u, 0x105d874cu,
                                        0x1044c694u, 0x04312b84u, 0x04312c58u, 0x1040a794u>);
BOTW_EXPORT(0x04312fac, &initHkTypeInfo<0x105d87f4u, 0x1044c838u, 0x105d7dd4u, 288u, 0x105d8824u,
                                        0x1044c84cu, 0x04312ec4u, 0x04312f98u, 0x1044c868u>);
BOTW_EXPORT(0x04327120, &initHkTypeInfo<0x105d8f54u, 0x10450aa4u, 0x105bacb4u, 8u, 0x105d8f84u,
                                        0x10450ac0u, 0x043270b0u, 0x0432710cu, 0x10450b10u>);
BOTW_EXPORT(0x04332754, &initHkTypeInfo<0x105d9a60u, 0x104559b0u, 0x105da240u, 20u, 0x105d9a90u,
                                        0x104559d0u, 0x04332664u, 0x04332740u, 0x104582b4u>);
BOTW_EXPORT(0x043345c4, &initHkTypeInfo<0x105da168u, 0x10457600u, 0x105d9c28u, 24u, 0x105da198u,
                                        0x10457624u, 0x043344d4u, 0x043345b0u, 0x10458d9cu>);
BOTW_EXPORT(0x043351a0, &initHkTypeInfo<0x105da318u, 0x10457cb4u, 0x105d9c28u, 24u, 0x105da348u,
                                        0x10457cd8u, 0x043350b0u, 0x0433518cu, 0x10459118u>);
BOTW_EXPORT(0x03cef874, &initHkClassOnly<0x105b8e44u, 0x103ef7b8u, 0x105bacb4u, 8u>);
BOTW_EXPORT(0x03e5d6e0, &initHkClassOnly<0x105b9378u, 0x103f3fa4u, 0x105bacb4u, 8u>);
BOTW_EXPORT(0x03e5f404, &initHkClassOnly<0x105b94f8u, 0x103f5410u, 0x105bacb4u, 8u>);
BOTW_EXPORT(0x03e5f6d8, &initHkClassOnly<0x105b95b8u, 0x103f55e0u, 0x105bacb4u, 8u>);
BOTW_EXPORT(0x03e5f73c, &initHkClassOnly<0x105b95e8u, 0x103f55f8u, 0x105bacb4u, 8u>);
BOTW_EXPORT(0x03f51710, &initHkClassOnly<0x105baa1cu, 0x103fb8d8u, 0x105bacb4u, 8u>);
BOTW_EXPORT(0x040812ec, &initHkClassOnly<0x105bd4c8u, 0x1040a0a0u, 0x105bacb4u, 128u>);
BOTW_EXPORT(0x040ced04, &initHkClassOnly<0x105bd5ecu, 0x1040c4f0u, 0x105bacb4u, 132u>);
BOTW_EXPORT(0x04245678, &initHkClassOnly<0x105ce224u, 0x10427744u, 0x105ce074u, 64u>);
BOTW_EXPORT(0x0427621c, &initHkClassOnly<0x105d001cu, 0x10430e3cu, 0x105bacb4u, 8u>);
BOTW_EXPORT(0x04290a3c, &initHkClassOnly<0x105d22ecu, 0x104399bcu, 0x105bacb4u, 164u>);
BOTW_EXPORT(0x042e6934, &initHkClassOnly<0x105d5718u, 0x10440420u, 0x105d5fd4u, 16u>);
BOTW_EXPORT(0x042e8370, &initHkClassOnly<0x105d5d60u, 0x10441500u, 0x105d5fd4u, 16u>);
BOTW_EXPORT(0x04306000, &initHkClassOnly<0x105d73dcu, 0x1044863cu, 0x105bacb4u, 8u>);
BOTW_EXPORT(0x04310b00, &initHkClassOnly<0x105d805cu, 0x1044b4f0u, 0x105d6fa4u, 12u>);
BOTW_EXPORT(0x04332d4c, &initHkClassOnly<0x105d9bc8u, 0x10455c50u, 0x105bacb4u, 8u>);
BOTW_EXPORT(0x04332db0, &initHkClassOnly<0x105d9bf8u, 0x10455c68u, 0x105bacb4u, 8u>);
BOTW_EXPORT(0x043340cc, &initHkClassOnly<0x105da0a8u, 0x10456dc0u, 0x105bacb4u, 8u>);
BOTW_EXPORT(0x043354ec, &initHkClassOnly<0x105da3a8u, 0x10457e64u, 0x105bacb4u, 8u>);
BOTW_EXPORT(0x043356b4, &initHkClassOnly<0x105da420u, 0x10457f88u, 0x105bacb4u, 8u>);
BOTW_EXPORT(0x04335828, &initHkClassOnly<0x105da4c8u, 0x104580bcu, 0x105bacb4u, 8u>);
BOTW_EXPORT(0x0433588c, &initHkClassOnly<0x105da4f8u, 0x104580d4u, 0x105bacb4u, 8u>);
BOTW_EXPORT(0x0434241c, &initHkClassOnly<0x105dad80u, 0x1045b9f8u, 0x105bacb4u, 8u>);

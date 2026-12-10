// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "prim/seadRuntimeTypeInfo.h"

#include "botw/abi.h"

namespace sead {

namespace {

template <typename... Nodes>
[[maybe_unused]] bool checkDerivedRuntimeTypeInfo(const void*,
                                                  const RuntimeTypeInfo::Interface* type) {
    return RuntimeTypeInfo::checkChain<Nodes...>(type);
}

} // namespace

BOTW_EXPORT(
    0x030949bc,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485f14u, 0x1049234cu, 0x1025f0ccu>,
                                 RuntimeTypeInfo::TypeNode<0x10485f10u, 0x10491608u, 0x1025efecu>>);
BOTW_EXPORT(
    0x03094bc0,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485f18u, 0x10492350u, 0x1025f0ecu>,
                                 RuntimeTypeInfo::TypeNode<0x10485f14u, 0x1049234cu, 0x1025f0ccu>,
                                 RuntimeTypeInfo::TypeNode<0x10485f10u, 0x10491608u, 0x1025efecu>>);
BOTW_EXPORT(
    0x03094c7c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485f20u, 0x10492358u, 0x1025f0ecu>,
                                 RuntimeTypeInfo::TypeNode<0x10485f14u, 0x1049234cu, 0x1025f0ccu>,
                                 RuntimeTypeInfo::TypeNode<0x10485f10u, 0x10491608u, 0x1025efecu>>);
BOTW_EXPORT(
    0x030960f4,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048f52cu, 0x104915fcu, 0x1025f584u>,
                                 RuntimeTypeInfo::TypeNode<0x10485f10u, 0x10491608u, 0x1025f50cu>>);
BOTW_EXPORT(
    0x030969c4,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104867ccu, 0x10492360u, 0x1025f6ecu>,
                                 RuntimeTypeInfo::TypeNode<0x10485f10u, 0x10491608u, 0x1025f6bcu>>);
BOTW_EXPORT(
    0x03099948,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048f524u, 0x10492364u, 0x1025fb88u>,
                                 RuntimeTypeInfo::TypeNode<0x10485f10u, 0x10491608u, 0x1025fb10u>>);
BOTW_EXPORT(
    0x0309d1c0,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104863b0u, 0x10490d48u, 0x1025fd00u>,
                                 RuntimeTypeInfo::TypeNode<0x10486398u, 0x10490d44u, 0x1025fcf0u>,
                                 RuntimeTypeInfo::TypeNode<0x10486394u, 0x10490d40u, 0x1025fcc0u>>);
BOTW_EXPORT(
    0x0309d808,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486208u, 0x10490b24u, 0x1025ff38u>,
                                 RuntimeTypeInfo::TypeNode<0x104861f8u, 0x10490b20u, 0x1025fee0u>>);
BOTW_EXPORT(
    0x0309eb80,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486388u, 0x1049232cu, 0x102600acu>,
                                 RuntimeTypeInfo::TypeNode<0x10486384u, 0x10492344u, 0x1026003cu>>);
BOTW_EXPORT(
    0x0309f76c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486398u, 0x10490d44u, 0x1026031cu>,
                                 RuntimeTypeInfo::TypeNode<0x10486394u, 0x10490d40u, 0x102602fcu>>);
BOTW_EXPORT(
    0x030a0514,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486200u, 0x10490d3cu, 0x10260568u>,
                                 RuntimeTypeInfo::TypeNode<0x104861f8u, 0x10490b20u, 0x10260510u>>);
BOTW_EXPORT(
    0x030a4ba8,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485d84u, 0x1049237cu, 0x10260aa8u>,
                                 RuntimeTypeInfo::TypeNode<0x10485d64u, 0x10492380u, 0x10260a58u>>);
BOTW_EXPORT(
    0x030a80d4,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104865a4u, 0x10492314u, 0x10260ca4u>,
                                 RuntimeTypeInfo::TypeNode<0x10485d40u, 0x10492348u, 0x10260c84u>>);
BOTW_EXPORT(
    0x030a9174,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486540u, 0x10492318u, 0x10260e4cu>,
                                 RuntimeTypeInfo::TypeNode<0x10485d40u, 0x10492348u, 0x10260e2cu>>);
BOTW_EXPORT(
    0x030ab3fc,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490eacu, 0x10492324u, 0x102611d4u>,
                                 RuntimeTypeInfo::TypeNode<0x10485d40u, 0x10492348u, 0x102611c4u>>);
BOTW_EXPORT(
    0x030b6ed8,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104867c8u, 0x1049160cu, 0x1027a4b4u>,
                                 RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1027a43cu>,
                                 RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1027a42cu>>);
BOTW_EXPORT(
    0x030b7644,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1027a54cu>,
                                 RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1027a53cu>>);
BOTW_EXPORT(
    0x030b7704,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1027a55cu>,
                                 RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1027a53cu>>);
BOTW_EXPORT(
    0x030bce2c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486218u, 0x1048b624u, 0x1027ae2cu>,
                                 RuntimeTypeInfo::TypeNode<0x10486204u, 0x1048b620u, 0x1027ae1cu>>);
BOTW_EXPORT(
    0x030be044,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486210u, 0x1049236cu, 0x1027aeecu>,
                                 RuntimeTypeInfo::TypeNode<0x10486208u, 0x10490b24u, 0x1027aedcu>,
                                 RuntimeTypeInfo::TypeNode<0x104861f8u, 0x10490b20u, 0x1027aeccu>>);
BOTW_EXPORT(
    0x030bed2c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104863d4u, 0x10491348u, 0x1027b1e4u>,
                                 RuntimeTypeInfo::TypeNode<0x104863ccu, 0x1049134cu, 0x1027b1acu>>);
BOTW_EXPORT(
    0x030bf888,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485d48u, 0x10490d34u, 0x1027b248u>,
                                 RuntimeTypeInfo::TypeNode<0x10485d44u, 0x10490d30u, 0x1027b238u>>);
BOTW_EXPORT(
    0x030bf900,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485d4cu, 0x104924d0u, 0x1027b258u>,
                                 RuntimeTypeInfo::TypeNode<0x10485d48u, 0x10490d34u, 0x1027b248u>,
                                 RuntimeTypeInfo::TypeNode<0x10485d44u, 0x10490d30u, 0x1027b238u>>);
BOTW_EXPORT(
    0x030bf9bc,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485d50u, 0x104924d4u, 0x1027b248u>,
                                 RuntimeTypeInfo::TypeNode<0x10485d44u, 0x10490d30u, 0x1027b238u>>);
BOTW_EXPORT(
    0x030c2dd0,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485d6cu, 0x10492008u, 0x1027b4a8u>,
                                 RuntimeTypeInfo::TypeNode<0x10485d68u, 0x10492004u, 0x1027b498u>>);
BOTW_EXPORT(
    0x030c2e50,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485d70u, 0x104924dcu, 0x1027b4a8u>,
                                 RuntimeTypeInfo::TypeNode<0x10485d68u, 0x10492004u, 0x1027b498u>>);
BOTW_EXPORT(
    0x030c2edc,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485d74u, 0x104924e0u, 0x1027b4a8u>,
                                 RuntimeTypeInfo::TypeNode<0x10485d68u, 0x10492004u, 0x1027b498u>>);
BOTW_EXPORT(
    0x030c2f5c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485d78u, 0x104924e4u, 0x1027b4a8u>,
                                 RuntimeTypeInfo::TypeNode<0x10485d68u, 0x10492004u, 0x1027b498u>>);
BOTW_EXPORT(
    0x030c7128,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048f644u, 0x104924ecu, 0x1027ba00u>,
                                 RuntimeTypeInfo::TypeNode<0x1048f5ccu, 0x104924f4u, 0x1027b9d0u>>);
BOTW_EXPORT(
    0x030c87b8,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048f650u, 0x104924f8u, 0x1027bbe4u>,
                                 RuntimeTypeInfo::TypeNode<0x1048f64cu, 0x10492500u, 0x1027bba4u>>);
BOTW_EXPORT(
    0x030c8844,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048f654u, 0x104924fcu, 0x1027bbe4u>,
                                 RuntimeTypeInfo::TypeNode<0x1048f64cu, 0x10492500u, 0x1027bba4u>>);
BOTW_EXPORT(
    0x030c9c88,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048f658u, 0x104924e8u, 0x1027be6cu>,
                                 RuntimeTypeInfo::TypeNode<0x1048f5d8u, 0x104924f0u, 0x1027be4cu>>);
BOTW_EXPORT(
    0x030d880c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104863f8u, 0x1049250cu, 0x1027c768u>,
                                 RuntimeTypeInfo::TypeNode<0x10486218u, 0x1048b624u, 0x1027c758u>,
                                 RuntimeTypeInfo::TypeNode<0x10486204u, 0x1048b620u, 0x1027c748u>>);
BOTW_EXPORT(
    0x030d8e4c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104863f0u, 0x1049133cu, 0x1027c7e0u>,
                                 RuntimeTypeInfo::TypeNode<0x10486218u, 0x1048b624u, 0x1027c7d0u>,
                                 RuntimeTypeInfo::TypeNode<0x10486204u, 0x1048b620u, 0x1027c7c0u>>);
BOTW_EXPORT(
    0x030d9210,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104863f4u, 0x10491344u, 0x1027c880u>,
                                 RuntimeTypeInfo::TypeNode<0x104863d4u, 0x10491348u, 0x1027c870u>,
                                 RuntimeTypeInfo::TypeNode<0x104863ccu, 0x1049134cu, 0x1027c860u>>);
BOTW_EXPORT(
    0x030d9c24,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486404u, 0x10491340u, 0x1027c8e8u>,
                                 RuntimeTypeInfo::TypeNode<0x10486218u, 0x1048b624u, 0x1027c8d8u>,
                                 RuntimeTypeInfo::TypeNode<0x10486204u, 0x1048b620u, 0x1027c8c8u>>);
BOTW_EXPORT(
    0x030d9d6c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048640cu, 0x10492510u, 0x1027c974u>,
                                 RuntimeTypeInfo::TypeNode<0x104863d4u, 0x10491348u, 0x1027c964u>,
                                 RuntimeTypeInfo::TypeNode<0x104863ccu, 0x1049134cu, 0x1027c954u>>);
BOTW_EXPORT(
    0x030d9fa0,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486410u, 0x104915e0u, 0x1027c9f4u>,
                                 RuntimeTypeInfo::TypeNode<0x104863dcu, 0x104915e4u, 0x1027c9bcu>>);
BOTW_EXPORT(
    0x030da22c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486414u, 0x10491960u, 0x1027ca64u>,
                                 RuntimeTypeInfo::TypeNode<0x104863dcu, 0x104915e4u, 0x1027ca2cu>>);
BOTW_EXPORT(
    0x039a57bc,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490b8cu, 0x10490b90u, 0x1034b944u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x1034b934u>>);
BOTW_EXPORT(
    0x039ad8e8,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048637cu, 0x10493bbcu, 0x1034bcccu>,
                                 RuntimeTypeInfo::TypeNode<0x10485e28u, 0x10486b20u, 0x1034bbc4u>>);
BOTW_EXPORT(
    0x039f6d08,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490bbcu, 0x104974bcu, 0x10354454u>,
                                 RuntimeTypeInfo::TypeNode<0x10490ba4u, 0x10493bd8u, 0x10354434u>>);
BOTW_EXPORT(
    0x039f6d98,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490bc0u, 0x104974e0u, 0x10354474u>,
                                 RuntimeTypeInfo::TypeNode<0x10490bb0u, 0x104974dcu, 0x10354464u>,
                                 RuntimeTypeInfo::TypeNode<0x10490ba8u, 0x10493bd0u, 0x10354434u>>);
BOTW_EXPORT(
    0x039f6e6c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490bc4u, 0x104974c0u, 0x10354454u>,
                                 RuntimeTypeInfo::TypeNode<0x10490ba4u, 0x10493bd8u, 0x10354434u>>);
BOTW_EXPORT(
    0x039f6efc,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490bc8u, 0x104974e4u, 0x10354474u>,
                                 RuntimeTypeInfo::TypeNode<0x10490bb0u, 0x104974dcu, 0x10354464u>,
                                 RuntimeTypeInfo::TypeNode<0x10490ba8u, 0x10493bd0u, 0x10354434u>>);
BOTW_EXPORT(
    0x039f6fd4,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490bccu, 0x104974c4u, 0x10354444u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10354434u>>);
BOTW_EXPORT(
    0x039f7060,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490bd0u, 0x104974c8u, 0x10354444u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10354434u>>);
BOTW_EXPORT(
    0x03a02e80,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1049138cu, 0x104974ecu, 0x10355a38u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10355a28u>>);
BOTW_EXPORT(
    0x03a02f78,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490b8cu, 0x10490b90u, 0x10355a38u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10355a28u>>);
BOTW_EXPORT(
    0x03a03004,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10495c74u, 0x104973a0u, 0x10355a38u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10355a28u>>);
BOTW_EXPORT(
    0x03a0f7bc,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10491390u, 0x104974f4u, 0x10356ee0u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10356ed0u>>);
BOTW_EXPORT(
    0x03a0f8b4,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490b8cu, 0x10490b90u, 0x10356ee0u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10356ed0u>>);
BOTW_EXPORT(
    0x03a0f940,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10495d08u, 0x104973a8u, 0x10356ee0u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10356ed0u>>);
BOTW_EXPORT(
    0x03a15184,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490b9cu, 0x10493bd4u, 0x10357d8cu>,
                                 RuntimeTypeInfo::TypeNode<0x104861f8u, 0x10490b20u, 0x10357c64u>>);
BOTW_EXPORT(
    0x03a15ea8,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048637cu, 0x10493bbcu, 0x103583e0u>,
                                 RuntimeTypeInfo::TypeNode<0x10485e28u, 0x10486b20u, 0x103583c0u>>);
BOTW_EXPORT(
    0x03a2202c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10496688u, 0x104973e0u, 0x1035a000u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10359f88u>>);
BOTW_EXPORT(
    0x03a220cc,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1049668cu, 0x104973d8u, 0x1035a010u>,
                                 RuntimeTypeInfo::TypeNode<0x10496688u, 0x104973e0u, 0x1035a000u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10359f88u>>);
BOTW_EXPORT(
    0x03a22198,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10496690u, 0x104973dcu, 0x1035a010u>,
                                 RuntimeTypeInfo::TypeNode<0x10496688u, 0x104973e0u, 0x1035a000u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10359f88u>>);
BOTW_EXPORT(
    0x03a4d650,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485e14u, 0x10495f20u, 0x1035eb00u>,
                                 RuntimeTypeInfo::TypeNode<0x10485d54u, 0x1049238cu, 0x1035eaf0u>>);
BOTW_EXPORT(
    0x03a77190,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486378u, 0x104973b0u, 0x10362528u>,
                                 RuntimeTypeInfo::TypeNode<0x10485d5cu, 0x10492388u, 0x10362518u>,
                                 RuntimeTypeInfo::TypeNode<0x10485d58u, 0x10492368u, 0x103624e8u>>);
BOTW_EXPORT(
    0x03a97db8,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490d08u, 0x10493bc8u, 0x10364a20u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10364a10u>>);
BOTW_EXPORT(
    0x03a9a2f0,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10491380u, 0x104973c0u, 0x10364decu>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10364ddcu>>);
BOTW_EXPORT(
    0x03a9a3b0,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10491384u, 0x10493bc0u, 0x10364decu>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10364ddcu>>);
BOTW_EXPORT(
    0x03a9a46c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10491388u, 0x10493bc4u, 0x10364decu>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10364ddcu>>);
BOTW_EXPORT(
    0x03a9a528,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1049138cu, 0x104974ecu, 0x10364decu>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10364ddcu>>);
BOTW_EXPORT(
    0x03a9a5e4,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10491390u, 0x104974f4u, 0x10364decu>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10364ddcu>>);
BOTW_EXPORT(
    0x03a9b460,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490ba0u, 0x104973c4u, 0x10365a40u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10365a30u>>);
BOTW_EXPORT(
    0x03aa30fc,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104973ccu, 0x104973c8u, 0x10366b0cu>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10366afcu>>);
BOTW_EXPORT(
    0x03aac648,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104973d4u, 0x104973d0u, 0x10367f00u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10367ef0u>>);
BOTW_EXPORT(
    0x03b30f6c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490bacu, 0x10493bccu, 0x10372e74u>,
                                 RuntimeTypeInfo::TypeNode<0x10490ba4u, 0x10493bd8u, 0x10372cf4u>>);
BOTW_EXPORT(
    0x03b31000,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490bb0u, 0x104974dcu, 0x10372e84u>,
                                 RuntimeTypeInfo::TypeNode<0x10490ba8u, 0x10493bd0u, 0x10372cf4u>>);
BOTW_EXPORT(
    0x03b31090,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490bb4u, 0x104974e8u, 0x10372e94u>,
                                 RuntimeTypeInfo::TypeNode<0x10490bacu, 0x10493bccu, 0x10372e74u>,
                                 RuntimeTypeInfo::TypeNode<0x10490ba4u, 0x10493bd8u, 0x10372cf4u>>);
BOTW_EXPORT(
    0x03b3115c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490bb8u, 0x10497600u, 0x10372edcu>,
                                 RuntimeTypeInfo::TypeNode<0x10490bb0u, 0x104974dcu, 0x10372e84u>,
                                 RuntimeTypeInfo::TypeNode<0x10490ba8u, 0x10493bd0u, 0x10372cf4u>>);
BOTW_EXPORT(
    0x03bbf5e0,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104915ecu, 0x10497a20u, 0x103cd50cu>,
                                 RuntimeTypeInfo::TypeNode<0x1048a8a4u, 0x10494e50u, 0x103cd4fcu>>);
BOTW_EXPORT(
    0x03bc2644,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048a8b8u, 0x10494e4cu, 0x103cd6e8u>,
                                 RuntimeTypeInfo::TypeNode<0x1048a8a4u, 0x10494e50u, 0x103cd6d8u>>);
BOTW_EXPORT(
    0x03bd9158,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104876dcu, 0x104876d8u, 0x103ced44u>,
                                 RuntimeTypeInfo::TypeNode<0x104876d4u, 0x104876d0u, 0x103ced04u>>);
BOTW_EXPORT(
    0x03beafbc,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10497b14u, 0x10497b00u, 0x103cfda4u>,
                                 RuntimeTypeInfo::TypeNode<0x1048a8bcu, 0x10497b58u, 0x103cfc64u>>);
BOTW_EXPORT(
    0x03bebea4,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10497b10u, 0x10497b04u, 0x103d011cu>,
                                 RuntimeTypeInfo::TypeNode<0x1048a8bcu, 0x10497b58u, 0x103d0044u>>);
BOTW_EXPORT(
    0x03bed29c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10497b0cu, 0x10497b08u, 0x103d0544u>,
                                 RuntimeTypeInfo::TypeNode<0x1048a8bcu, 0x10497b58u, 0x103d046cu>>);
BOTW_EXPORT(
    0x04212600,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104863d8u, 0x10498a8cu, 0x10418020u>,
                                 RuntimeTypeInfo::TypeNode<0x104863d4u, 0x10491348u, 0x10418010u>,
                                 RuntimeTypeInfo::TypeNode<0x104863ccu, 0x1049134cu, 0x10418000u>>);
BOTW_EXPORT(
    0x04213764,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1049231cu, 0x10492320u, 0x104181fcu>,
                                 RuntimeTypeInfo::TypeNode<0x10485d40u, 0x10492348u, 0x104181dcu>>);
BOTW_EXPORT(
    0x042168c8,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048f5d4u, 0x10498a90u, 0x10418768u>,
                                 RuntimeTypeInfo::TypeNode<0x1048620cu, 0x10490d28u, 0x10418720u>>);

BOTW_EXPORT(
    0x03091800,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048622cu, 0x10490e38u, 0x1025e79cu>>);
BOTW_EXPORT(
    0x03091e9c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104862d8u, 0x10490e34u, 0x1025eb88u>,
                                 RuntimeTypeInfo::TypeNode<0x1048622cu, 0x10490e38u, 0x1025e9f8u>>);
BOTW_EXPORT(
    0x03092740,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104862d8u, 0x10490e34u, 0x1025ee7cu>,
                                 RuntimeTypeInfo::TypeNode<0x1048622cu, 0x10490e38u, 0x1025ecfcu>>);
BOTW_EXPORT(
    0x030983a4,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485f10u, 0x10491608u, 0x1025f824u>>);
BOTW_EXPORT(
    0x0309f0ac,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486394u, 0x10490d40u, 0x102601d4u>>);
BOTW_EXPORT(
    0x0309fb44,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486384u, 0x10492344u, 0x10260494u>>);
BOTW_EXPORT(
    0x030a0d98,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104861f8u, 0x10490b20u, 0x10260670u>>);
BOTW_EXPORT(
    0x030a4b68,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485d64u, 0x10492380u, 0x10260a58u>>);
BOTW_EXPORT(
    0x030a5078,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485d54u, 0x1049238cu, 0x10260c1cu>>);
BOTW_EXPORT(
    0x030a9ae8,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485d40u, 0x10492348u, 0x10260fb0u>>);
BOTW_EXPORT(
    0x030b7608,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1027a53cu>>);
BOTW_EXPORT(
    0x030b76c8,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1027a53cu>>);
BOTW_EXPORT(
    0x030b8588,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104924b8u, 0x104924bcu, 0x1027a74cu>,
                                 RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1027a6ecu>,
                                 RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1027a674u>>);
BOTW_EXPORT(
    0x030becf0,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104863ccu, 0x1049134cu, 0x1027b1acu>>);
BOTW_EXPORT(
    0x030bf84c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485d44u, 0x10490d30u, 0x1027b238u>>);
BOTW_EXPORT(
    0x030c2d94,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485d68u, 0x10492004u, 0x1027b498u>>);
BOTW_EXPORT(
    0x030c6544,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048f5ccu, 0x104924f4u, 0x1027b8d4u>>);
BOTW_EXPORT(
    0x030c8768,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048f64cu, 0x10492500u, 0x1027bba4u>>);
BOTW_EXPORT(
    0x030d9f64,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104863dcu, 0x104915e4u, 0x1027c9bcu>>);
BOTW_EXPORT(
    0x030da1f0,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104863dcu, 0x104915e4u, 0x1027ca2cu>>);
BOTW_EXPORT(
    0x030db888,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104861f8u, 0x10490b20u, 0x1027cb8cu>>);
BOTW_EXPORT(
    0x039c8b54,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104974b4u, 0x104974b8u, 0x10350accu>,
                                 RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x10350954u>,
                                 RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x103505d4u>>);
BOTW_EXPORT(
    0x039e778c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485e28u, 0x10486b20u, 0x10353c58u>>);
BOTW_EXPORT(
    0x03a0308c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104974d0u, 0x104974ccu, 0x10355a38u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10355a28u>>);
BOTW_EXPORT(
    0x03a0f9c8,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104974d8u, 0x104974d4u, 0x10356ee0u>,
                                 RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10356ed0u>>);
BOTW_EXPORT(
    0x03a41948,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1035d968u>>);
BOTW_EXPORT(
    0x03a43554,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104974b4u, 0x104974b8u, 0x1035df0cu>,
                                 RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1035de7cu>,
                                 RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1035ddf4u>>);
BOTW_EXPORT(
    0x03a91f88,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486730u, 0x10490b5cu, 0x10363bf8u>>);
BOTW_EXPORT(
    0x03ae7834,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10489478u, 0x10490b60u, 0x1036d998u>>);
BOTW_EXPORT(
    0x03af60b8,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486778u, 0x10493ad8u, 0x1036e818u>,
                                 RuntimeTypeInfo::TypeNode<0x10486774u, 0x10493ad4u, 0x1036e6e0u>>);
BOTW_EXPORT(
    0x03af6ee0,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048677cu, 0x10493adcu, 0x1036e818u>,
                                 RuntimeTypeInfo::TypeNode<0x10486774u, 0x10493ad4u, 0x1036e6e0u>>);
BOTW_EXPORT(
    0x03af7cf0,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486780u, 0x104975f4u, 0x1036e818u>,
                                 RuntimeTypeInfo::TypeNode<0x10486774u, 0x10493ad4u, 0x1036e6e0u>>);
BOTW_EXPORT(
    0x03afd648,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486724u, 0x10493a70u, 0x1036ee60u>,
                                 RuntimeTypeInfo::TypeNode<0x10486778u, 0x10493ad8u, 0x1036ee90u>,
                                 RuntimeTypeInfo::TypeNode<0x10486774u, 0x10493ad4u, 0x1036ede8u>>);
BOTW_EXPORT(
    0x03afe47c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486728u, 0x10493a74u, 0x1036ee70u>,
                                 RuntimeTypeInfo::TypeNode<0x1048677cu, 0x10493adcu, 0x1036ee90u>,
                                 RuntimeTypeInfo::TypeNode<0x10486774u, 0x10493ad4u, 0x1036ede8u>>);
BOTW_EXPORT(
    0x03aff318,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048672cu, 0x104975f0u, 0x1036ee80u>,
                                 RuntimeTypeInfo::TypeNode<0x10486780u, 0x104975f4u, 0x1036ee90u>,
                                 RuntimeTypeInfo::TypeNode<0x10486774u, 0x10493ad4u, 0x1036ede8u>>);
BOTW_EXPORT(
    0x03b30ef0,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490ba4u, 0x10493bd8u, 0x10372cf4u>>);
BOTW_EXPORT(
    0x03b30f2c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10490ba8u, 0x10493bd0u, 0x10372cf4u>>);
BOTW_EXPORT(
    0x03bb4a40,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104940b4u, 0x104953e8u, 0x103c8e94u>>);
BOTW_EXPORT(
    0x03bbf094,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048a8a4u, 0x10494e50u, 0x103cd2c4u>>);
BOTW_EXPORT(
    0x03bcf328,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104974b4u, 0x104974b8u, 0x103ce758u>,
                                 RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x103ce580u>,
                                 RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x103ce290u>>);
BOTW_EXPORT(
    0x03bd8e0c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104876d4u, 0x104876d0u, 0x103ced04u>>);
BOTW_EXPORT(
    0x03be04e4,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x104974b4u, 0x104974b8u, 0x103cf270u>,
                                 RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x103cf1b8u>,
                                 RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x103cf130u>>);
BOTW_EXPORT(
    0x03beaf50,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048a8bcu, 0x10497b58u, 0x103cfc64u>>);
BOTW_EXPORT(
    0x03bebe38,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048a8bcu, 0x10497b58u, 0x103d0044u>>);
BOTW_EXPORT(
    0x03bed230,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048a8bcu, 0x10497b58u, 0x103d046cu>>);
BOTW_EXPORT(
    0x04215328,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10486f8cu, 0x1049265cu, 0x10418570u>,
                                 RuntimeTypeInfo::TypeNode<0x104867c8u, 0x1049160cu, 0x10418560u>,
                                 RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x10418550u>,
                                 RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x10418540u>>);
BOTW_EXPORT(
    0x03249258,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102982c8u>,
                                 RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102982b8u>>);
BOTW_EXPORT(
    0x0421688c,
    &checkDerivedRuntimeTypeInfo<RuntimeTypeInfo::TypeNode<0x1048620cu, 0x10490d28u, 0x10418720u>>);

} // namespace sead

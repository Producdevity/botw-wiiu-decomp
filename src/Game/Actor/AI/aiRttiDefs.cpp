// Dual-mode Wii U / native layout.
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

template <typename... Nodes>
bool checkRttiChain(const void*, const sead::RuntimeTypeInfo::Interface* type) {
    return sead::RuntimeTypeInfo::checkChain<Nodes...>(type);
}

} // namespace

BOTW_EXPORT(
    0x024c6414,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b1f4u, 0x1048b1f8u, 0x100c841cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b1ecu, 0x1048b1f0u, 0x100c840cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b1e4u, 0x1048b1e8u, 0x100c83fcu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c83ecu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c83dcu>>));
BOTW_EXPORT(
    0x024cb1f8,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b22cu, 0x1048b230u, 0x100c8bf0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b224u, 0x1048b228u, 0x100c8be0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b21cu, 0x1048b220u, 0x100c8bd0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b214u, 0x1048b218u, 0x100c8bc0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c8bb0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c8ba0u>>));
BOTW_EXPORT(
    0x024cc3d8,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b258u, 0x1048b254u, 0x100c8f68u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b250u, 0x1048b24cu, 0x100c8f58u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b248u, 0x1048b244u, 0x100c8f48u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c8f38u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c8f28u>>));
BOTW_EXPORT(
    0x024cdca0,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b270u, 0x1048b26cu, 0x100c9154u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b268u, 0x1048b264u, 0x100c9144u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x100c90ecu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c90dcu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c90ccu>>));
BOTW_EXPORT(
    0x024d179c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b2b0u, 0x1048b2acu, 0x100c9accu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b2a8u, 0x1048b2a4u, 0x100c9abcu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b2a0u, 0x1048b29cu, 0x100c9aacu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c9a9cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c9a8cu>>));
BOTW_EXPORT(
    0x024dd63c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b2f4u, 0x1048b2f8u, 0x100cb110u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b2f0u, 0x1048b2ecu, 0x100cb100u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b2a0u, 0x1048b29cu, 0x100cb0f0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cb0e0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cb0d0u>>));
BOTW_EXPORT(
    0x024f17e4,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b440u, 0x1048b444u, 0x100ce448u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b438u, 0x1048b43cu, 0x100ce438u>,
                     sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100ce400u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ce3f0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ce3e0u>>));
BOTW_EXPORT(
    0x024f59ec,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b458u, 0x1048b45cu, 0x100cecb8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b438u, 0x1048b43cu, 0x100cec78u>,
                     sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100cec18u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cec08u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ceb90u>>));
BOTW_EXPORT(
    0x024f9f4c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b4b0u, 0x1048b4b4u, 0x100cfbe0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b4a8u, 0x1048b4acu, 0x100cfbd0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b4a0u, 0x1048b4a4u, 0x100cfbc0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b498u, 0x1048b49cu, 0x100cfbb0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x100cfb90u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cfb80u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cfaa0u>>));
BOTW_EXPORT(
    0x024fddbc,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b4a8u, 0x1048b4acu, 0x100d01a4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b4a0u, 0x1048b4a4u, 0x100d017cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b498u, 0x1048b49cu, 0x100d016cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x100d0114u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d0104u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d00f4u>>));
BOTW_EXPORT(
    0x024ff0ac,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b4c0u, 0x1048b4c4u, 0x100d08d0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b480u, 0x1048b484u, 0x100d08c0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100d0880u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d0870u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d0860u>>));
BOTW_EXPORT(
    0x025004c0,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b4f0u, 0x1048b4f4u, 0x100d0fb4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b4e8u, 0x1048b4ecu, 0x100d0fa4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b4e0u, 0x1048b4e4u, 0x100d0f94u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d0f84u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d0f74u>>));
BOTW_EXPORT(
    0x02503ea0,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b510u, 0x1048b514u, 0x100d190cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b508u, 0x1048b50cu, 0x100d18e4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100d1894u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d1884u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d1874u>>));
BOTW_EXPORT(
    0x0250cee0,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b5a0u, 0x1048b5a4u, 0x100d3398u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b598u, 0x1048b59cu, 0x100d3388u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b590u, 0x1048b594u, 0x100d3378u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d3368u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d3358u>>));
BOTW_EXPORT(
    0x0250d63c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b5b8u, 0x1048b5bcu, 0x100d3578u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b15cu, 0x1048b160u, 0x100d3568u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b154u, 0x1048b158u, 0x100d3558u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d3548u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d3538u>>));
BOTW_EXPORT(
    0x0250e034,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b5f0u, 0x1048b5f4u, 0x100d3a28u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b5e8u, 0x1048b5ecu, 0x100d3a18u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x100d3a08u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d39f8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d39e8u>>));
BOTW_EXPORT(
    0x02510758,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b610u, 0x1048b614u, 0x100d41e8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b608u, 0x1048b60cu, 0x100d41d8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100d41b8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d41a8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d4198u>>));
BOTW_EXPORT(
    0x0253c360,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b790u, 0x1048b794u, 0x100d9300u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b788u, 0x1048b78cu, 0x100d92f0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x100d92e0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d92d0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d92c0u>>));
BOTW_EXPORT(
    0x02543370,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b814u, 0x1048b818u, 0x100daae8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b80cu, 0x1048b810u, 0x100daad8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b804u, 0x1048b808u, 0x100daac8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100daab8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100daaa8u>>));
BOTW_EXPORT(
    0x0255a818,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b224u, 0x1048b228u, 0x100de7b8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b21cu, 0x1048b220u, 0x100de7a8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b214u, 0x1048b218u, 0x100de798u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100de788u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100de778u>>));
BOTW_EXPORT(
    0x025644bc,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048ba10u, 0x1048ba14u, 0x100e0d10u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b80cu, 0x1048b810u, 0x100e0d00u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b804u, 0x1048b808u, 0x100e0cf0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e0ce0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e0cd0u>>));
BOTW_EXPORT(
    0x02568f2c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048ba7cu, 0x1048ba78u, 0x100e1658u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048ba74u, 0x1048ba70u, 0x100e1648u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b1a4u, 0x1048b1a8u, 0x100e1628u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e1618u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e1608u>>));
BOTW_EXPORT(
    0x0256dd04,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048bab0u, 0x1048bab4u, 0x100e26a4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048baa8u, 0x1048baacu, 0x100e2694u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b8dcu, 0x1048b8d8u, 0x100e2674u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e2664u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e2654u>>));
BOTW_EXPORT(
    0x0256f3f0,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048bac0u, 0x1048babcu, 0x100e2910u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048baa8u, 0x1048baacu, 0x100e2900u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b8dcu, 0x1048b8d8u, 0x100e2890u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e2880u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e2870u>>));
BOTW_EXPORT(
    0x02574d7c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048badcu, 0x1048bae0u, 0x100e2c90u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048baa8u, 0x1048baacu, 0x100e2c80u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b8dcu, 0x1048b8d8u, 0x100e2c10u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e2c00u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e2bf0u>>));
BOTW_EXPORT(
    0x0258c240,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048bbe0u, 0x1048bbe4u, 0x100e6db0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048bbd8u, 0x1048bbdcu, 0x100e6da0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100e6d90u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e6d80u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e6d70u>>));
BOTW_EXPORT(
    0x025d080c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048bdbcu, 0x1048bdc0u, 0x100eec28u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048bdb4u, 0x1048bdb8u, 0x100eec18u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048bdacu, 0x1048bdb0u, 0x100eec08u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048bda4u, 0x1048bda8u, 0x100eebf8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100eebe8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100eebd8u>>));
BOTW_EXPORT(
    0x025f1df0,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048be38u, 0x1048be34u, 0x100f1e6cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b788u, 0x1048b78cu, 0x100f1e5cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x100f1e3cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f1e2cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f1e1cu>>));
BOTW_EXPORT(
    0x025fd0ac,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048beb4u, 0x1048beb8u, 0x100f3dc4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048beacu, 0x1048beb0u, 0x100f3db4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048bea4u, 0x1048bea8u, 0x100f3da4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f3d94u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f3d84u>>));
BOTW_EXPORT(
    0x026056f4,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048bf04u, 0x1048bf08u, 0x100f5064u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048be28u, 0x1048be24u, 0x100f5054u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048bc40u, 0x1048bc44u, 0x100f5034u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f5024u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f5014u>>));
BOTW_EXPORT(
    0x02616638,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048bfc4u, 0x1048bfc8u, 0x100f763cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048bfbcu, 0x1048bfc0u, 0x100f762cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048bfacu, 0x1048bfb0u, 0x100f761cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f760cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f75fcu>>));
BOTW_EXPORT(
    0x02620538,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c014u, 0x1048c018u, 0x100f8e14u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c00cu, 0x1048c010u, 0x100f8e04u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x100f8de4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f8dd4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f8dc4u>>));
BOTW_EXPORT(
    0x026281ac,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c04cu, 0x1048c050u, 0x100fa158u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048bbd8u, 0x1048bbdcu, 0x100fa148u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100fa138u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fa128u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fa118u>>));
BOTW_EXPORT(
    0x0265ad8c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c258u, 0x1048c25cu, 0x10102180u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c00cu, 0x1048c010u, 0x10102170u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x10102150u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10102140u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10102130u>>));
BOTW_EXPORT(
    0x02661e98,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c2a8u, 0x1048c2acu, 0x10103328u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c298u, 0x1048c29cu, 0x101032f0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x101032b8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101032a8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10103298u>>));
BOTW_EXPORT(
    0x02664780,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c2ccu, 0x1048c2d0u, 0x10103a6cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c2c4u, 0x1048c2c8u, 0x10103a5cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c2bcu, 0x1048c2c0u, 0x10103a2cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10103a1cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10103a0cu>>));
BOTW_EXPORT(
    0x02679310,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c370u, 0x1048c374u, 0x10106c64u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c368u, 0x1048c36cu, 0x10106c54u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10486e8cu, 0x10486e90u, 0x10106c44u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10106c34u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10106c24u>>));
BOTW_EXPORT(
    0x0267cbb0,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c44cu, 0x1048c450u, 0x10107d18u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c444u, 0x1048c448u, 0x10107d08u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x10107cf8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10107ce8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10107cd8u>>));
BOTW_EXPORT(
    0x02684df0,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c478u, 0x1048c474u, 0x10108bc0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c470u, 0x1048c46cu, 0x10108bb0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b6fcu, 0x1048b700u, 0x10108ba0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10108b90u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10108b80u>>));
BOTW_EXPORT(
    0x02686d50,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c484u, 0x1048c488u, 0x10109158u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c478u, 0x1048c474u, 0x10109148u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c470u, 0x1048c46cu, 0x10109138u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b6fcu, 0x1048b700u, 0x10109128u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10109118u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10109108u>>));
BOTW_EXPORT(
    0x02687fbc,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c490u, 0x1048c48cu, 0x10109350u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c478u, 0x1048c474u, 0x10109340u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c470u, 0x1048c46cu, 0x10109330u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b6fcu, 0x1048b700u, 0x10109320u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10109310u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10109300u>>));
BOTW_EXPORT(
    0x0268b7c4,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c4acu, 0x1048c4b0u, 0x10109e38u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b788u, 0x1048b78cu, 0x10109e28u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x10109e18u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10109e08u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10109df8u>>));
BOTW_EXPORT(
    0x026c7fdc,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c654u, 0x1048c658u, 0x1011200cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c64cu, 0x1048c650u, 0x10111ffcu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x10111fdcu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10111fccu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10111fbcu>>));
BOTW_EXPORT(
    0x026c8b74,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c664u, 0x1048c668u, 0x10112210u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c65cu, 0x1048c660u, 0x10112200u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x101121f0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101121e0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101121d0u>>));
BOTW_EXPORT(
    0x026cc3c8,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c69cu, 0x1048c6a0u, 0x10112b4cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048bcb0u, 0x1048bcb4u, 0x10112b3cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x10112b1cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10112b0cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10112afcu>>));
BOTW_EXPORT(
    0x026d2fd8,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c6d4u, 0x1048c6d8u, 0x10113a40u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b5d0u, 0x1048b5d4u, 0x10113a30u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b5c8u, 0x1048b5ccu, 0x10113a20u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10113a10u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10113a00u>>));
BOTW_EXPORT(
    0x026de124,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c758u, 0x1048c75cu, 0x10115b18u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b30cu, 0x1048b310u, 0x10115b08u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b304u, 0x1048b308u, 0x10115af8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10115ae8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10115ad8u>>));
BOTW_EXPORT(
    0x026df3f8,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c768u, 0x1048c76cu, 0x10115edcu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048ba10u, 0x1048ba14u, 0x10115eccu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b80cu, 0x1048b810u, 0x10115ebcu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b804u, 0x1048b808u, 0x10115eacu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10115e9cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10115e8cu>>));
BOTW_EXPORT(
    0x026e6d24,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c7c4u, 0x1048c7c8u, 0x101173b0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b2a8u, 0x1048b2a4u, 0x101173a0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b2a0u, 0x1048b29cu, 0x10117390u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10117380u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10117370u>>));
BOTW_EXPORT(
    0x02713f8c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048c86cu, 0x1048c870u, 0x1011b360u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b498u, 0x1048b49cu, 0x1011b300u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x1011b2e0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011b2d0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011b2c0u>>));
BOTW_EXPORT(
    0x02747ce4,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048cb14u, 0x1048cb18u, 0x10122c10u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b498u, 0x1048b49cu, 0x10122c00u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x10122bd0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10122bc0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10122bb0u>>));
BOTW_EXPORT(
    0x027592c0,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048cbd0u, 0x1048cbd4u, 0x101254bcu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048cbc8u, 0x1048cbccu, 0x101254acu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048cbc0u, 0x1048cbc4u, 0x1012549cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012548cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012547cu>>));
BOTW_EXPORT(
    0x0275a0ec,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048cbd8u, 0x1048cbdcu, 0x10125960u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048cbc8u, 0x1048cbccu, 0x10125950u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048cbc0u, 0x1048cbc4u, 0x10125940u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10125930u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10125920u>>));
BOTW_EXPORT(
    0x02769088,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048cc94u, 0x1048cc98u, 0x10128a08u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c298u, 0x1048c29cu, 0x101289f8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x101289e8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101289d8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101289c8u>>));
BOTW_EXPORT(
    0x027845b4,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048cda0u, 0x1048cda4u, 0x1012bd6cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048cd98u, 0x1048cd9cu, 0x1012bd5cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b82cu, 0x1048b828u, 0x1012bd4cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012bd3cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012bd2cu>>));
BOTW_EXPORT(
    0x027d8758,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048cf18u, 0x1048cf1cu, 0x10133c2cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c65cu, 0x1048c660u, 0x10133c1cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x10133bfcu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10133becu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10133bdcu>>));
BOTW_EXPORT(
    0x027dd6b4,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048cf44u, 0x1048cf48u, 0x10134830u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b200u, 0x1048cf40u, 0x101347c0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x10134780u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10134770u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101346f8u>>));
BOTW_EXPORT(
    0x027e3c00,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048cf84u, 0x1048cf88u, 0x10135938u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048cba0u, 0x1048cba4u, 0x10135928u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x10135908u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101358f8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101358e8u>>));
BOTW_EXPORT(
    0x027f98a4,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048b1a4u, 0x1048b1a8u, 0x10138c40u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10138c30u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10138c20u>>));
BOTW_EXPORT(
    0x027ff3c0,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d0f0u, 0x1048d0f4u, 0x1013a0c8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d0e8u, 0x1048d0ecu, 0x1013a0b8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d0e0u, 0x1048d0e4u, 0x1013a0a8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013a098u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013a088u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013a078u>>));
BOTW_EXPORT(
    0x0280167c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d118u, 0x1048d114u, 0x1013a614u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d108u, 0x1048d104u, 0x1013a5d4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d0e0u, 0x1048d0e4u, 0x1013a5c4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013a5b4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013a5a4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013a594u>>));
BOTW_EXPORT(
    0x02805464,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d108u, 0x1048d104u, 0x1013a8bcu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d0e0u, 0x1048d0e4u, 0x1013a89cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013a88cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013a87cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013a86cu>>));
BOTW_EXPORT(
    0x0280ba3c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d0e8u, 0x1048d0ecu, 0x1013b308u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d0e0u, 0x1048d0e4u, 0x1013b2b8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013b2a8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013b298u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013b288u>>));
BOTW_EXPORT(
    0x0280ecc8,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d2d8u, 0x1048d2dcu, 0x1013bec0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b5a0u, 0x1048b5a4u, 0x1013beb0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b598u, 0x1048b59cu, 0x1013bea0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b590u, 0x1048b594u, 0x1013be90u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013be80u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013be70u>>));
BOTW_EXPORT(
    0x0281312c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d310u, 0x1048d314u, 0x1013cb9cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d2c8u, 0x1048d2ccu, 0x1013cb8cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013cb6cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013cb5cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013cb4cu>>));
BOTW_EXPORT(
    0x02820a4c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d370u, 0x1048d374u, 0x1013e814u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d0f8u, 0x1048d0fcu, 0x1013e7c4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x1013e76cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013e75cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013e74cu>>));
BOTW_EXPORT(
    0x028374e0,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d4ccu, 0x1048d4d0u, 0x10141ad0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d4c4u, 0x1048d4c8u, 0x10141ac0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10486fb0u, 0x1048d4a0u, 0x10141ab0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10141aa0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10141a90u>>));
BOTW_EXPORT(
    0x02837fc4,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d4d8u, 0x1048d4dcu, 0x10141ee8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d4c4u, 0x1048d4c8u, 0x10141ed8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10486fb0u, 0x1048d4a0u, 0x10141ec8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10141eb8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10141ea8u>>));
BOTW_EXPORT(
    0x02838a04,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d4e0u, 0x1048d4e4u, 0x101420c0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d4c4u, 0x1048d4c8u, 0x101420a0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10486fb0u, 0x1048d4a0u, 0x10142090u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10142080u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10142070u>>));
BOTW_EXPORT(
    0x0283ab68,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d4f0u, 0x1048d4f4u, 0x101422f4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d4c4u, 0x1048d4c8u, 0x101422b4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10486fb0u, 0x1048d4a0u, 0x101422a4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10142294u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10142284u>>));
BOTW_EXPORT(
    0x0283b884,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d510u, 0x1048d514u, 0x10142870u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d4c4u, 0x1048d4c8u, 0x10142820u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10486fb0u, 0x1048d4a0u, 0x10142810u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10142800u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101427f0u>>));
BOTW_EXPORT(
    0x0283c5c4,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d520u, 0x1048d524u, 0x10142b18u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d0f8u, 0x1048d0fcu, 0x10142ac8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x10142a90u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10142a80u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10142a70u>>));
BOTW_EXPORT(
    0x0284ba10,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d620u, 0x1048d624u, 0x10144e38u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d608u, 0x1048d60cu, 0x10144e28u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c368u, 0x1048c36cu, 0x10144e18u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10486e8cu, 0x10486e90u, 0x10144e08u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10144df8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10144de8u>>));
BOTW_EXPORT(
    0x0284f034,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d668u, 0x1048d66cu, 0x10145c28u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b250u, 0x1048b24cu, 0x10145c18u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b248u, 0x1048b244u, 0x10145c08u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10145bf8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10145be8u>>));
BOTW_EXPORT(
    0x0284f478,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d670u, 0x1048d674u, 0x10145db8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b250u, 0x1048b24cu, 0x10145da8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b248u, 0x1048b244u, 0x10145d98u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10145d88u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10145d78u>>));
BOTW_EXPORT(
    0x02876e14,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d7ecu, 0x1048d7e8u, 0x1014b568u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b788u, 0x1048b78cu, 0x1014b558u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x1014b538u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014b528u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014b518u>>));
BOTW_EXPORT(
    0x02885604,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d858u, 0x1048d85cu, 0x1014d500u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b558u, 0x1048b55cu, 0x1014d4f0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x1014d4d0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014d4c0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014d4b0u>>));
BOTW_EXPORT(
    0x02887ec0,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048d870u, 0x1048d874u, 0x1014dc28u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048d858u, 0x1048d85cu, 0x1014dc18u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b558u, 0x1048b55cu, 0x1014dc08u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x1014dbf8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014dbe8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014dbd8u>>));
BOTW_EXPORT(
    0x028a0010,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048da30u, 0x1048da34u, 0x10152790u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c64cu, 0x1048c650u, 0x10152780u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x10152760u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10152750u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10152740u>>));
BOTW_EXPORT(
    0x028aa1ec,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048dab0u, 0x1048dab4u, 0x1015470cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048daa8u, 0x1048daacu, 0x101546fcu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048daa0u, 0x1048daa4u, 0x1015469cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015468cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015467cu>>));
BOTW_EXPORT(
    0x028abd84,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048dac8u, 0x1048daccu, 0x10154c18u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048dac0u, 0x1048dac4u, 0x10154c08u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10488fc8u, 0x1048c144u, 0x10154bf8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10154be8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10154bd8u>>));
BOTW_EXPORT(
    0x028bf59c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048db34u, 0x1048db30u, 0x1015724cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048daa0u, 0x1048daa4u, 0x1015722cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015721cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015720cu>>));
BOTW_EXPORT(
    0x028e567c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048dba8u, 0x1048dbacu, 0x1015b558u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b7c0u, 0x1048b7c4u, 0x1015b548u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b520u, 0x1048b524u, 0x1015b538u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015b528u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015b518u>>));
BOTW_EXPORT(
    0x028ea55c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048dbe0u, 0x1048dbe4u, 0x1015c26cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048bf8cu, 0x1048bf90u, 0x1015c25cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x1015c24cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015c23cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015c21cu>>));
BOTW_EXPORT(
    0x028f6f04,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048dc50u, 0x1048dc54u, 0x1015de00u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c02cu, 0x1048c030u, 0x1015ddf0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x1015dde0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015ddd0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015ddc0u>>));
BOTW_EXPORT(
    0x02900d54,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048dcb4u, 0x1048dcb8u, 0x1015f664u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c65cu, 0x1048c660u, 0x1015f654u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x1015f644u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015f634u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015f624u>>));
BOTW_EXPORT(
    0x029013e4,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048dcbcu, 0x1048dcc0u, 0x1015f828u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c708u, 0x1048c70cu, 0x1015f818u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c700u, 0x1048c704u, 0x1015f808u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015f7f8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015f7e8u>>));
BOTW_EXPORT(
    0x02914560,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048dd94u, 0x1048dd98u, 0x101632b8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048dd8cu, 0x1048dd90u, 0x101632a8u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048dd74u, 0x1048dd78u, 0x10163298u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10163288u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10163278u>>));
BOTW_EXPORT(
    0x0292bc98,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048df54u, 0x1048df58u, 0x10168570u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048df4cu, 0x1048df50u, 0x10168560u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x10168550u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10168540u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10168530u>>));
BOTW_EXPORT(
    0x0292dab4,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048df64u, 0x1048df68u, 0x10168a5cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048cf68u, 0x1048cf64u, 0x10168a4cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x10168a3cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10168a2cu>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10168a1cu>>));
BOTW_EXPORT(
    0x02937924,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048e070u, 0x1048e074u, 0x1016ace4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048dea8u, 0x1048dea4u, 0x1016acd4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048cba8u, 0x1048cbacu, 0x1016acc4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016acb4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016aca4u>>));
BOTW_EXPORT(
    0x0294ae7c,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048e114u, 0x1048e110u, 0x1016ce58u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048be28u, 0x1048be24u, 0x1016ce48u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048bc40u, 0x1048bc44u, 0x1016ce38u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016ce28u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016ce18u>>));
BOTW_EXPORT(
    0x02960e28,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048e160u, 0x1048e164u, 0x1016e5e0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048e050u, 0x1048e054u, 0x1016e5d0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048c4fcu, 0x1048c500u, 0x1016e5c0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016e5b0u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016e5a0u>>));
BOTW_EXPORT(
    0x0296c890,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048e224u, 0x1048e228u, 0x101705a4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048e21cu, 0x1048e220u, 0x10170594u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048e214u, 0x1048e218u, 0x10170584u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10170574u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10170564u>>));
BOTW_EXPORT(
    0x02980398,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1048e2e8u, 0x1048e2ecu, 0x10173a78u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b878u, 0x1048b87cu, 0x10173a68u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1048b854u, 0x1048b850u, 0x10173a58u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10173a48u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10173a38u>>));
BOTW_EXPORT(
    0x02bfcfe8,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x10490174u, 0x10490648u, 0x101bda70u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1049016cu, 0x10490644u, 0x101bda60u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10490160u, 0x10490638u, 0x101bda50u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101bda40u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101bda30u>>));
BOTW_EXPORT(
    0x02bfd9e4,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x10490178u, 0x10490650u, 0x101bdd58u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10490170u, 0x1049064cu, 0x101bdd48u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1049016cu, 0x10490644u, 0x101bdd38u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10490160u, 0x10490638u, 0x101bdd28u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101bdd18u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101bdd08u>>));
BOTW_EXPORT(
    0x02bff264,
    (&checkRttiChain<sead::RuntimeTypeInfo::TypeNode<0x1049017cu, 0x10490654u, 0x101be214u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10490170u, 0x1049064cu, 0x101be204u>,
                     sead::RuntimeTypeInfo::TypeNode<0x1049016cu, 0x10490644u, 0x101be1f4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10490160u, 0x10490638u, 0x101be1e4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101be1d4u>,
                     sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101be1c4u>>));

} // namespace uking::ai

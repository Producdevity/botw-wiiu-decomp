// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "botw/abi.h"
#include "prim/seadRuntimeTypeInfo.h"

namespace ksys {

namespace {

template <typename... Nodes>
[[maybe_unused]] bool checkDerivedRuntimeTypeInfo(const void* self,
                                                  const sead::RuntimeTypeInfo::Interface* type) {
    (void)self;
    return sead::RuntimeTypeInfo::checkChain<Nodes...>(type);
}

} // namespace

BOTW_EXPORT(0x02aa9c94,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101a19ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101a19bcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101a19acu>>));
BOTW_EXPORT(0x02ae50e0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048651cu, 0x10486520u, 0x101a85d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104862b8u, 0x10486534u, 0x101a8584u>>));
BOTW_EXPORT(0x02af05d0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486254u, 0x10486510u, 0x101a8838u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048624cu, 0x104864acu, 0x101a87b0u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048623cu, 0x104864a8u, 0x101a8790u>>));
BOTW_EXPORT(0x02af06d4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486258u, 0x10486b80u, 0x101a88b0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486244u, 0x10486b84u, 0x101a8790u>>));
BOTW_EXPORT(0x02af074c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048625cu, 0x10490298u, 0x101a88c0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486250u, 0x10490294u, 0x101a87c0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486240u, 0x1048b124u, 0x101a8790u>>));
BOTW_EXPORT(0x02af3724,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486524u, 0x10486528u, 0x101a8d08u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486538u, 0x1048653cu, 0x101a8cf8u>>));
BOTW_EXPORT(0x02af85a4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485ce0u, 0x10485ce4u, 0x101a8fc0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101a8f60u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485cd0u, 0x10485cd4u, 0x101a8e70u>>));
BOTW_EXPORT(0x02af90a4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104862b8u, 0x10486534u, 0x101a9700u>>));
BOTW_EXPORT(0x02afb0dc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048624cu, 0x104864acu, 0x101a97e0u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048623cu, 0x104864a8u, 0x101a97b0u>>));
BOTW_EXPORT(0x02afb1c0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486250u, 0x10490294u, 0x101a97f0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486240u, 0x1048b124u, 0x101a97b0u>>));
BOTW_EXPORT(0x02afbc44,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104867b0u, 0x104868dcu, 0x101a9a14u>,
                sead::RuntimeTypeInfo::TypeNode<0x104867acu, 0x104868d8u, 0x101a9a04u>>));
BOTW_EXPORT(0x02afc968,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104865c0u, 0x1048706cu, 0x101a9aa0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e98u, 0x1048652cu, 0x101a9a90u>>));
BOTW_EXPORT(0x02afd01c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048b0acu, 0x1048b0a8u, 0x101a9bc0u>,
                sead::RuntimeTypeInfo::TypeNode<0x104862b8u, 0x10486534u, 0x101a9ba0u>>));
BOTW_EXPORT(0x02afddf8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486b90u, 0x104902a8u, 0x101a9cc8u>,
                sead::RuntimeTypeInfo::TypeNode<0x104862b8u, 0x10486534u, 0x101a9ca8u>>));
BOTW_EXPORT(0x02b04c5c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485ce8u, 0x10485cecu, 0x101aa19cu>>));
BOTW_EXPORT(0x02b051c8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485ce8u, 0x10485cecu, 0x101aa21cu>>));
BOTW_EXPORT(0x02b06cc4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486794u, 0x104868c4u, 0x101aa2ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x104862b8u, 0x10486534u, 0x101aa2acu>>));
BOTW_EXPORT(0x02b08268,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048cfe4u, 0x1048cfe8u, 0x101aa3ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486330u, 0x10486334u, 0x101aa3dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ce0u, 0x10485ce4u, 0x101aa3bcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101aa3acu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485cd0u, 0x10485cd4u, 0x101aa39cu>>));
BOTW_EXPORT(0x02b0d75c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048b0c8u, 0x1048b0c4u, 0x101ab0e0u>,
                sead::RuntimeTypeInfo::TypeNode<0x104862b8u, 0x10486534u, 0x101ab0c0u>>));
BOTW_EXPORT(0x02b0f028,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048aa30u, 0x1048aa34u, 0x101ab1e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104862b8u, 0x10486534u, 0x101ab1c4u>>));
BOTW_EXPORT(0x02b14b60,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487c50u, 0x10487c54u, 0x101ab634u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eccu, 0x10487120u, 0x101ab504u>>));
BOTW_EXPORT(0x02b14bd8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048b5b0u, 0x1048b5b4u, 0x101ab664u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487c50u, 0x10487c54u, 0x101ab634u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eccu, 0x10487120u, 0x101ab504u>>));
BOTW_EXPORT(0x02b30c78,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10488a20u, 0x10488a24u, 0x101ac924u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eccu, 0x10487120u, 0x101ac83cu>>));
BOTW_EXPORT(0x02b32704,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10488914u, 0x10488918u, 0x101acc04u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eccu, 0x10487120u, 0x101acbf4u>>));
BOTW_EXPORT(0x02b3c2e4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104899fcu, 0x10490304u, 0x101ad9c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eccu, 0x10487120u, 0x101ad9b8u>>));
BOTW_EXPORT(0x02b44bd0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10488cc8u, 0x10488cccu, 0x101ae550u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eccu, 0x10487120u, 0x101ae470u>>));
BOTW_EXPORT(0x02b4c1d0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486fbcu, 0x1048712cu, 0x101aea84u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eccu, 0x10487120u, 0x101ae944u>>));
BOTW_EXPORT(0x02b52cfc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104872e0u, 0x104872e4u, 0x101af250u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e9cu, 0x10486518u, 0x101af240u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e98u, 0x1048652cu, 0x101af230u>>));
BOTW_EXPORT(0x02dc6b30,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049139cu, 0x104913a0u, 0x101eb4a0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487c1cu, 0x104913acu, 0x101eb480u>>));
BOTW_EXPORT(0x02dcf63c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490e64u, 0x10490e68u, 0x101ec4b0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490e5cu, 0x10490e60u, 0x101ec4a0u>>));
BOTW_EXPORT(0x02dcf6b4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490e70u, 0x104913d0u, 0x101ec4e0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490e6cu, 0x104913d4u, 0x101ec4a0u>>));
BOTW_EXPORT(0x02ddcb24,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490e54u, 0x10490e58u, 0x101ec9e8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490e64u, 0x10490e68u, 0x101ec9c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490e5cu, 0x10490e60u, 0x101ec8e8u>>));
BOTW_EXPORT(0x02ddf110,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104913c0u, 0x104915acu, 0x101ed7c4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490e64u, 0x10490e68u, 0x101ed7b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490e5cu, 0x10490e60u, 0x101ed7a4u>>));
BOTW_EXPORT(0x02de4314,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486450u, 0x1048b630u, 0x101ee3f0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486448u, 0x1048b62cu, 0x101ee3d0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486418u, 0x1048b628u, 0x101ee3c0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486218u, 0x1048b624u, 0x101ee3b0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486204u, 0x1048b620u, 0x101ee3a0u>>));
BOTW_EXPORT(0x02de52fc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104915ccu, 0x104915c8u, 0x101ee584u>,
                sead::RuntimeTypeInfo::TypeNode<0x104915c4u, 0x104915c0u, 0x101ee4dcu>>));
BOTW_EXPORT(0x02de5f4c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104915d4u, 0x104915d0u, 0x101ee6d8u>,
                sead::RuntimeTypeInfo::TypeNode<0x104915c4u, 0x104915c0u, 0x101ee6a8u>>));
BOTW_EXPORT(0x02de632c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490b44u, 0x10490b48u, 0x101ee7a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490b2cu, 0x10490b64u, 0x101ee764u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489478u, 0x10490b60u, 0x101ee754u>>));
BOTW_EXPORT(0x02de6af4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486448u, 0x1048b62cu, 0x101ee914u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486418u, 0x1048b628u, 0x101ee904u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486218u, 0x1048b624u, 0x101ee8f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486204u, 0x1048b620u, 0x101ee8e4u>>));
BOTW_EXPORT(0x02e37bb0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490b50u, 0x10490b4cu, 0x10213c88u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490b2cu, 0x10490b64u, 0x10213c48u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489478u, 0x10490b60u, 0x10213c38u>>));
BOTW_EXPORT(0x02e37cbc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490b3cu, 0x10490b40u, 0x10213dd4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490b68u, 0x10490b6cu, 0x10213dc4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490b2cu, 0x10490b64u, 0x10213db4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489478u, 0x10490b60u, 0x10213da4u>>));
BOTW_EXPORT(0x02e389e4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104915c4u, 0x104915c0u, 0x10213ee0u>>));
BOTW_EXPORT(0x02e4a2d8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491600u, 0x10491604u, 0x10215278u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x10215080u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x10214f50u>>));
BOTW_EXPORT(0x02e72ab8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491774u, 0x10491778u, 0x10217930u>,
                sead::RuntimeTypeInfo::TypeNode<0x104916d8u, 0x1049177cu, 0x10217888u>>));
BOTW_EXPORT(0x02e83290,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104916d8u, 0x1049177cu, 0x10217b34u>>));
BOTW_EXPORT(0x02eac8fc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02eac94c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104865ecu, 0x10491820u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02eac9c4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104865f0u, 0x10491824u, 0x10218f54u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865ecu, 0x10491820u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02eaca80,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104865f4u, 0x10491828u, 0x10218f54u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865ecu, 0x10491820u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02eacb3c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104865f8u, 0x1049182cu, 0x10218f54u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865ecu, 0x10491820u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02eacbf8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104865fcu, 0x1049184cu, 0x10218f54u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865ecu, 0x10491820u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02eaccb4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486600u, 0x10491858u, 0x10218f54u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865ecu, 0x10491820u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02eacd70,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486604u, 0x10491850u, 0x10218f54u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865ecu, 0x10491820u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02eace2c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486608u, 0x1049185cu, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02eacea4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048660cu, 0x10491860u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02eacf24,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486610u, 0x10491864u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02eacf9c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486614u, 0x10491868u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02ead014,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486618u, 0x1049186cu, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02ead08c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048661cu, 0x10491870u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02ead104,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486620u, 0x10491874u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02ead17c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486624u, 0x10491878u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02ead1f4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486628u, 0x1049187cu, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02ead26c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048662cu, 0x10491880u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02ead2e4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486630u, 0x10491884u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02ead380,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486634u, 0x10491888u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02ead400,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486638u, 0x1049188cu, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02ead480,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048663cu, 0x10491890u, 0x10218f44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865e8u, 0x10491854u, 0x10218dbcu>>));
BOTW_EXPORT(0x02ee7ed4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee7f18,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee7f90,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918a4u, 0x10491dd0u, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee8078,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918a8u, 0x10491dd4u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee81a8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918acu, 0x10491dd8u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee82d8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918b0u, 0x10491ddcu, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee8408,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918b4u, 0x10491de0u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee8538,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918b8u, 0x10491de4u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee8668,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918bcu, 0x10491de8u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee8798,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918c0u, 0x10491decu, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee88c8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918c4u, 0x10491df0u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee89f8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918c8u, 0x10491df4u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee8b28,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918ccu, 0x10491df8u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee8c58,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918d0u, 0x10491dfcu, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee8d88,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918d4u, 0x10491e00u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee8eb8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918d8u, 0x10491e04u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee8fe8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918dcu, 0x10491e08u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee9118,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918e0u, 0x10491e0cu, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee9248,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918e4u, 0x10491e10u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee9378,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918e8u, 0x10491e14u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee94a8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918ecu, 0x10491e18u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee95d8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918f0u, 0x10491e1cu, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee9708,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918f4u, 0x10491e20u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee984c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918f8u, 0x10491e24u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee9990,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104918fcu, 0x10491e28u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee9ad4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491900u, 0x10491e2cu, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee9c04,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491904u, 0x10491e30u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee9d34,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491908u, 0x10491e34u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee9e64,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049190cu, 0x10491e38u, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02ee9f40,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491910u, 0x10491e3cu, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02eea070,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491914u, 0x10491e40u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02eea1a0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491918u, 0x10491e44u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02eea2e4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049191cu, 0x10491e48u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02eea434,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491920u, 0x10491e4cu, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02eea57c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491924u, 0x10491e50u, 0x1021e6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104918a0u, 0x10491dccu, 0x1021e694u>,
                sead::RuntimeTypeInfo::TypeNode<0x1049189cu, 0x10491dc8u, 0x1021e3d4u>>));
BOTW_EXPORT(0x02f164ac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104916dcu, 0x10491eacu, 0x10223284u>>));
BOTW_EXPORT(0x02f164fc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491eb0u, 0x10491eb4u, 0x10223474u>,
                sead::RuntimeTypeInfo::TypeNode<0x104916d8u, 0x1049177cu, 0x10223284u>>));
BOTW_EXPORT(0x02f16574,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491ea0u, 0x10491ea4u, 0x10223484u>,
                sead::RuntimeTypeInfo::TypeNode<0x104916dcu, 0x10491eacu, 0x10223284u>>));
BOTW_EXPORT(0x02f34dc8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491978u, 0x1049197cu, 0x1022a1ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1022a1dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1022a1ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1022a1bcu>>));
BOTW_EXPORT(0x02f36ff4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490e90u, 0x10491fd0u, 0x1022a2d0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eb0u, 0x10491fc8u, 0x1022a290u>>));
BOTW_EXPORT(0x02f3706c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490e94u, 0x10491fd4u, 0x1022a348u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486264u, 0x10491fccu, 0x1022a290u>>));
BOTW_EXPORT(0x02f37f5c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104866a8u, 0x10491fdcu, 0x1022a524u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1022a514u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1022a504u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1022a4f4u>>));
BOTW_EXPORT(0x02f38060,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104866b0u, 0x10491fe0u, 0x1022a544u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866a8u, 0x10491fdcu, 0x1022a524u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1022a514u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1022a504u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1022a4f4u>>));
BOTW_EXPORT(0x02f381a8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104866b4u, 0x10491fc4u, 0x1022a524u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1022a514u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1022a504u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1022a4f4u>>));
BOTW_EXPORT(0x02f386c4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491fe4u, 0x10491fe8u, 0x1022a7f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1022a7e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1022a7d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1022a7c4u>>));
BOTW_EXPORT(0x02f38c48,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491e68u, 0x10491e64u, 0x1022a8c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1022a8b8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1022a8a8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1022a898u>>));
BOTW_EXPORT(0x02f3ac08,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491fecu, 0x10491ff0u, 0x1022aa20u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1022aa10u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1022aa00u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1022a9f0u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1022a9b0u>>));
BOTW_EXPORT(0x02f3cd04,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491ff4u, 0x10491ff8u, 0x1022b304u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1022b2f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1022b2e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1022b2d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1022b22cu>>));
BOTW_EXPORT(0x02f4421c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491814u, 0x10491ffcu, 0x1022bc08u>,
                sead::RuntimeTypeInfo::TypeNode<0x104916d8u, 0x1049177cu, 0x1022ba30u>>));
BOTW_EXPORT(0x02f44294,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491818u, 0x10492000u, 0x1022bc08u>,
                sead::RuntimeTypeInfo::TypeNode<0x104916d8u, 0x1049177cu, 0x1022ba30u>>));
BOTW_EXPORT(0x02f4430c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104917fcu, 0x10491800u, 0x1022bc18u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1022bbf8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1022bbe8u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1022bbd8u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1022ba30u>>));
BOTW_EXPORT(0x02f4c1dc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048f538u, 0x1048f534u, 0x1022ce48u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1022ce28u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1022ce18u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1022ce08u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1022cc80u>>));
BOTW_EXPORT(0x02f4fd50,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104917d8u, 0x104917dcu, 0x1022d9a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1022d994u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1022d984u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1022d974u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1022d934u>>));
BOTW_EXPORT(0x02f5c6ec,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104917e8u, 0x104917ecu, 0x1022e50cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1022e4fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1022e4ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1022e4dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1022e2ecu>>));
BOTW_EXPORT(0x02f6eba4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486710u, 0x104917f0u, 0x1022f5d0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1022f5c0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1022f5b0u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1022f5a0u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1022f318u>>));
BOTW_EXPORT(0x02f6feb4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492020u, 0x10492024u, 0x1023087cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023086cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023085cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023084cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023080cu>>));
BOTW_EXPORT(0x02f7b2dc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104916f0u, 0x10492028u, 0x1023114cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104916d8u, 0x1049177cu, 0x10230edcu>>));
BOTW_EXPORT(0x02f7b368,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104916f4u, 0x1049202cu, 0x1023114cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104916d8u, 0x1049177cu, 0x10230edcu>>));
BOTW_EXPORT(0x02f7b3f0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104916f8u, 0x10491804u, 0x1023115cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023110cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102310fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102310ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10230edcu>>));
BOTW_EXPORT(0x02f7c9a4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491808u, 0x1049180cu, 0x102323dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x102323ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102323bcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102323acu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023236cu>>));
BOTW_EXPORT(0x02f7e388,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491e58u, 0x10491e54u, 0x10232b64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10232b54u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10232b44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10232b34u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10232a8cu>>));
BOTW_EXPORT(0x02f840ac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104917f4u, 0x104917f8u, 0x102333ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x102333dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102333ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102333bcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10233244u>>));
BOTW_EXPORT(0x02f850d0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492030u, 0x10492034u, 0x10233dfcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10233decu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10233ddcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10233dccu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10233d8cu>>));
BOTW_EXPORT(0x02f86830,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492038u, 0x1049203cu, 0x10234504u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x102344f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102344e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102344d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023442cu>>));
BOTW_EXPORT(0x02f8778c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492040u, 0x10492044u, 0x10234bdcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10234bccu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10234bbcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10234bacu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10234b6cu>>));
BOTW_EXPORT(0x02f8abe0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491ed4u, 0x10492048u, 0x1023535cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104916d8u, 0x1049177cu, 0x10235254u>>));
BOTW_EXPORT(0x02f8acb8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491ed8u, 0x1049204cu, 0x1023535cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104916d8u, 0x1049177cu, 0x10235254u>>));
BOTW_EXPORT(0x02f8ad84,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491ec4u, 0x10491ec8u, 0x1023536cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023534cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023533cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023532cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10235254u>>));
BOTW_EXPORT(0x02f8c718,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10488414u, 0x10488418u, 0x10235d14u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10235d04u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10235cf4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10235ce4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10235c3cu>>));
BOTW_EXPORT(0x02f8db54,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048840cu, 0x10488410u, 0x1023669cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023668cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023667cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023666cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102365c4u>>));
BOTW_EXPORT(0x02f8ec38,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492050u, 0x10492054u, 0x10236dbcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10236dacu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10236d9cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10236d8cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10236d4cu>>));
BOTW_EXPORT(0x02f90c78,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048676cu, 0x10492058u, 0x10237478u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10237468u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10237458u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10237448u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10237408u>>));
BOTW_EXPORT(0x02f933e4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104916d0u, 0x104916ccu, 0x10237e6cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10237e2cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10237e1cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10237e0cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10237cfcu>>));
BOTW_EXPORT(0x02f936a4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104916e8u, 0x10492064u, 0x10237e7cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104916d8u, 0x1049177cu, 0x10237cfcu>>));
BOTW_EXPORT(0x02f95e18,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492084u, 0x10492088u, 0x102387a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10238794u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10238784u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10238774u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10238734u>>));
BOTW_EXPORT(0x02f96e1c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049208cu, 0x10492090u, 0x1023909cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023908cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023907cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023906cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023902cu>>));
BOTW_EXPORT(0x02f990cc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048f548u, 0x10492094u, 0x10239744u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10239734u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10239724u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10239714u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102396d4u>>));
BOTW_EXPORT(0x02f9b1f4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492098u, 0x1049209cu, 0x10239eb4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10239ea4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10239e94u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10239e84u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10239ddcu>>));
BOTW_EXPORT(0x02f9cbc8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104920a0u, 0x104920a4u, 0x1023a6dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023a6ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023a6bcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023a6acu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023a66cu>>));
BOTW_EXPORT(0x02f9e3c0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104920a8u, 0x104920acu, 0x1023af04u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023aef4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023aee4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023aed4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023ae94u>>));
BOTW_EXPORT(0x02f9f170,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104920b0u, 0x104920b4u, 0x1023b5d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023b5c4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023b5b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023b5a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023b564u>>));
BOTW_EXPORT(0x02fa0180,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104920b8u, 0x104920bcu, 0x1023bc6cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023bc5cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023bc4cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023bc3cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023bbfcu>>));
BOTW_EXPORT(0x02fa45dc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104916c4u, 0x104916c8u, 0x1023c3c4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023c3b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023c3a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023c394u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023c2ecu>>));
BOTW_EXPORT(0x02fa5588,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104920c0u, 0x104920c4u, 0x1023d394u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023d384u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023d374u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023d364u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023d324u>>));
BOTW_EXPORT(0x02fa6afc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489d78u, 0x10489d7cu, 0x1023daacu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023da9cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023da8cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023da7cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023d9d4u>>));
BOTW_EXPORT(0x02fa7d9c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104920c8u, 0x104920ccu, 0x1023e19cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023e18cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023e17cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023e16cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023e12cu>>));
BOTW_EXPORT(0x02fa9c1c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104920d0u, 0x104920d4u, 0x1023e860u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023e850u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023e840u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023e830u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023e7f0u>>));
BOTW_EXPORT(0x02faad60,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104920d8u, 0x104920dcu, 0x1023f10cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023f0fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023f0ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023f0dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023f09cu>>));
BOTW_EXPORT(0x02fabb60,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104920e0u, 0x104920e4u, 0x1023f7dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023f7ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023f7bcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023f7acu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023f76cu>>));
BOTW_EXPORT(0x02faca1c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104915f0u, 0x104920e8u, 0x1023fe7cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1023fe6cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1023fe5cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1023fe4cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1023fe0cu>>));
BOTW_EXPORT(0x02faf008,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104920ecu, 0x104920f0u, 0x10240584u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10240574u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10240564u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10240554u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102404acu>>));
BOTW_EXPORT(0x02fb8530,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486720u, 0x104920f4u, 0x10240f90u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10240f38u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10240f28u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10240f18u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10240d28u>>));
BOTW_EXPORT(0x02fb9ad4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486fe4u, 0x10486fe8u, 0x10241b3cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10241b2cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10241b1cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10241b0cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10241accu>>));
BOTW_EXPORT(0x02fbaeac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104917c8u, 0x104917ccu, 0x10242234u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10242224u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10242214u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10242204u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102421c4u>>));
BOTW_EXPORT(0x02fc6be4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486734u, 0x10488424u, 0x10242c40u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10242c30u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10242c20u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10242c10u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10242a00u>>));
BOTW_EXPORT(0x02fcca8c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049176cu, 0x10491770u, 0x10243b14u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10243b04u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10243af4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10243ae4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1024396cu>>));
BOTW_EXPORT(0x02fce8e4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492100u, 0x10492104u, 0x10244540u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10244530u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10244520u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10244510u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102444d0u>>));
BOTW_EXPORT(0x02fd2c24,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492118u, 0x1049211cu, 0x10244f3cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10244f2cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10244f1cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10244f0cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10244dccu>>));
BOTW_EXPORT(0x02fd433c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049201cu, 0x10492018u, 0x102458b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x102458a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10245894u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10245884u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102457dcu>>));
BOTW_EXPORT(0x02fd5e5c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491edcu, 0x10492120u, 0x10245facu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10245f9cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10245f8cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10245f7cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10245f3cu>>));
BOTW_EXPORT(0x02fd8aac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104920f8u, 0x104920fcu, 0x10246a14u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10246a04u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102469f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102469e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102468d4u>>));
BOTW_EXPORT(0x02fd994c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10488444u, 0x10488448u, 0x102472b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x102472a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10247294u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10247284u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10247244u>>));
BOTW_EXPORT(0x02fde614,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491eb8u, 0x10491ebcu, 0x10247a34u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10247a24u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10247a14u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10247a04u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102478f4u>>));
BOTW_EXPORT(0x02fdf7a0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492124u, 0x10492128u, 0x1024837cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1024836cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1024835cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1024834cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1024830cu>>));
BOTW_EXPORT(0x02fe06d8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049212cu, 0x10492130u, 0x10248a1cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10248a0cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102489fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102489ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102489acu>>));
BOTW_EXPORT(0x02fe873c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049175cu, 0x10491760u, 0x102492b0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10249258u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10249248u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10249238u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10249128u>>));
BOTW_EXPORT(0x02fe9c94,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492134u, 0x10492138u, 0x10249bd4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10249bc4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10249bb4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10249ba4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10249b64u>>));
BOTW_EXPORT(0x02feba80,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049181cu, 0x1049213cu, 0x1024a3f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1024a3e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1024a3d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1024a3c4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1024a284u>>));
BOTW_EXPORT(0x02ff9900,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491830u, 0x10491834u, 0x1024ac64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1024ac54u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1024ac44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1024ac34u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1024ab7cu>>));
BOTW_EXPORT(0x02ffdaec,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492140u, 0x10492144u, 0x1024bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1024bec8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1024beb8u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1024bea8u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1024bd00u>>));
BOTW_EXPORT(0x02ffecac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492148u, 0x1049214cu, 0x1024c8d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1024c8c4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1024c8b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1024c8a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1024c864u>>));
BOTW_EXPORT(0x03001010,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492150u, 0x10492154u, 0x1024cfbcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1024cfacu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1024cf9cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1024cf8cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1024cf4cu>>));
BOTW_EXPORT(0x03007fb0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492158u, 0x1049215cu, 0x1024db74u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1024daecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1024dadcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1024daccu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1024da8cu>>));
BOTW_EXPORT(0x0300d0f4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1024f0a8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1024f098u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1024f088u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1024efd8u>>));
BOTW_EXPORT(0x0300e064,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104917e0u, 0x104917e4u, 0x1024f73cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1024f72cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1024f71cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1024f70cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1024f6ccu>>));
BOTW_EXPORT(0x0300ee7c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491940u, 0x10491944u, 0x1024fde4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1024fdd4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1024fdc4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1024fdb4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1024fd74u>>));
BOTW_EXPORT(0x030105ec,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491948u, 0x1049194cu, 0x102504e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x102504d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102504c4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102504b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1025040cu>>));
BOTW_EXPORT(0x03013944,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049195cu, 0x10492184u, 0x10250d8cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104916d8u, 0x1049177cu, 0x10250c1cu>>));
BOTW_EXPORT(0x030139bc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491930u, 0x10491934u, 0x10250d9cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10250d4cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10250d3cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10250d2cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10250c1cu>>));
BOTW_EXPORT(0x030164e8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491954u, 0x10492188u, 0x102516f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104916d8u, 0x1049177cu, 0x102515b4u>>));
BOTW_EXPORT(0x030165dc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491938u, 0x1049193cu, 0x10251704u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x102516e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102516d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102516c4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102515b4u>>));
BOTW_EXPORT(0x0301b9a4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492190u, 0x10492194u, 0x10252194u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10252184u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10252174u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10252164u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10252044u>>));
BOTW_EXPORT(0x0301fdc0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491928u, 0x1049192cu, 0x10252dd4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10252dc4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10252db4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10252da4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10252bc4u>>));
BOTW_EXPORT(0x03021444,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492198u, 0x1049219cu, 0x10253614u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10253604u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102535f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102535e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102535a4u>>));
BOTW_EXPORT(0x030231bc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104921a0u, 0x104921a4u, 0x10253d0cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10253cfcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10253cecu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10253cdcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10253c9cu>>));
BOTW_EXPORT(0x03029ae8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049205cu, 0x10492060u, 0x10254690u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10254680u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10254670u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10254660u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10254480u>>));
BOTW_EXPORT(0x030307f8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048847cu, 0x10488480u, 0x10255540u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10255500u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102554f0u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102554e0u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10255300u>>));
BOTW_EXPORT(0x03031cd0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104921e0u, 0x104921e4u, 0x1025646cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x1025645cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1025644cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1025643cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10256394u>>));
BOTW_EXPORT(0x030399f0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104916ecu, 0x10491e9cu, 0x10256c1cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x10256c0cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10256bfcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10256becu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10256b44u>>));
BOTW_EXPORT(0x0303e400,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490e98u, 0x10491ec0u, 0x102577b8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x102577a8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10257798u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x10257788u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10257610u>>));
BOTW_EXPORT(0x0303f838,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104921e8u, 0x104921ecu, 0x102580dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x102580ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102580bcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102580acu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10258004u>>));
BOTW_EXPORT(0x03043b48,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490c20u, 0x104916c0u, 0x102587ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x102587dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102587ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102587bcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10258714u>>));
BOTW_EXPORT(0x03044d38,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104917d0u, 0x104917d4u, 0x102592e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486708u, 0x10486fecu, 0x102592d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102592c4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102592b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x10259274u>>));
BOTW_EXPORT(0x03045f60,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486754u, 0x10492180u, 0x10259948u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486448u, 0x1048b62cu, 0x10259938u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486418u, 0x1048b628u, 0x10259928u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486218u, 0x1048b624u, 0x10259918u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486204u, 0x1048b620u, 0x10259908u>>));
BOTW_EXPORT(0x0304771c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486274u, 0x10490d7cu, 0x10259af4u>>));
BOTW_EXPORT(0x0305c130,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x10259d60u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x10259d40u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x10259b98u>>));
BOTW_EXPORT(0x0305c1fc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049220cu, 0x10492210u, 0x10259ff8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x10259d60u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x10259d40u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x10259b98u>>));
BOTW_EXPORT(0x0305c3ac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492214u, 0x10492218u, 0x10259ff8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x10259d60u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x10259d40u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x10259b98u>>));
BOTW_EXPORT(0x0305c580,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049221cu, 0x10492220u, 0x10259ff8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x10259d60u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x10259d40u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x10259b98u>>));
BOTW_EXPORT(0x0305c730,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492224u, 0x10492228u, 0x10259ff8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x10259d60u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x10259d40u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x10259b98u>>));
BOTW_EXPORT(0x0305c8e0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049222cu, 0x10492230u, 0x10259ff8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x10259d60u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x10259d40u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x10259b98u>>));
BOTW_EXPORT(0x0305ca90,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492234u, 0x10492238u, 0x10259ff8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x10259d60u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x10259d40u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x10259b98u>>));
BOTW_EXPORT(0x0305cd58,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048675cu, 0x10487fa8u, 0x10259e68u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486758u, 0x10487fa4u, 0x10259b98u>>));
BOTW_EXPORT(0x0305ce08,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486760u, 0x104921f0u, 0x10259e68u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486758u, 0x10487fa4u, 0x10259b98u>>));
BOTW_EXPORT(0x03060b58,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490d74u, 0x10492244u, 0x1025acfcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x1025acacu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x1025ac9cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x1025ac5cu>>));
BOTW_EXPORT(0x03070d48,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104915f4u, 0x104915f8u, 0x1025c8dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104867c8u, 0x1049160cu, 0x1025c8ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1025c89cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1025c88cu>>));
BOTW_EXPORT(0x034fd294,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493c20u, 0x10493fccu, 0x102d0d18u>,
                sead::RuntimeTypeInfo::TypeNode<0x10493c1cu, 0x10493fc8u, 0x102d0d08u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x102d0cf8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102d0ce8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102d0cd8u>>));
BOTW_EXPORT(0x036f00e4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d68u, 0x10495d64u, 0x10306d68u>,
                sead::RuntimeTypeInfo::TypeNode<0x10495d50u, 0x10495d4cu, 0x10306be0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490498u, 0x10495d48u, 0x10306bd0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490494u, 0x10495d40u, 0x10306bc0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x10306b70u>>));
BOTW_EXPORT(0x03771d8c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486438u, 0x10495f08u, 0x1030e3f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486434u, 0x10495dfcu, 0x1030e3e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1030e3bcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1030e3acu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1030e36cu>>));
BOTW_EXPORT(0x037fc1e8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490becu, 0x10492658u, 0x1032063cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486f8cu, 0x1049265cu, 0x1032062cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104867c8u, 0x1049160cu, 0x1032061cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1032060cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x103205fcu>>));
BOTW_EXPORT(0x03966cfc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487434u, 0x10497364u, 0x10344880u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487410u, 0x10497360u, 0x10344870u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10344860u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10344850u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10344840u>>));
BOTW_EXPORT(0x03966f24,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10496c1cu, 0x1049736cu, 0x10344a2cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10487408u, 0x10497368u, 0x10344a1cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10344a0cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x103449fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x103449ecu>>));
BOTW_EXPORT(0x0396726c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487424u, 0x10497370u, 0x10344bd8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487408u, 0x10497368u, 0x10344bc8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10344bb8u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10344ba8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10344b98u>>));
BOTW_EXPORT(0x03967400,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487428u, 0x10497374u, 0x10344bd8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487408u, 0x10497368u, 0x10344bc8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10344bb8u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10344ba8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10344b98u>>));
BOTW_EXPORT(0x03967c38,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048740cu, 0x1049737cu, 0x10345040u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487408u, 0x10497368u, 0x10345030u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10345020u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10345010u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10345000u>>));
BOTW_EXPORT(0x03968d00,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048741cu, 0x10497384u, 0x10345414u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487410u, 0x10497360u, 0x10345404u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x103453f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x103453e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x103453d4u>>));
BOTW_EXPORT(0x039693d8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10496c14u, 0x10497388u, 0x103455b8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487408u, 0x10497368u, 0x103455a8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10345598u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10345588u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10345578u>>));
BOTW_EXPORT(0x0396956c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10496c18u, 0x1049738cu, 0x103455c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10496c14u, 0x10497388u, 0x103455b8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487408u, 0x10497368u, 0x103455a8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10345598u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10345588u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10345578u>>));
BOTW_EXPORT(0x03969c38,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048742cu, 0x10497390u, 0x10345a64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487408u, 0x10497368u, 0x10345a54u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10345a44u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10345a34u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10345a24u>>));
BOTW_EXPORT(0x0396a74c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487430u, 0x10497394u, 0x10345dacu>,
                sead::RuntimeTypeInfo::TypeNode<0x10487410u, 0x10497360u, 0x10345d9cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10345d8cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10345d7cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10345d6cu>>));
BOTW_EXPORT(0x0396aa48,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487444u, 0x10497398u, 0x10346004u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487410u, 0x10497360u, 0x10345ff4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10345fe4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10345fd4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10345fc4u>>));
BOTW_EXPORT(0x0396acc8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487440u, 0x1049739cu, 0x103461b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487408u, 0x10497368u, 0x103461a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10346194u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10346184u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10346174u>>));

} // namespace ksys

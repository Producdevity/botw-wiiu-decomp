// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "botw/abi.h"
#include "prim/seadRuntimeTypeInfo.h"

namespace ksys {

namespace {

template <typename Node>
[[maybe_unused]] const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfo(const void* self) {
    (void)self;
    return Node::get();
}

template <typename... Nodes>
[[maybe_unused]] bool checkDerivedRuntimeTypeInfo(const void* self,
                                                  const sead::RuntimeTypeInfo::Interface* type) {
    (void)self;
    return sead::RuntimeTypeInfo::checkChain<Nodes...>(type);
}

} // namespace

BOTW_EXPORT(0x03180ee4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048ba58u, 0x104927d0u, 0x1028b554u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486848u, 0x104927c8u, 0x1028b52cu>>));
BOTW_EXPORT(0x03183f88,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486c58u, 0x104927ccu, 0x1028b76cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486848u, 0x104927c8u, 0x1028b6ecu>>));
BOTW_EXPORT(0x03184a7c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048cd80u, 0x104927d4u, 0x1028b870u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486848u, 0x104927c8u, 0x1028b860u>>));
BOTW_EXPORT(0x03184fcc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048ba5cu, 0x104927d8u, 0x1028b94cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486848u, 0x104927c8u, 0x1028b93cu>>));
BOTW_EXPORT(0x031903a8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486d5cu, 0x10490d24u, 0x1028bf9cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485d48u, 0x10490d34u, 0x1028bf8cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485d44u, 0x10490d30u, 0x1028bf5cu>>));
BOTW_EXPORT(0x031a81cc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486418u, 0x1048b628u, 0x1028d4a0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486218u, 0x1048b624u, 0x1028d490u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486204u, 0x1048b620u, 0x1028d480u>>));
BOTW_EXPORT(0x031aecd8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048fd18u, 0x10492810u, 0x1028ddd8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1028dd60u>,
                sead::RuntimeTypeInfo::TypeNode<
                    0x10485ed0u, 0x10486d38u,
                    0x1028dd50u>>)); // ksys::eft::EmitEffectLoopAction::checkDerivedRuntimeTypeInfo
BOTW_EXPORT(
    0x031b035c,
    (&checkDerivedRuntimeTypeInfo<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe38u, 0x10492818u, 0x1028e584u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1028e574u>,
        sead::RuntimeTypeInfo::TypeNode<
            0x10485ed0u, 0x10486d38u,
            0x1028e564u>>)); // ksys::eft::OneTimeEffectLocaterAction::checkDerivedRuntimeTypeInfo
BOTW_EXPORT(0x031dc61c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492840u, 0x10492848u, 0x102927f8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486ac0u, 0x104914b8u, 0x102927e8u>>));
BOTW_EXPORT(0x031de1ec,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492844u, 0x1049284cu, 0x10292bd0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486ac0u, 0x104914b8u, 0x10292b58u>>));
BOTW_EXPORT(0x031dff04,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049153cu, 0x10491538u, 0x10292f90u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486ac0u, 0x104914b8u, 0x10292f80u>>));
BOTW_EXPORT(0x031f5e30,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104928ccu, 0x104928d0u, 0x10295298u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10295248u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485cd0u, 0x10485cd4u, 0x10295238u>>));
BOTW_EXPORT(0x031fadf8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048f528u, 0x10490d18u, 0x10295e38u>,
                sead::RuntimeTypeInfo::TypeNode<0x104863b0u, 0x10490d48u, 0x10295e28u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486398u, 0x10490d44u, 0x10295e08u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486394u, 0x10490d40u, 0x10295dd8u>>));
BOTW_EXPORT(0x03205fc0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x10296a28u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x10296848u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x10296768u>>));
BOTW_EXPORT(0x0320608c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104928e4u, 0x104928e8u, 0x10296b28u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x10296a28u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x10296848u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x10296768u>>));
BOTW_EXPORT(0x0340c5a8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048637cu, 0x10493bbcu, 0x102bfe50u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e28u, 0x10486b20u, 0x102bfd88u>>));
BOTW_EXPORT(0x0341bf64,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491394u, 0x10491398u, 0x102c149cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102c110cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102c10ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102c0e84u>>));
BOTW_EXPORT(0x0341c114,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102c110cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102c10ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102c0e84u>>));
BOTW_EXPORT(0x0341c1fc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493be0u, 0x10493be4u, 0x102c149cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102c110cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102c10ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102c0e84u>>));
BOTW_EXPORT(0x0341c3ac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493be8u, 0x10493becu, 0x102c149cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102c110cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102c10ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102c0e84u>>));
BOTW_EXPORT(0x0341c760,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493bf0u, 0x10493bf4u, 0x102c149cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102c110cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102c10ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102c0e84u>>));
BOTW_EXPORT(0x0341cb14,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493bf8u, 0x10493bfcu, 0x102c149cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102c110cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102c10ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102c0e84u>>));
BOTW_EXPORT(0x0341cec8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493c00u, 0x10493c04u, 0x102c149cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102c110cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102c10ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102c0e84u>>));
BOTW_EXPORT(0x0341d2e8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493c08u, 0x10493c0cu, 0x102c149cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102c110cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102c10ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102c0e84u>>));
BOTW_EXPORT(0x0341d754,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492650u, 0x10493c10u, 0x102c112cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x102c111cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102c10dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102c0e84u>>));
BOTW_EXPORT(0x03450464,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493c3cu, 0x10493c48u, 0x102c7e64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e94u, 0x10486bf8u, 0x102c7e54u>>));
BOTW_EXPORT(0x0345a21c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104871ecu, 0x10492624u, 0x102c8480u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048686cu, 0x10486f40u, 0x102c8470u>>));
BOTW_EXPORT(0x0345b3d8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048731cu, 0x10489ac8u, 0x102c84d8u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048686cu, 0x10486f40u, 0x102c84c8u>>));
BOTW_EXPORT(0x0345c260,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104881e8u, 0x104881e4u, 0x102c8618u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048686cu, 0x10486f40u, 0x102c8608u>>));
BOTW_EXPORT(0x0345ccb4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486f30u, 0x10486f34u, 0x102c866cu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048686cu, 0x10486f40u, 0x102c865cu>>));
BOTW_EXPORT(0x0345d81c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486cacu, 0x10486fc8u, 0x102c86c4u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048686cu, 0x10486f40u, 0x102c86b4u>>));
BOTW_EXPORT(0x0345e994,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486884u, 0x10492628u, 0x102c871cu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048686cu, 0x10486f40u, 0x102c870cu>>));
BOTW_EXPORT(0x0345f5ec,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104871f0u, 0x10493c5cu, 0x102c87b0u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048686cu, 0x10486f40u, 0x102c87a0u>>));
BOTW_EXPORT(0x03460724,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492630u, 0x1049262cu, 0x102c88dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048686cu, 0x10486f40u, 0x102c88ccu>>));
BOTW_EXPORT(0x034611ec,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049263cu, 0x10492638u, 0x102c8970u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048686cu, 0x10486f40u, 0x102c8960u>>));
BOTW_EXPORT(0x03461708,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486ce4u, 0x10493c64u, 0x102c89c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048686cu, 0x10486f40u, 0x102c89b8u>>));
BOTW_EXPORT(0x03462ad0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104871e4u, 0x1048a15cu, 0x102c8aa4u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048686cu, 0x10486f40u, 0x102c8a94u>>));
BOTW_EXPORT(0x03476068,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487140u, 0x10489444u, 0x102c945cu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048713cu, 0x10489440u, 0x102c944cu>>));
BOTW_EXPORT(0x0347a0d4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102c957cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102c955cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102c94d4u>>));
BOTW_EXPORT(0x0347a1a0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493c7cu, 0x10493c78u, 0x102c959cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102c957cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102c955cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102c94d4u>>));
BOTW_EXPORT(0x03490f98,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487348u, 0x10487344u, 0x102c9cf4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486598u, 0x10486cb0u, 0x102c9ce4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e94u, 0x10486bf8u, 0x102c9cd4u>>));
BOTW_EXPORT(0x03491298,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048b6d4u, 0x1048b6d8u, 0x102c9dbcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486598u, 0x10486cb0u, 0x102c9dacu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e94u, 0x10486bf8u, 0x102c9d9cu>>));
BOTW_EXPORT(0x03491614,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486ce0u, 0x10486cdcu, 0x102c9e88u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486598u, 0x10486cb0u, 0x102c9e78u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e94u, 0x10486bf8u, 0x102c9e68u>>));
BOTW_EXPORT(0x034918e0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486cc0u, 0x10486cbcu, 0x102c9f50u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486598u, 0x10486cb0u, 0x102c9f40u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e94u, 0x10486bf8u, 0x102c9f30u>>));
BOTW_EXPORT(0x03491c68,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486e54u, 0x104893bcu, 0x102ca018u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486598u, 0x10486cb0u, 0x102ca008u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e94u, 0x10486bf8u, 0x102c9ff8u>>));
BOTW_EXPORT(0x03491f8c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048b6e8u, 0x10493ca4u, 0x102ca0e0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486598u, 0x10486cb0u, 0x102ca0d0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e94u, 0x10486bf8u, 0x102ca0c0u>>));
BOTW_EXPORT(0x03492788,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048c2b8u, 0x104915e8u, 0x102ca19cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e94u, 0x10486bf8u, 0x102ca18cu>>));
BOTW_EXPORT(0x03493304,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486598u, 0x10486cb0u, 0x102ca274u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e94u, 0x10486bf8u, 0x102ca264u>>));
BOTW_EXPORT(0x034933b8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486580u, 0x1048f530u, 0x102ca2b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102ca264u>>));
BOTW_EXPORT(0x03493430,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486584u, 0x1048b128u, 0x102ca2b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102ca264u>>));
BOTW_EXPORT(0x034934a8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486588u, 0x1048b6dcu, 0x102ca2b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102ca264u>>));
BOTW_EXPORT(0x03493520,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048658cu, 0x104896f4u, 0x102ca2b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102ca264u>>));
BOTW_EXPORT(0x03493598,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486590u, 0x10492988u, 0x102ca2b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102ca264u>>));
BOTW_EXPORT(0x03493610,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486594u, 0x10493cacu, 0x102ca2b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102ca264u>>));
BOTW_EXPORT(0x0349e320,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486580u, 0x1048f530u, 0x102ca4dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102ca434u>>));
BOTW_EXPORT(0x0349e398,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486584u, 0x1048b128u, 0x102ca4dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102ca434u>>));
BOTW_EXPORT(0x0349e410,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486588u, 0x1048b6dcu, 0x102ca4dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102ca434u>>));
BOTW_EXPORT(0x0349e488,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048658cu, 0x104896f4u, 0x102ca4dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102ca434u>>));
BOTW_EXPORT(0x0349e500,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486590u, 0x10492988u, 0x102ca4dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102ca434u>>));
BOTW_EXPORT(0x0349e578,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486594u, 0x10493cacu, 0x102ca4dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102ca434u>>));
BOTW_EXPORT(0x0349eaf0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048c688u, 0x1048c684u, 0x102caef4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486598u, 0x10486cb0u, 0x102caee4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e94u, 0x10486bf8u, 0x102caed4u>>));
BOTW_EXPORT(0x034a29d0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493c38u, 0x10493c90u, 0x102cb0bcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10493c34u, 0x10493c8cu, 0x102cb0acu>>));
BOTW_EXPORT(0x034a50d8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493c98u, 0x10493c94u, 0x102cb364u>,
                sead::RuntimeTypeInfo::TypeNode<0x10493c34u, 0x10493c8cu, 0x102cb354u>>));
BOTW_EXPORT(0x034aa930,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048659cu, 0x10487208u, 0x102cb608u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486598u, 0x10486cb0u, 0x102cb5f8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e94u, 0x10486bf8u, 0x102cb5e8u>>));
BOTW_EXPORT(0x034aba3c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487210u, 0x1048720cu, 0x102cb6ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486cb4u, 0x104870f8u, 0x102cb6dcu>>));
BOTW_EXPORT(0x034ac7c4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493ca0u, 0x10493cb4u, 0x102cb768u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486cb4u, 0x104870f8u, 0x102cb758u>>));
BOTW_EXPORT(0x034ad120,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104871f8u, 0x104871f4u, 0x102cb89cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486cb4u, 0x104870f8u, 0x102cb88cu>>));
BOTW_EXPORT(0x034ae0f4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486cb8u, 0x10493cb8u, 0x102cb920u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486cb4u, 0x104870f8u, 0x102cb910u>>));
BOTW_EXPORT(0x034afb08,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486fd4u, 0x104881e0u, 0x102cb998u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486cb4u, 0x104870f8u, 0x102cb988u>>));
BOTW_EXPORT(0x034b113c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493ca8u, 0x10493cb0u, 0x102cba18u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486cb4u, 0x104870f8u, 0x102cba08u>>));
BOTW_EXPORT(0x034b32d0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048ca90u, 0x1048ca8cu, 0x102cbc28u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486cb4u, 0x104870f8u, 0x102cbc18u>>));
BOTW_EXPORT(0x034b3cf8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487100u, 0x104870fcu, 0x102cbcecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486cb4u, 0x104870f8u, 0x102cbcdcu>>));
BOTW_EXPORT(0x034b5350,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486580u, 0x1048f530u, 0x102cbdfcu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102cbdbcu>>));
BOTW_EXPORT(0x034d1ed8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486580u, 0x1048f530u, 0x102cd2e8u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102cd2a8u>>));
BOTW_EXPORT(0x034d3370,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492644u, 0x10492640u, 0x102cd438u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x102cd428u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102cd3b0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102cd380u>>));
BOTW_EXPORT(0x034eb0ac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493c14u, 0x10493f8cu, 0x102cf688u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x102cf678u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102cf668u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102cf658u>>));
BOTW_EXPORT(0x034eb634,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049282cu, 0x10492830u, 0x102cf748u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x102cf738u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102cf728u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102cf718u>>));
BOTW_EXPORT(0x034f3e04,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102cffc4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102cffa4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102cfeb4u>>));
BOTW_EXPORT(0x034f3ed0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493f94u, 0x10493f98u, 0x102d005cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eb0u, 0x10491fc8u, 0x102cfeb4u>>));
BOTW_EXPORT(0x034f3f48,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486428u, 0x10493f9cu, 0x102d008cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486424u, 0x10493f90u, 0x102cfeb4u>>));
BOTW_EXPORT(0x034f3fc0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048642cu, 0x10493fa0u, 0x102d008cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486424u, 0x10493f90u, 0x102cfeb4u>>));
BOTW_EXPORT(0x034f4038,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493fa4u, 0x10493fa8u, 0x102d0104u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102cffc4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102cffa4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102cfeb4u>>));
BOTW_EXPORT(0x034f9ebc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102d0338u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102d0318u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102d0238u>>));
BOTW_EXPORT(0x034f9f88,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493f94u, 0x10493f98u, 0x102d0368u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eb0u, 0x10491fc8u, 0x102d0238u>>));
BOTW_EXPORT(0x034fa000,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493fb8u, 0x10493fbcu, 0x102d03c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486274u, 0x10490d7cu, 0x102d0238u>>));
BOTW_EXPORT(0x034fa078,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493fa4u, 0x10493fa8u, 0x102d0500u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102d0338u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102d0318u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102d0238u>>));
BOTW_EXPORT(0x034fb904,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486428u, 0x10493f9cu, 0x102d092cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486424u, 0x10493f90u, 0x102d08fcu>>));
BOTW_EXPORT(0x034fb97c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048642cu, 0x10493fa0u, 0x102d092cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486424u, 0x10493f90u, 0x102d08fcu>>));
BOTW_EXPORT(0x034fc704,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493fb0u, 0x10493fb4u, 0x102d0a4cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486264u, 0x10491fccu, 0x102d09fcu>>));
BOTW_EXPORT(0x034fc77c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493fc0u, 0x10493fc4u, 0x102d0a5cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486280u, 0x10492664u, 0x102d0a0cu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048627cu, 0x10492660u, 0x102d09fcu>>));
BOTW_EXPORT(0x034fce1c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102d0c04u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102d0bd4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102d0ae4u>>));
BOTW_EXPORT(0x034fcee8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493be8u, 0x10493becu, 0x102d0c24u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102d0c04u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102d0bd4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102d0ae4u>>));
BOTW_EXPORT(0x034fd198,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493c1cu, 0x10493fc8u, 0x102d0d08u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x102d0cf8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102d0ce8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102d0cd8u>>));
BOTW_EXPORT(
    0x034fe70c,
    (&checkDerivedRuntimeTypeInfo<
        sead::RuntimeTypeInfo::TypeNode<0x1048fce8u, 0x10493fdcu, 0x102d10b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d10a8u>,
        sead::RuntimeTypeInfo::TypeNode<
            0x10485ed0u, 0x10486d38u,
            0x102d1098u>>)); // ksys::snd::CustomDuckingStartAction::checkDerivedRuntimeTypeInfo
BOTW_EXPORT(
    0x034ff5d4,
    (&checkDerivedRuntimeTypeInfo<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd34u, 0x10493fe8u, 0x102d1250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d1230u>,
        sead::RuntimeTypeInfo::TypeNode<
            0x10485ed0u, 0x10486d38u,
            0x102d1220u>>)); // ksys::snd::EnvSeEmitPointBirdPlayAction::checkDerivedRuntimeTypeInfo
BOTW_EXPORT(0x0354fce4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486c80u, 0x104912b4u, 0x102e087cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c7cu, 0x104912b0u, 0x102e07f4u>>));
BOTW_EXPORT(0x0354fdbc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104941c0u, 0x10494b18u, 0x102e088cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c80u, 0x104912b4u, 0x102e087cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c7cu, 0x104912b0u, 0x102e07f4u>>));
BOTW_EXPORT(0x03551464,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486c80u, 0x104912b4u, 0x102e0c60u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c7cu, 0x104912b0u, 0x102e0bd8u>>));
BOTW_EXPORT(0x0355153c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049406cu, 0x10494204u, 0x102e0c70u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c80u, 0x104912b4u, 0x102e0c60u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c7cu, 0x104912b0u, 0x102e0bd8u>>));
BOTW_EXPORT(0x03551ee0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048f114u, 0x10494238u, 0x102e0fc0u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048f110u, 0x104941d8u, 0x102e0fb0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c80u, 0x104912b4u, 0x102e0fa0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c7cu, 0x104912b0u, 0x102e0f90u>>));
BOTW_EXPORT(0x035561c0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10494148u, 0x1049420cu, 0x102e14ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c7cu, 0x104912b0u, 0x102e14acu>>));
BOTW_EXPORT(0x03557c6c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104940f4u, 0x10494b1cu, 0x102e176cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c7cu, 0x104912b0u, 0x102e167cu>>));
BOTW_EXPORT(0x0355832c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486c80u, 0x104912b4u, 0x102e19b8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c7cu, 0x104912b0u, 0x102e1998u>>));
BOTW_EXPORT(0x03558404,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104941b4u, 0x10494220u, 0x102e19c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c80u, 0x104912b4u, 0x102e19b8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c7cu, 0x104912b0u, 0x102e1998u>>));
BOTW_EXPORT(0x0355b8b8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493fe0u, 0x10493fe4u, 0x102e23d0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x102e23c0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485cd0u, 0x10485cd4u, 0x102e23b0u>>));
BOTW_EXPORT(0x0356cb4c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486580u, 0x1048f530u, 0x102e3530u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102e3458u>>));
BOTW_EXPORT(0x0358d2a0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104940bcu, 0x104953fcu, 0x102e5ce4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104940b0u, 0x104953f4u, 0x102e5cacu>>));
BOTW_EXPORT(0x0358d318,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104940c0u, 0x10495400u, 0x102e5cf4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104940b4u, 0x104953e8u, 0x102e5cacu>>));
BOTW_EXPORT(0x03591ae8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486580u, 0x1048f530u, 0x102e6750u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102e66f0u>>));
BOTW_EXPORT(0x035927d0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486c60u, 0x10495410u, 0x102e6a7cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x102e6a6cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102e6a5cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102e6a4cu>>));
BOTW_EXPORT(0x03594dc0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102e6c4cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102e6c2cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102e6ba4u>>));
BOTW_EXPORT(0x03594e8c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495414u, 0x10495418u, 0x102e6d9cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x102e6c4cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x102e6c2cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x102e6ba4u>>));
BOTW_EXPORT(0x03596720,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486df4u, 0x1049409cu, 0x102e729cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x102e728cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485cd0u, 0x10485cd4u, 0x102e727cu>>));
BOTW_EXPORT(0x03596f20,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10494d80u, 0x10494d84u, 0x102e77ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x102e77dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485cd0u, 0x10485cd4u, 0x102e77ccu>>));
BOTW_EXPORT(0x035c9a34,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104957ccu, 0x104957d0u, 0x102eac18u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486418u, 0x1048b628u, 0x102eac08u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486218u, 0x1048b624u, 0x102eabf8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486204u, 0x1048b620u, 0x102eabb8u>>));
BOTW_EXPORT(0x035d2604,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104957e4u, 0x104957e0u, 0x102eb940u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x102eb930u>>));
BOTW_EXPORT(0x035d2704,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104957e8u, 0x104957f4u, 0x102eb950u>,
                sead::RuntimeTypeInfo::TypeNode<0x104957e4u, 0x104957e0u, 0x102eb940u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x102eb930u>>));
BOTW_EXPORT(0x035d2850,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104957ecu, 0x104957f8u, 0x102eb960u>,
                sead::RuntimeTypeInfo::TypeNode<0x104957e8u, 0x104957f4u, 0x102eb950u>,
                sead::RuntimeTypeInfo::TypeNode<0x104957e4u, 0x104957e0u, 0x102eb940u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x102eb930u>>));
BOTW_EXPORT(0x035d29c0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104957f0u, 0x104957fcu, 0x102eb960u>,
                sead::RuntimeTypeInfo::TypeNode<0x104957e8u, 0x104957f4u, 0x102eb950u>,
                sead::RuntimeTypeInfo::TypeNode<0x104957e4u, 0x104957e0u, 0x102eb940u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x102eb930u>>));
BOTW_EXPORT(0x035d36ac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104957d8u, 0x10495800u, 0x102ec904u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485d40u, 0x10492348u, 0x102ec8e4u>>));
BOTW_EXPORT(0x035d5688,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490d04u, 0x1049136cu, 0x102ecb74u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x102ecb64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102ecb54u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102eca44u>>));
BOTW_EXPORT(0x035de398,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486ab8u, 0x10495858u, 0x102eeb88u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x102eeb78u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102eeb68u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102eeae0u>>));
BOTW_EXPORT(0x035e0128,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104927bcu, 0x10495a54u, 0x102ef12cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x102ef11cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102ef10cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102eefb4u>>));
BOTW_EXPORT(0x035e574c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104868acu, 0x10495b14u, 0x102ef864u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x102ef854u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102ef844u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102ef6ecu>>));
BOTW_EXPORT(0x035e7a28,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10488e34u, 0x10495b18u, 0x102f1580u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x102f1570u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102f1560u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102f14d8u>>));
BOTW_EXPORT(0x035e8aa4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048ca24u, 0x10495b1cu, 0x102f1accu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x102f1abcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102f1aacu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102f1a24u>>));
BOTW_EXPORT(0x035e9950,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493cecu, 0x10495b20u, 0x102f1e80u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x102f1e70u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102f1e60u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102f1dd8u>>));
BOTW_EXPORT(0x035eafac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048ce2cu, 0x10495b24u, 0x102f2304u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x102f22f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x102f22e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x102f225cu>>));
BOTW_EXPORT(0x035ecd20,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10491810u, 0x10495b2cu, 0x102f2b0cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102f2afcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102f2aecu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102f2aacu>>));
BOTW_EXPORT(0x035eda80,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492258u, 0x10495b30u, 0x102f30ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102f30dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102f30ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102f308cu>>));
BOTW_EXPORT(0x035ef4d4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492250u, 0x10495b34u, 0x102f3754u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102f3744u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102f3734u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102f368cu>>));
BOTW_EXPORT(0x035f1eb8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490b18u, 0x10490b1cu, 0x102f3d1cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102f3d0cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102f3cfcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102f3cbcu>>));
BOTW_EXPORT(0x035f3290,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486f94u, 0x10488388u, 0x102f510cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102f50fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102f50ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102f50acu>>));
BOTW_EXPORT(0x035f6168,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486f70u, 0x10486f74u, 0x102f575cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102f574cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102f573cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102f5694u>>));
BOTW_EXPORT(0x035f71ac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492254u, 0x10495b38u, 0x102f6184u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102f6174u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102f6164u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102f6124u>>));
BOTW_EXPORT(0x035fa394,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492200u, 0x10492204u, 0x102f6be4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102f6bd4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102f6bc4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102f6b84u>>));
BOTW_EXPORT(0x035fc938,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492248u, 0x10495b3cu, 0x102f729cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102f728cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102f727cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102f716cu>>));
BOTW_EXPORT(0x03601dd0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492240u, 0x104922d0u, 0x102f7e04u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102f7df4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102f7de4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102f7da4u>>));
BOTW_EXPORT(0x03604a90,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102f8b34u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102f8a24u>>));
BOTW_EXPORT(0x03608a94,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102f908cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102f904cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102f8f84u>>));
BOTW_EXPORT(0x0360c59c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049224cu, 0x10495b40u, 0x102fa1a8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102fa188u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102fa178u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102fa058u>>));
BOTW_EXPORT(0x036163b8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104921f8u, 0x104921fcu, 0x102fae0cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x102fad94u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866fcu, 0x10486f7cu, 0x102fad84u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866f8u, 0x10486f78u, 0x102fac74u>>));
BOTW_EXPORT(0x03621b5c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486df8u, 0x10495c28u, 0x102fc868u>,
                sead::RuntimeTypeInfo::TypeNode<0x104866ccu, 0x10491360u, 0x102fc778u>>));
BOTW_EXPORT(0x03624a88,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104928ecu, 0x10495c2cu, 0x102fcd14u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486540u, 0x10492318u, 0x102fcd04u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485d40u, 0x10492348u, 0x102fcce4u>>));
BOTW_EXPORT(0x036257d4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104867d8u, 0x104928e0u, 0x102fced8u>,
                sead::RuntimeTypeInfo::TypeNode<0x104865a4u, 0x10492314u, 0x102fcec8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485d40u, 0x10492348u, 0x102fcea8u>>));
BOTW_EXPORT(0x0362e6cc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486580u, 0x1048f530u, 0x102fd48cu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102fd43cu>>));
BOTW_EXPORT(0x0362e744,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486584u, 0x1048b128u, 0x102fd48cu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102fd43cu>>));
BOTW_EXPORT(0x0362e7bc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486588u, 0x1048b6dcu, 0x102fd48cu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102fd43cu>>));
BOTW_EXPORT(0x0362e868,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486558u, 0x10495c48u, 0x102fd4fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486550u, 0x104927ecu, 0x102fd4ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486548u, 0x104927e4u, 0x102fd43cu>>));
BOTW_EXPORT(0x0362e924,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048655cu, 0x10495c4cu, 0x102fd4fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486550u, 0x104927ecu, 0x102fd4ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486548u, 0x104927e4u, 0x102fd43cu>>));
BOTW_EXPORT(0x0362ea38,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486560u, 0x10495c50u, 0x102fd4fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486550u, 0x104927ecu, 0x102fd4ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486548u, 0x104927e4u, 0x102fd43cu>>));
BOTW_EXPORT(0x0362eb5c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486564u, 0x10495c54u, 0x102fd4fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486550u, 0x104927ecu, 0x102fd4ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486548u, 0x104927e4u, 0x102fd43cu>>));
BOTW_EXPORT(0x0362ec20,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486568u, 0x10495c58u, 0x102fd4fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486550u, 0x104927ecu, 0x102fd4ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486548u, 0x104927e4u, 0x102fd43cu>>));
BOTW_EXPORT(0x0362ed34,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486570u, 0x10495c60u, 0x102fd4fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486550u, 0x104927ecu, 0x102fd4ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486548u, 0x104927e4u, 0x102fd43cu>>));
BOTW_EXPORT(0x0363186c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486580u, 0x1048f530u, 0x102fdfb0u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102fdef8u>>));
BOTW_EXPORT(0x036319d4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104865a0u, 0x10495c64u, 0x102fdf70u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e98u, 0x1048652cu, 0x102fdef8u>>));
BOTW_EXPORT(0x03637758,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486580u, 0x1048f530u, 0x102fe798u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x102fe6f8u>>));
BOTW_EXPORT(0x036377d0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104865c0u, 0x1048706cu, 0x102fe718u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e98u, 0x1048652cu, 0x102fe6f8u>>));
BOTW_EXPORT(0x0363af14,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486e24u, 0x10486e28u, 0x102fead0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486544u, 0x10486e30u, 0x102feac0u>>));
BOTW_EXPORT(0x0364f294,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486e24u, 0x10486e28u, 0x10300828u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486544u, 0x10486e30u, 0x10300818u>>));
BOTW_EXPORT(0x03664784,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486580u, 0x1048f530u, 0x10301bf4u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x10301b84u>>));
BOTW_EXPORT(0x03664818,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048af3cu, 0x10495c84u, 0x10301ba4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486550u, 0x104927ecu, 0x10301b94u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486548u, 0x104927e4u, 0x10301b84u>>));
BOTW_EXPORT(0x03670738,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486580u, 0x1048f530u, 0x103024f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x10302494u>>));
BOTW_EXPORT(0x036707b0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486584u, 0x1048b128u, 0x103024f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x10302494u>>));
BOTW_EXPORT(0x03670828,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486588u, 0x1048b6dcu, 0x103024f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x10302494u>>));
BOTW_EXPORT(0x036708a0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048658cu, 0x104896f4u, 0x103024f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x10302494u>>));
BOTW_EXPORT(0x0367094c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104867a0u, 0x10495c9cu, 0x103024b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486550u, 0x104927ecu, 0x103024a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486548u, 0x104927e4u, 0x10302494u>>));
BOTW_EXPORT(0x03670a18,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104867a4u, 0x10495ca0u, 0x103024b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486550u, 0x104927ecu, 0x103024a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486548u, 0x104927e4u, 0x10302494u>>));
BOTW_EXPORT(0x036ba680,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486344u, 0x10486b2cu, 0x10304b68u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e28u, 0x10486b20u, 0x10304a88u>>));
BOTW_EXPORT(0x036eff94,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d60u, 0x10495d5cu, 0x10306be0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490498u, 0x10495d48u, 0x10306bd0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490494u, 0x10495d40u, 0x10306bc0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x10306b70u>>));
BOTW_EXPORT(0x0370acac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d70u, 0x10495da8u, 0x1030aac8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x1030aab8u>>));
BOTW_EXPORT(0x0371b364,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486430u, 0x10495ddcu, 0x1030b6b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1030b6a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1030b694u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1030b5ecu>>));
BOTW_EXPORT(0x037233d8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x037234a4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e30u, 0x10495e34u, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x0372366c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e38u, 0x10495e3cu, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x03723980,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e40u, 0x10495e44u, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x03723b48,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e48u, 0x10495e4cu, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x03723d10,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e50u, 0x10495e54u, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x03724124,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e58u, 0x10495e5cu, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x03724414,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e60u, 0x10495e64u, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x037245dc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e68u, 0x10495e6cu, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x037247a4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e70u, 0x10495e74u, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x03724ed4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e78u, 0x10495e7cu, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x03725b08,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e80u, 0x10495e84u, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x03726148,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e88u, 0x10495e8cu, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x03727728,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e90u, 0x10495e94u, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x03727af4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e98u, 0x10495e9cu, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x03727ec0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495ea0u, 0x10495ea4u, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x0372853c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495ea8u, 0x10495eacu, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x0372a310,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495eb0u, 0x10495eb4u, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x0372aa4c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495eb8u, 0x10495ebcu, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x0372b188,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495ec0u, 0x10495ec4u, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x0372b8c4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495ec8u, 0x10495eccu, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x0372c14c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495ed0u, 0x10495ed4u, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x0372c518,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495ed8u, 0x10495edcu, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x0372ce5c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495ee0u, 0x10495ee4u, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x0372d228,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495ee8u, 0x10495eecu, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x0372d5f4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495ef0u, 0x10495ef4u, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x0372d9a8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495ef8u, 0x10495efcu, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x0372e0b4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495f00u, 0x10495f04u, 0x1030c130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1030bef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1030bed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1030bcc0u>>));
BOTW_EXPORT(0x03771798,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486434u, 0x10495dfcu, 0x1030e3e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1030e3bcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1030e3acu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1030e36cu>>));
BOTW_EXPORT(0x037751d8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490600u, 0x10495df8u, 0x10316cd4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x10316cc4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x10316cb4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x10316c2cu>>));
BOTW_EXPORT(0x03776e9c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048892cu, 0x10495decu, 0x103173c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x103173b8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x103173a8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x10317300u>>));
BOTW_EXPORT(0x03779dcc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486b08u, 0x10495de8u, 0x10317a14u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x10317a04u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x103179f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x103178e4u>>));
BOTW_EXPORT(0x0377e72c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f0cu, 0x10495de0u, 0x10318008u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x10317ff8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x10317fe8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x10317ed8u>>));
BOTW_EXPORT(0x0377f2c0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10488600u, 0x10495e00u, 0x10318994u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x10318984u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x10318974u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x10318954u>>));
BOTW_EXPORT(0x03794998,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10319d94u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10319d84u>>));
BOTW_EXPORT(0x037b4a78,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1031a238u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1031a218u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x10319fa0u>>));
BOTW_EXPORT(0x037b4b58,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493be0u, 0x10493be4u, 0x1031a3b8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1031a238u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1031a218u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x10319fa0u>>));
BOTW_EXPORT(0x037b4d58,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1031a268u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485cd0u, 0x10485cd4u, 0x10319fa0u>>));
BOTW_EXPORT(0x037b7b28,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486284u, 0x10495f14u, 0x1031b46cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486264u, 0x10491fccu, 0x1031b3ccu>>));
BOTW_EXPORT(0x037b9174,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1031b5a0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1031b590u>>));
BOTW_EXPORT(0x037d1f5c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490bd8u, 0x10490d20u, 0x1031cac0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486208u, 0x10490b24u, 0x1031caa0u>,
                sead::RuntimeTypeInfo::TypeNode<0x104861f8u, 0x10490b20u, 0x1031ca70u>>));
BOTW_EXPORT(0x037d3b0c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048f544u, 0x10490d1cu, 0x1031d0bcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486208u, 0x10490b24u, 0x1031d0acu>,
                sead::RuntimeTypeInfo::TypeNode<0x104861f8u, 0x10490b20u, 0x1031d09cu>>));
BOTW_EXPORT(0x037d4b94,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490d70u, 0x104928dcu, 0x1031d2c0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486388u, 0x1049232cu, 0x1031d2b0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486384u, 0x10492344u, 0x1031d238u>>));
BOTW_EXPORT(0x037d7c68,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486280u, 0x10492664u, 0x1031d914u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048627cu, 0x10492660u, 0x1031d904u>>));
BOTW_EXPORT(0x037e54f4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048642cu, 0x10493fa0u, 0x1031e7a0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486424u, 0x10493f90u, 0x1031e770u>>));
BOTW_EXPORT(0x037e556c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104867d0u, 0x1049645cu, 0x1031e7f0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eb0u, 0x10491fc8u, 0x1031e770u>>));
BOTW_EXPORT(0x037e55e4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104867d4u, 0x1048b0d4u, 0x1031e800u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1031e790u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1031e780u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1031e770u>>));
BOTW_EXPORT(0x037e5a68,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1031eea8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1031ee98u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1031ee88u>>));
BOTW_EXPORT(0x037e7b18,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485eb8u, 0x10496464u, 0x1031ef68u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eb4u, 0x10496460u, 0x1031ef38u>>));
BOTW_EXPORT(0x037e7b90,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485ebcu, 0x10496468u, 0x1031ef68u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eb4u, 0x10496460u, 0x1031ef38u>>));
BOTW_EXPORT(0x037e7c08,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485ec0u, 0x1049646cu, 0x1031ef68u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eb4u, 0x10496460u, 0x1031ef38u>>));
BOTW_EXPORT(0x037f3bd8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049648cu, 0x10496490u, 0x1031f7fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486264u, 0x10491fccu, 0x1031f524u>>));
BOTW_EXPORT(0x037f407c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1031f694u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1031f5ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1031f524u>>));
BOTW_EXPORT(0x037f4148,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048680cu, 0x10493bdcu, 0x1031f74cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486208u, 0x10490b24u, 0x1031f554u>,
                sead::RuntimeTypeInfo::TypeNode<0x104861f8u, 0x10490b20u, 0x1031f524u>>));
BOTW_EXPORT(0x037f4598,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10496470u, 0x10496494u, 0x1031f7ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486274u, 0x10490d7cu, 0x1031f524u>>));
BOTW_EXPORT(0x037f4610,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049647cu, 0x10496498u, 0x1031f7ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486274u, 0x10490d7cu, 0x1031f524u>>));
BOTW_EXPORT(0x037f4688,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493be8u, 0x10493becu, 0x1031f9fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1031f694u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1031f5ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1031f524u>>));
BOTW_EXPORT(0x037fbb70,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10496470u, 0x10496494u, 0x10320130u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486274u, 0x10490d7cu, 0x1031ff58u>>));
BOTW_EXPORT(0x03801fbc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486580u, 0x1048f530u, 0x10320a28u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x103208b8u>>));
BOTW_EXPORT(0x038021dc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x103209e8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x103209c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x103208b8u>>));
BOTW_EXPORT(0x038022a8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104964c8u, 0x104964c4u, 0x10320aa8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x103209e8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x103209c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x103208b8u>>));
BOTW_EXPORT(0x03802458,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104964d0u, 0x104964ccu, 0x10320aa8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x103209e8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x103209c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x103208b8u>>));
BOTW_EXPORT(0x03802608,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104964d8u, 0x104964d4u, 0x10320aa8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x103209e8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x103209c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x103208b8u>>));
BOTW_EXPORT(0x038027b8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104964e0u, 0x104964dcu, 0x10320aa8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x103209e8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x103209c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x103208b8u>>));
BOTW_EXPORT(0x03802968,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104964e8u, 0x104964e4u, 0x10320aa8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x103209e8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x103209c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x103208b8u>>));
BOTW_EXPORT(0x03802b18,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104964f0u, 0x104964ecu, 0x10320aa8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x103209e8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x103209c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x103208b8u>>));
BOTW_EXPORT(0x03802cfc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104964f8u, 0x104964f4u, 0x10320aa8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x103209e8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x103209c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x103208b8u>>));
BOTW_EXPORT(0x0380d1fc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x10321990u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x10321980u>>));
BOTW_EXPORT(0x03815acc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048f65cu, 0x10493cd8u, 0x10321f84u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e94u, 0x10486bf8u, 0x10321f74u>>));
BOTW_EXPORT(0x0381d8fc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x103225f8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x103225e8u>>));
BOTW_EXPORT(0x0384b048,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486380u, 0x10496648u, 0x10325ef8u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048637cu, 0x10493bbcu, 0x10325ed8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e28u, 0x10486b20u, 0x10325ce8u>>));
BOTW_EXPORT(0x0385adc4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486898u, 0x10492ce8u, 0x10327ff8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ce8u, 0x10485cecu, 0x10327fd8u>>));
BOTW_EXPORT(0x0385be8c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495f18u, 0x1049664cu, 0x103280e8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x103280d8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x103280c8u>>));
BOTW_EXPORT(0x038627ac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104873e8u, 0x10495dc8u, 0x103282e0u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873e4u, 0x10495dc4u, 0x103282d0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x103282c0u>>));
BOTW_EXPORT(0x03863904,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104873f0u, 0x10495dd0u, 0x103284f0u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873e8u, 0x10495dc8u, 0x103284e0u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873e4u, 0x10495dc4u, 0x103284d0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x103284c0u>>));
BOTW_EXPORT(0x03865c14,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104873ecu, 0x10495dccu, 0x10328778u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873e8u, 0x10495dc8u, 0x10328768u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873e4u, 0x10495dc4u, 0x10328758u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10328748u>>));
BOTW_EXPORT(0x038660b4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048745cu, 0x1049666cu, 0x10328948u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487448u, 0x10496658u, 0x10328938u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10328928u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10328918u>>));
BOTW_EXPORT(0x038667a0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048744cu, 0x10496654u, 0x10328ae8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487448u, 0x10496658u, 0x10328ad8u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10328ac8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10328ab8u>>));
BOTW_EXPORT(0x03867c38,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104873fcu, 0x10495dd8u, 0x10328c90u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10328c80u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10328c70u>>));
BOTW_EXPORT(0x03868f38,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487400u, 0x10496678u, 0x10328e28u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10328e18u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10328e08u>>));
BOTW_EXPORT(0x0386965c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487418u, 0x10496680u, 0x10328fb0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10328fa0u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10328f90u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10328f80u>>));
BOTW_EXPORT(0x038827a8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1032b960u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1032b930u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1032b8a8u>>));
BOTW_EXPORT(0x0388287c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10496694u, 0x10496698u, 0x1032ba50u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1032b960u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1032b930u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1032b8a8u>>));
BOTW_EXPORT(0x03882a50,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486cf4u, 0x1049669cu, 0x1032b9f8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1032b940u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1032b920u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1032b8a8u>>));
BOTW_EXPORT(0x03888258,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1032c550u>,
                sead::RuntimeTypeInfo::TypeNode<
                    0x10485ee8u, 0x10486a8cu,
                    0x1032c540u>>)); // sead::DirectResource::checkDerivedRuntimeTypeInfo
BOTW_EXPORT(0x03888eb0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1032c5e8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1032c5c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1032c540u>>));
BOTW_EXPORT(0x03888f7c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104966a0u, 0x104966a4u, 0x1032c6a8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1032c5e8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1032c5c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1032c540u>>));
BOTW_EXPORT(0x0388b3dc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1032d0a0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1032d080u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1032cff8u>>));
BOTW_EXPORT(0x0388b4b0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104966a8u, 0x104966acu, 0x1032d0f0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1032d0a0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1032d080u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1032cff8u>>));
BOTW_EXPORT(0x0388b690,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104966b0u, 0x104966b4u, 0x1032d0f0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f00u, 0x10491374u, 0x1032d0a0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef8u, 0x10491370u, 0x1032d080u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ef4u, 0x10491324u, 0x1032cff8u>>));
BOTW_EXPORT(0x0388b870,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492838u, 0x104928c4u, 0x1032d0c0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1032d0b0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1032d070u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1032cff8u>>));
BOTW_EXPORT(0x0388b96c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1049283cu, 0x104928c8u, 0x1032d0c0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1032d0b0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1032d070u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1032cff8u>>));
BOTW_EXPORT(0x03893848,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1032de20u>,
                sead::RuntimeTypeInfo::TypeNode<
                    0x10485ee8u, 0x10486a8cu,
                    0x1032de10u>>)); // sead::DirectResource::checkDerivedRuntimeTypeInfo
BOTW_EXPORT(0x038bdf08,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493a88u, 0x10493a84u, 0x10331a64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10493a80u, 0x10493a7cu, 0x10331a54u>>));
BOTW_EXPORT(0x038bdf88,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493a90u, 0x10493a8cu, 0x10331a64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10493a80u, 0x10493a7cu, 0x10331a54u>>));
BOTW_EXPORT(0x038be008,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493a98u, 0x10493a94u, 0x10331a64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10493a80u, 0x10493a7cu, 0x10331a54u>>));
BOTW_EXPORT(0x038be088,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493aa0u, 0x10493a9cu, 0x10331a64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10493a80u, 0x10493a7cu, 0x10331a54u>>));
BOTW_EXPORT(0x038be108,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493aa8u, 0x10493aa4u, 0x10331a64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10493a80u, 0x10493a7cu, 0x10331a54u>>));
BOTW_EXPORT(0x038be188,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493ab0u, 0x10493aacu, 0x10331a64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10493a80u, 0x10493a7cu, 0x10331a54u>>));
BOTW_EXPORT(0x038be208,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493ab8u, 0x10493ab4u, 0x10331a64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10493a80u, 0x10493a7cu, 0x10331a54u>>));
BOTW_EXPORT(0x038be288,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493ac0u, 0x10493abcu, 0x10331a64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10493a80u, 0x10493a7cu, 0x10331a54u>>));
BOTW_EXPORT(0x038be308,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493ac8u, 0x10493ac4u, 0x10331a64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10493a80u, 0x10493a7cu, 0x10331a54u>>));
BOTW_EXPORT(0x038d2c60,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493c74u, 0x10493c80u, 0x10332840u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x10332830u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x10332820u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x10332810u>>));
BOTW_EXPORT(0x038d4864,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104964bcu, 0x10496808u, 0x10332b98u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x10332b88u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x10332b78u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x10332b68u>>));
BOTW_EXPORT(0x038d4e9c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x10332edcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x10332eccu>>));
BOTW_EXPORT(0x038d55a0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487f50u, 0x104964fcu, 0x10332f2cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e94u, 0x10486bf8u, 0x10332f1cu>>));
BOTW_EXPORT(0x038d9878,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493ce8u, 0x10493ce4u, 0x10333274u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x10333264u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x10333254u>>));
BOTW_EXPORT(0x038dba80,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493c44u, 0x10493c40u, 0x10333668u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486cb4u, 0x104870f8u, 0x10333658u>>));
BOTW_EXPORT(0x038dbc50,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493cfcu, 0x10493d00u, 0x10333720u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x10333710u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x10333700u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x103336f0u>>));
BOTW_EXPORT(0x038e6ea0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493facu, 0x10496848u, 0x103345bcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x103345acu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1033459cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1033458cu>>));
BOTW_EXPORT(0x038e77f8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10496474u, 0x1049684cu, 0x103346f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486264u, 0x10491fccu, 0x1033464cu>>));
BOTW_EXPORT(0x038e7870,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10496478u, 0x10496850u, 0x10334704u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486280u, 0x10492664u, 0x1033465cu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048627cu, 0x10492660u, 0x1033464cu>>));
BOTW_EXPORT(0x038e7930,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10496480u, 0x10496854u, 0x103346f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486264u, 0x10491fccu, 0x1033464cu>>));
BOTW_EXPORT(0x038e79a8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10496484u, 0x10496858u, 0x10334704u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486280u, 0x10492664u, 0x1033465cu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048627cu, 0x10492660u, 0x1033464cu>>));
BOTW_EXPORT(0x038ead64,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048642cu, 0x10493fa0u, 0x10334ba8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486424u, 0x10493f90u, 0x10334b98u>>));
BOTW_EXPORT(0x038eb538,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486c80u, 0x104912b4u, 0x10334c60u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c7cu, 0x104912b0u, 0x10334c40u>>));
BOTW_EXPORT(0x038eb610,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10494158u, 0x104968a8u, 0x10334c70u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c80u, 0x104912b4u, 0x10334c60u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486c7cu, 0x104912b0u, 0x10334c40u>>));
BOTW_EXPORT(0x038ff6a0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104940c4u, 0x10496bb8u, 0x10336ae4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104940b0u, 0x104953f4u, 0x10336aacu>>));
BOTW_EXPORT(0x038ff718,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104940c8u, 0x10496bbcu, 0x10336af4u>,
                sead::RuntimeTypeInfo::TypeNode<0x104940b4u, 0x104953e8u, 0x10336aacu>>));
BOTW_EXPORT(0x03910960,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d74u, 0x10496be0u, 0x103378fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x103378ecu>>));
BOTW_EXPORT(0x039109e0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d78u, 0x10496bd0u, 0x1033790cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10495d74u, 0x10496be0u, 0x103378fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x103378ecu>>));
BOTW_EXPORT(0x03910b1c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d7cu, 0x10496bd4u, 0x1033790cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10495d74u, 0x10496be0u, 0x103378fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x103378ecu>>));
BOTW_EXPORT(0x03910c60,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d80u, 0x10496be4u, 0x1033790cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10495d74u, 0x10496be0u, 0x103378fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x103378ecu>>));
BOTW_EXPORT(0x03910d9c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d84u, 0x10496be8u, 0x1033790cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10495d74u, 0x10496be0u, 0x103378fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x103378ecu>>));
BOTW_EXPORT(0x03910ed8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d88u, 0x10496becu, 0x1033790cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10495d74u, 0x10496be0u, 0x103378fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x103378ecu>>));
BOTW_EXPORT(0x03911014,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d8cu, 0x10496bf0u, 0x1033790cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10495d74u, 0x10496be0u, 0x103378fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x103378ecu>>));
BOTW_EXPORT(0x03911150,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d90u, 0x10496bd8u, 0x1033790cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10495d74u, 0x10496be0u, 0x103378fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x103378ecu>>));
BOTW_EXPORT(0x0391128c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d94u, 0x10496bdcu, 0x1033790cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10495d74u, 0x10496be0u, 0x103378fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x103378ecu>>));
BOTW_EXPORT(0x039113c8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d98u, 0x10496bf4u, 0x1033790cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10495d74u, 0x10496be0u, 0x103378fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x103378ecu>>));
BOTW_EXPORT(0x03911504,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d9cu, 0x10496bf8u, 0x1033790cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10495d74u, 0x10496be0u, 0x103378fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x103378ecu>>));
BOTW_EXPORT(0x039172e4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104927f4u, 0x104927f0u, 0x10338dc4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486550u, 0x104927ecu, 0x10338db4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486548u, 0x104927e4u, 0x10338da4u>>));
BOTW_EXPORT(0x039173ac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104927f8u, 0x10496bfcu, 0x10338dc4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486550u, 0x104927ecu, 0x10338db4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486548u, 0x104927e4u, 0x10338da4u>>));
BOTW_EXPORT(0x039174ac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486580u, 0x1048f530u, 0x10338e6cu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x10338da4u>>));
BOTW_EXPORT(0x03926534,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d6cu, 0x10495da4u, 0x103395d8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x103395c8u>>));
BOTW_EXPORT(0x0392691c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104904a0u, 0x10495d44u, 0x10339700u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490494u, 0x10495d40u, 0x103396f0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x103396e0u>>));
BOTW_EXPORT(0x03927468,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d50u, 0x10495d4cu, 0x103397b0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490498u, 0x10495d48u, 0x103397a0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490494u, 0x10495d40u, 0x10339790u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x10339780u>>));
BOTW_EXPORT(0x039285c4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490498u, 0x10495d48u, 0x103398d8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490494u, 0x10495d40u, 0x103398c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x103398b8u>>));
BOTW_EXPORT(0x039293b8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d58u, 0x10495d54u, 0x103399d0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490490u, 0x104957dcu, 0x103399c0u>>));
BOTW_EXPORT(0x0392ab88,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10492524u, 0x10495e20u, 0x10339c7cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x10339c6cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x10339c5cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x10339c3cu>>));
BOTW_EXPORT(0x0392bc64,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e28u, 0x10495e2cu, 0x10339e74u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x10339e64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x10339e54u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x10339dacu>>));
BOTW_EXPORT(0x0392d60c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e78u, 0x10495dc0u, 0x1033a0d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e74u, 0x10495dbcu, 0x1033a0b4u>>));
BOTW_EXPORT(0x0392d754,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e7cu, 0x10496674u, 0x1033a0e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e78u, 0x10495dc0u, 0x1033a0d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e74u, 0x10495dbcu, 0x1033a0b4u>>));
BOTW_EXPORT(0x0392d864,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e80u, 0x10496c08u, 0x1033a0e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e78u, 0x10495dc0u, 0x1033a0d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e74u, 0x10495dbcu, 0x1033a0b4u>>));
BOTW_EXPORT(0x0392d974,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e84u, 0x10496c0cu, 0x1033a0e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e78u, 0x10495dc0u, 0x1033a0d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e74u, 0x10495dbcu, 0x1033a0b4u>>));
BOTW_EXPORT(0x0392da84,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e88u, 0x10496660u, 0x1033a0d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e74u, 0x10495dbcu, 0x1033a0b4u>>));
BOTW_EXPORT(0x0392db50,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e8cu, 0x10496664u, 0x1033a0f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e88u, 0x10496660u, 0x1033a0d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e74u, 0x10495dbcu, 0x1033a0b4u>>));
BOTW_EXPORT(0x0392dc70,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e90u, 0x10496c10u, 0x1033a0f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e88u, 0x10496660u, 0x1033a0d4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e74u, 0x10495dbcu, 0x1033a0b4u>>));
BOTW_EXPORT(0x0393305c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e70u, 0x10496c24u, 0x1033b0f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1033b09cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1033b08cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1033b014u>>));
BOTW_EXPORT(0x03933578,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e4cu, 0x1049665cu, 0x1033b0e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e48u, 0x10495db0u, 0x1033b014u>>));
BOTW_EXPORT(0x03933604,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e50u, 0x10495db4u, 0x1033b0e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e48u, 0x10495db0u, 0x1033b014u>>));
BOTW_EXPORT(0x03933710,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e54u, 0x10495db8u, 0x1033b0e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e48u, 0x10495db0u, 0x1033b014u>>));
BOTW_EXPORT(0x0393381c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e58u, 0x10496650u, 0x1033b0e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e48u, 0x10495db0u, 0x1033b014u>>));
BOTW_EXPORT(0x03933974,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e5cu, 0x10496670u, 0x1033b0e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e48u, 0x10495db0u, 0x1033b014u>>));
BOTW_EXPORT(0x03933a80,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e60u, 0x10496c04u, 0x1033b0e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e48u, 0x10495db0u, 0x1033b014u>>));
BOTW_EXPORT(0x03933bd8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e64u, 0x10496c00u, 0x1033b0e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e48u, 0x10495db0u, 0x1033b014u>>));
BOTW_EXPORT(0x03933d30,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e68u, 0x10496c28u, 0x1033b0e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e48u, 0x10495db0u, 0x1033b014u>>));
BOTW_EXPORT(0x03933dbc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10489e6cu, 0x10496668u, 0x1033b0e4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489e48u, 0x10495db0u, 0x1033b014u>>));
BOTW_EXPORT(0x03935d90,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048cdf8u, 0x10495e0cu, 0x1033ba74u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1033ba64u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1033ba54u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1033b9ccu>>));
BOTW_EXPORT(0x03939bb8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486850u, 0x10495e24u, 0x1033c610u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1033c600u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1033c5f0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1033c478u>>));
BOTW_EXPORT(0x0393b434,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e04u, 0x10495e08u, 0x1033d830u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1033d820u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1033d810u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1033d768u>>));
BOTW_EXPORT(0x0393ba48,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e18u, 0x10495e1cu, 0x1033da48u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1033da38u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1033da28u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1033da08u>>));
BOTW_EXPORT(0x0393c7f4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493254u, 0x10495df0u, 0x1033dd60u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1033dd50u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1033dd40u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1033dc30u>>));
BOTW_EXPORT(0x0393d288,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493258u, 0x10495df4u, 0x1033e348u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1033e338u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1033e328u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1033e280u>>));
BOTW_EXPORT(0x0393deec,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495e10u, 0x10495e14u, 0x1033e5b4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1033e5a4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1033e594u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1033e50cu>>));
BOTW_EXPORT(0x0393e724,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10493c24u, 0x10495de4u, 0x1033e9ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f08u, 0x1048b0d8u, 0x1033e9dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485eecu, 0x104868ecu, 0x1033e9ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x10485ee8u, 0x10486a8cu, 0x1033e924u>>));
BOTW_EXPORT(0x0393fd18,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486580u, 0x1048f530u, 0x1033ececu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048657cu, 0x104896f0u, 0x1033ec8cu>>));
BOTW_EXPORT(0x0393fdc8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495c8cu, 0x10496c38u, 0x1033ecacu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486550u, 0x104927ecu, 0x1033ec9cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486548u, 0x104927e4u, 0x1033ec8cu>>));
BOTW_EXPORT(0x0393fe84,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495c90u, 0x10496c3cu, 0x1033ecacu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486550u, 0x104927ecu, 0x1033ec9cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486548u, 0x104927e4u, 0x1033ec8cu>>));
BOTW_EXPORT(0x03944e24,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10495d0cu, 0x10496c40u, 0x1033f144u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048637cu, 0x10493bbcu, 0x1033f134u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485e28u, 0x10486b20u, 0x1033f114u>>));
BOTW_EXPORT(0x03946150,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104873e4u, 0x10495dc4u, 0x1033f624u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x1033f614u>>));
BOTW_EXPORT(0x03947914,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x1033f77cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x1033f76cu>>));
BOTW_EXPORT(0x039481b4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048628cu, 0x10492668u, 0x1033f91cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486280u, 0x10492664u, 0x1033f8ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x1048627cu, 0x10492660u, 0x1033f8dcu>>));
BOTW_EXPORT(0x03949b0c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10486288u, 0x10496c44u, 0x1033fb18u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486274u, 0x10490d7cu, 0x1033fa50u>>));
BOTW_EXPORT(0x0394b3c0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104964a4u, 0x10496c48u, 0x1033fd38u>,
                sead::RuntimeTypeInfo::TypeNode<0x1048f524u, 0x10492364u, 0x1033fd28u>,
                sead::RuntimeTypeInfo::TypeNode<0x10485f10u, 0x10491608u, 0x1033fcf8u>>));
BOTW_EXPORT(0x03961e30,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x104873f4u, 0x1049733cu, 0x10343704u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873e4u, 0x10495dc4u, 0x103436f4u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x103436e4u>>));
BOTW_EXPORT(0x0396435c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487448u, 0x10496658u, 0x1034386cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x1034385cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x1034384cu>>));
BOTW_EXPORT(0x0396455c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10496c20u, 0x10497340u, 0x10343a38u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487448u, 0x10496658u, 0x10343a28u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10343a18u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10343a08u>>));
BOTW_EXPORT(0x0396485c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487450u, 0x10497344u, 0x10343bccu>,
                sead::RuntimeTypeInfo::TypeNode<0x10487448u, 0x10496658u, 0x10343bbcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10343bacu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10343b9cu>>));
BOTW_EXPORT(0x039649ac,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487454u, 0x10497348u, 0x10343bccu>,
                sead::RuntimeTypeInfo::TypeNode<0x10487448u, 0x10496658u, 0x10343bbcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10343bacu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10343b9cu>>));
BOTW_EXPORT(0x03964be4,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487458u, 0x1049734cu, 0x10343e98u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487448u, 0x10496658u, 0x10343e88u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10343e78u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10343e68u>>));
BOTW_EXPORT(0x03964e1c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487464u, 0x10497350u, 0x10344024u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487448u, 0x10496658u, 0x10344014u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10344004u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10343ff4u>>));
BOTW_EXPORT(0x03965054,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487460u, 0x10497354u, 0x103441b0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487448u, 0x10496658u, 0x103441a0u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10344190u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10344180u>>));
BOTW_EXPORT(0x03965ab0,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10344324u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10344314u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10344304u>>));
BOTW_EXPORT(0x03965d48,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x1048743cu, 0x10497358u, 0x103444ccu>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x103444bcu>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x103444acu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x1034449cu>>));
BOTW_EXPORT(0x03966390,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487438u, 0x1049735cu, 0x103446c8u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10344650u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10344640u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10344630u>>));
BOTW_EXPORT(0x039676b8,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487414u, 0x10497378u, 0x10344eacu>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10344e9cu>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10344e8cu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10344e7cu>>));
BOTW_EXPORT(0x03968948,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487420u, 0x10497380u, 0x103451fcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x103451ecu>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x103451dcu>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x103451ccu>>));
BOTW_EXPORT(0x039699fc,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487408u, 0x10497368u, 0x103458b0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x103458a0u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10345890u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10345880u>>));
BOTW_EXPORT(0x0396a054,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10487410u, 0x10497360u, 0x10345bf0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10487404u, 0x1049667cu, 0x10345be0u>,
                sead::RuntimeTypeInfo::TypeNode<0x104873f8u, 0x10495dd4u, 0x10345bd0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10486300u, 0x10495dacu, 0x10345bc0u>>));
BOTW_EXPORT(0x0397a46c,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490b2cu, 0x10490b64u, 0x10348358u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489478u, 0x10490b60u, 0x103482a0u>>));
BOTW_EXPORT(0x0397ae00,
            (&checkDerivedRuntimeTypeInfo<
                sead::RuntimeTypeInfo::TypeNode<0x10490b68u, 0x10490b6cu, 0x103484d0u>,
                sead::RuntimeTypeInfo::TypeNode<0x10490b2cu, 0x10490b64u, 0x10348490u>,
                sead::RuntimeTypeInfo::TypeNode<0x10489478u, 0x10490b60u, 0x10348480u>>));

} // namespace ksys

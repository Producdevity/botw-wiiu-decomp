// Dual-mode Wii U / native layout.
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "prim/seadRuntimeTypeInfo.h"

namespace uking::ai {

bool checkDerivedRuntimeTypeInfo_PlayerBarrierBlow(const ksys::act::ai::ActionBase*,
                                                   const sead::RuntimeTypeInfo::Interface* type) {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901e4u, 0x1049118cu, 0x101de4c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101de4b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101de4a8u>>(type);
}

bool checkDerivedRuntimeTypeInfo_PlayerRideHorse(const ksys::act::ai::ActionBase*,
                                                 const sead::RuntimeTypeInfo::Interface* type) {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490228u, 0x1049126cu, 0x101e12d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101e12c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101e12b8u>>(type);
}

bool checkDerivedRuntimeTypeInfo_HorseRiddenByNPCBase(
    const ksys::act::ai::ActionBase*, const sead::RuntimeTypeInfo::Interface* type) {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5dcu, 0x1048c5e0u, 0x102a7394u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102a7384u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a7374u>>(type);
}

bool checkDerivedRuntimeTypeInfo_HorseEscapeRouteRailAI(
    const ksys::act::ai::ActionBase*, const sead::RuntimeTypeInfo::Interface* type) {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901b8u, 0x10492d20u, 0x102a9d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102a9d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a9d34u>>(type);
}

bool checkDerivedRuntimeTypeInfo_NPCTerrorAI(const ksys::act::ai::ActionBase*,
                                             const sead::RuntimeTypeInfo::Interface* type) {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901d8u, 0x10492e44u, 0x102b14dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102b14ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102b14bcu>>(type);
}

BOTW_EXPORT(0x02d005cc, &checkDerivedRuntimeTypeInfo_PlayerBarrierBlow);
BOTW_EXPORT(0x02d2b8dc, &checkDerivedRuntimeTypeInfo_PlayerRideHorse);
BOTW_EXPORT(0x032c1dac, &checkDerivedRuntimeTypeInfo_HorseRiddenByNPCBase);
BOTW_EXPORT(0x032d73b4, &checkDerivedRuntimeTypeInfo_HorseEscapeRouteRailAI);
BOTW_EXPORT(0x0332bae4, &checkDerivedRuntimeTypeInfo_NPCTerrorAI);

} // namespace uking::ai

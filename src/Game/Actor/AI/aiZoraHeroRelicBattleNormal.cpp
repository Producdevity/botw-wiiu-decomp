// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiZoraHeroRelicBattleNormal.h"

namespace uking::ai {

bool ZoraHeroRelicBattleNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e3c4u, 0x1048e3c0u, 0x10177c20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10177c10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10177c00u>>(type);
}

void ZoraHeroRelicBattleNormal::leave_() {}

void ZoraHeroRelicBattleNormal::loadParams_() {
    getStaticParam(&mWarpDistanceXZ_s, "WarpDistanceXZ");
    getStaticParam(&mNearPlayerDistanceXZ_s, "NearPlayerDistanceXZ");
}

BOTW_EXPORT(0x029a9b48, &ZoraHeroRelicBattleNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029a7b3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029a9508, &ZoraHeroRelicBattleNormal::leave_);
BOTW_EXPORT(0x029a950c, &ZoraHeroRelicBattleNormal::loadParams_);

} // namespace uking::ai

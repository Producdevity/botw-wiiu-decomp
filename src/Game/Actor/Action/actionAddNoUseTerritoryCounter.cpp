// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAddNoUseTerritoryCounter.h"

namespace uking::action {

void AddNoUseTerritoryCounter::loadParams_() {
    getStaticParam(&mCounter_s, "Counter");
    getStaticParam(&mCamDist_s, "CamDist");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
    getAITreeVariable(&mIsUseTerritory_a, "IsUseTerritory");
}

bool AddNoUseTerritoryCounter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487284u, 0x10487288u, 0x10015088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10015078u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10015068u>>(type);
}

BOTW_EXPORT(0x020b46f8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b49a0, &AddNoUseTerritoryCounter::loadParams_);
BOTW_EXPORT(0x020b4b34, &AddNoUseTerritoryCounter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

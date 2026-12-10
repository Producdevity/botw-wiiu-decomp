// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAddNoUseTerritoryCounter.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AddNoUseTerritoryCounter::calc_() {
    if (!detail::readBool(*mIsUseTerritory_a))
        return;
    const f32 threshold = detail::readGlobal<f32>(0x10015098u);
    const bool was_below = static_cast<f32>(mTimerValue) < threshold;
    botw::abi::call<void>(0x02b33194u, mTimerObj);
    if (!was_below && static_cast<f32>(mTimerValue) < threshold)
        *mIsUseTerritory_a = false;
}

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
BOTW_EXPORT(0x020b4904, &AddNoUseTerritoryCounter::calc_);
BOTW_EXPORT(0x020b49a0, &AddNoUseTerritoryCounter::loadParams_);
BOTW_EXPORT(0x020b4b34, &AddNoUseTerritoryCounter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

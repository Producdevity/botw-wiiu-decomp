// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainsFireDroneNormal.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void RemainsFireDroneNormal::loadParams_() {
    botw::abi::call<void>(0x025117bcu, this); // base::loadParams_
    getStaticParam(&mLightLengthOffset_s, "LightLengthOffset");
    getStaticParam(&mAdjustRadius_s, "AdjustRadius");
    getMapUnitParam(&mSearchLightType_m, "SearchLightType");
    getMapUnitParam(&mLightRadius_m, "LightRadius");
    getMapUnitParam(&mLightLength_m, "LightLength");
    getAITreeVariable(&mTargetSpeed_a, "TargetSpeed");
}

bool RemainsFireDroneNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d754u, 0x1048d750u, 0x1014848cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486e8cu, 0x10486e90u, 0x10148414u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10148404u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101483f4u>>(type);
}

BOTW_EXPORT(0x02860d50, &RemainsFireDroneNormal::loadParams_);

BOTW_EXPORT(0x02861474, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028615c4, &RemainsFireDroneNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBoxWaterRoot.h"

namespace uking::ai {

bool BoxWaterRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b6e0u, 0x1048b6e4u, 0x100d6ea4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d6e94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d6e84u>>(type);
}

void BoxWaterRoot::loadParams_() {
    getMapUnitParam(&mWaterMaterial_m, "WaterMaterial");
    getMapUnitParam(&mFlowSpeedFactor_m, "FlowSpeedFactor");
    getMapUnitParam(&mWaterfallRadius_m, "WaterfallRadius");
    getMapUnitParam(&mWaterfallLength_m, "WaterfallLength");
    getMapUnitParam(&mWaterfallThickness_m, "WaterfallThickness");
    getMapUnitParam(&mWaterfallAngle_m, "WaterfallAngle");
    getMapUnitParam(&mSoundInDoorType_m, "SoundInDoorType");
}

BOTW_EXPORT(0x0252ddf0, &BoxWaterRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0252da9c, &BoxWaterRoot::loadParams_);

} // namespace uking::ai

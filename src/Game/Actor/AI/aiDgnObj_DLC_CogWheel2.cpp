// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDgnObj_DLC_CogWheel2.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void DgnObj_DLC_CogWheel2::loadParams_() {
    getStaticParam(&mCorrectConstraint_s, "CorrectConstraint");
    getMapUnitParam(&mGearRatio_m, "GearRatio");
    getMapUnitParam(&mRegistFromBeginning_m, "RegistFromBeginning");
    getMapUnitParam(&mJoinSystemGroup_m, "JoinSystemGroup");
    getAITreeVariable(&mRotationOffset_a, "RotationOffset");
}

bool DgnObj_DLC_CogWheel2::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b9a0u, 0x1048b9a4u, 0x100dfa38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dfa28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dfa18u>>(type);
}

BOTW_EXPORT(0x02560414, &DgnObj_DLC_CogWheel2::loadParams_);

BOTW_EXPORT(0x02560808, &DgnObj_DLC_CogWheel2::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02560a1c, &aiHandlePendingChildChange);

} // namespace uking::ai

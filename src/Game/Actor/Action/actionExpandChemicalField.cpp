// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionExpandChemicalField.h"

namespace uking::action {

void ExpandChemicalField::loadParams_() {
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackAttr_m, "AttackAttr");
    getMapUnitParam(&mAttackType_m, "AttackType");
    getMapUnitParam(&mCutGrassType_m, "CutGrassType");
    getMapUnitParam(&mAttackTarget_m, "AttackTarget");
    getMapUnitParam(&mAttackDirType_m, "AttackDirType");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
    getMapUnitParam(&mIsReuseActor_m, "IsReuseActor");
    getMapUnitParam(&mIsUseAtCollision_m, "IsUseAtCollision");
    getMapUnitParam(&mXLinkKey_m, "XLinkKey");
}

bool ExpandChemicalField::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885e8u, 0x104885ecu, 0x10045070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10045030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10045020u>>(type);
}

BOTW_EXPORT(0x021caf00, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021cb870, &ExpandChemicalField::loadParams_);
BOTW_EXPORT(0x021cbad8, &ExpandChemicalField::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

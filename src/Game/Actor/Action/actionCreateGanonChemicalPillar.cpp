// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCreateGanonChemicalPillar.h"

namespace uking::action {

void CreateGanonChemicalPillar::loadParams_() {
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mScaleTime_s, "ScaleTime");
    getStaticParam(&mMaxScale_s, "MaxScale");
    getStaticParam(&mCreateActorName_s, "CreateActorName");
    getMapUnitParam(&mAddAtkPower_m, "AddAtkPower");
}

bool CreateGanonChemicalPillar::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d60u, 0x10487d64u, 0x1002e03cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002e01cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002e00cu>>(type);
}

BOTW_EXPORT(0x0214d4a0, &CreateGanonChemicalPillar::loadParams_);
BOTW_EXPORT(0x0214d688, &CreateGanonChemicalPillar::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

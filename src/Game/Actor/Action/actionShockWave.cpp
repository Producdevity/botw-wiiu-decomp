// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShockWave.h"

namespace uking::action {

void ShockWave::loadParams_() {
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackAttr_m, "AttackAttr");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
    getMapUnitParam(&mIsReuseActor_m, "IsReuseActor");
}

bool ShockWave::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a5dcu, 0x1048a5e0u, 0x1009d824u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009d814u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009d804u>>(type);
}

BOTW_EXPORT(0x023aef18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023af530, &ShockWave::loadParams_);
BOTW_EXPORT(0x023af6e4, &ShockWave::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

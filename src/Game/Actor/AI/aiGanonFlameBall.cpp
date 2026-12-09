// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonFlameBall.h"

namespace uking::ai {

void GanonFlameBall::loadParams_() {
    getStaticParam(&mExplosionTime_s, "ExplosionTime");
    getStaticParam(&mChaseAngleLimit_s, "ChaseAngleLimit");
    getStaticParam(&mReflectSpeedRate_s, "ReflectSpeedRate");
    getStaticParam(&mIsForceDelete_s, "IsForceDelete");
    getStaticParam(&mIsAdjustHeight_s, "IsAdjustHeight");
    getStaticParam(&mIsSetParentSystemGroupHandler_s, "IsSetParentSystemGroupHandler");
    getStaticParam(&mIsSetBindSpeed_s, "IsSetBindSpeed");
    getStaticParam(&mIsIgnoreObject_s, "IsIgnoreObject");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
    getMapUnitParam(&mRange_m, "Range");
    getMapUnitParam(&mAtkRadiusMax_m, "AtkRadiusMax");
}

bool GanonFlameBall::init_(sead::Heap* heap) { return true; }

void GanonFlameBall::leave_() {}

bool GanonFlameBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488fc8u, 0x1048c144u, 0x100fda98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fda88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fda78u>>(type);
}

BOTW_EXPORT(0x02640d0c, &GanonFlameBall::loadParams_);

BOTW_EXPORT(0x0263e43c, &GanonFlameBall::init_);
BOTW_EXPORT(0x02640d08, &GanonFlameBall::leave_);
BOTW_EXPORT(0x02641b64, &GanonFlameBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

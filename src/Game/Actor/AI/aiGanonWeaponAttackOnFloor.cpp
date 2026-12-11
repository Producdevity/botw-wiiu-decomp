#include "Game/Actor/AI/aiGanonWeaponAttackOnFloor.h"

namespace uking::ai {

bool GanonWeaponAttackOnFloor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c198u, 0x1048c19cu, 0x100ff6a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ff690u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ff680u>>(type);
}

void GanonWeaponAttackOnFloor::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mCloseDist_s, "CloseDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0264bd58, &GanonWeaponAttackOnFloor::loadParams_);
BOTW_EXPORT(0x0264b5f8, (&constructAiZero<GanonWeaponAttackOnFloor, kAiCtor, 0x100ff7bcu>));
BOTW_EXPORT(0x0264b690, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0264c5f8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0264c634, &aiPostLeave);
BOTW_EXPORT(0x0264c640, &GanonWeaponAttackOnFloor::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

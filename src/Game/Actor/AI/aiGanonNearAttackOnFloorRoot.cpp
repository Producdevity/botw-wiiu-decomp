#include "Game/Actor/AI/aiGanonNearAttackOnFloorRoot.h"

namespace uking::ai {

bool GanonNearAttackOnFloorRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c150u, 0x1048c154u, 0x100fe29cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fe28cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fe27cu>>(type);
}

void GanonNearAttackOnFloorRoot::loadParams_() {
    getStaticParam(&mNearDist_s, "NearDist");
    getDynamicParam(&mIsCounter_d, "IsCounter");
    getDynamicParam(&mIsPrevBeam_d, "IsPrevBeam");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02642e40, &GanonNearAttackOnFloorRoot::loadParams_);
BOTW_EXPORT(0x02642408, (&constructAiZero<GanonNearAttackOnFloorRoot, kAiCtor, 0x100fe410u>));
BOTW_EXPORT(0x0264249c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02643aa0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02643adc, &aiPostLeave);
BOTW_EXPORT(0x02643ae8, &GanonNearAttackOnFloorRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

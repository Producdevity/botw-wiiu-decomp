// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossAimBeam.h"

namespace uking::action {

void PriestBossAimBeam::loadParams_() {
    getStaticParam(&mAimLockFrame_s, "AimLockFrame");
    getStaticParam(&mTargetOffset_s, "TargetOffset");
    getStaticParam(&mTargetOffsetY_s, "TargetOffsetY");
    getStaticParam(&mFluctuationRange_s, "FluctuationRange");
    getStaticParam(&mFluctuationTime_s, "FluctuationTime");
    getStaticParam(&mFluctuationSpan_s, "FluctuationSpan");
    getStaticParam(&mAimMaxLength_s, "AimMaxLength");
    getStaticParam(&mAimOffToTarget_s, "AimOffToTarget");
    getStaticParam(&mNodeName_s, "NodeName");
    getStaticParam(&mNodeOffset_s, "NodeOffset");
    getDynamicParam(&mAimTargetPos_d, "AimTargetPos");
}

bool PriestBossAimBeam::init_(sead::Heap* heap) { return true; }

bool PriestBossAimBeam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104870e4u, 0x104870e0u, 0x10010908u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100108f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100108e8u>>(type);
}

BOTW_EXPORT(0x02088e78, &PriestBossAimBeam::loadParams_);

BOTW_EXPORT(0x02088d8c, &PriestBossAimBeam::init_);
BOTW_EXPORT(0x02089a64, &PriestBossAimBeam::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

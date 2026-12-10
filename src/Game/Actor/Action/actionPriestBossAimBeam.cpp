// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossAimBeam.h"

#include "Game/Actor/Action/actionCommon.h"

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

void PriestBossAimBeam::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::vcallAt<void>(this, 0xc, 0x104, detail::globalPtr(0x10010918u));
    detail::writeField<u8>(this, 0xf4, static_cast<u8>(0u));
}

void PriestBossAimBeam::leave_() { detail::vcallAt<void>(this, 0xc, 0x114); }

BOTW_EXPORT(0x02088d94, &PriestBossAimBeam::enter_);
BOTW_EXPORT(0x02088e68, &PriestBossAimBeam::leave_);
BOTW_EXPORT(0x02088e78, &PriestBossAimBeam::loadParams_);

BOTW_EXPORT(0x02088d8c, &PriestBossAimBeam::init_);
BOTW_EXPORT(0x02089a64, &PriestBossAimBeam::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

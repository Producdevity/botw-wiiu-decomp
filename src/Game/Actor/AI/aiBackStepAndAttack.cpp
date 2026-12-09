// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBackStepAndAttack.h"

namespace uking::ai {

bool BackStepAndAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b574u, 0x1048b570u, 0x100d2ad8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d2ac8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d2ab8u>>(type);
}

bool BackStepAndAttack::init_(sead::Heap* heap) { return true; }

void BackStepAndAttack::leave_() {}

void BackStepAndAttack::loadParams_() {
    getStaticParam(&mBackStepMax_s, "BackStepMax");
    getStaticParam(&mTurnRepeatMax_s, "TurnRepeatMax");
    getStaticParam(&mBackStepMinDist_s, "BackStepMinDist");
    getStaticParam(&mBackStepDist_s, "BackStepDist");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mNoBackStepRange_s, "NoBackStepRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0250aad4, &BackStepAndAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025094c0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02509514, &BackStepAndAttack::init_);
BOTW_EXPORT(0x0250a23c, &BackStepAndAttack::leave_);
BOTW_EXPORT(0x0250a240, &BackStepAndAttack::loadParams_);

} // namespace uking::ai

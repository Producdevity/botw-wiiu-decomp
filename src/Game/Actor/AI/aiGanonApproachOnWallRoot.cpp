// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonApproachOnWallRoot.h"

namespace uking::ai {

bool GanonApproachOnWallRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0b0u, 0x1048c0acu, 0x100fb880u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fb870u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fb860u>>(type);
}

bool GanonApproachOnWallRoot::init_(sead::Heap* heap) { return true; }

void GanonApproachOnWallRoot::leave_() {}

void GanonApproachOnWallRoot::loadParams_() {
    getStaticParam(&mApproachTime_s, "ApproachTime");
    getStaticParam(&mMinDist_s, "MinDist");
    getStaticParam(&mMaxDist_s, "MaxDist");
    getStaticParam(&mFinDist_s, "FinDist");
    getStaticParam(&mIsInterpolateYUp_s, "IsInterpolateYUp");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02631430, &GanonApproachOnWallRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0262f95c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0262f9b0, &GanonApproachOnWallRoot::init_);
BOTW_EXPORT(0x02630ab8, &GanonApproachOnWallRoot::leave_);
BOTW_EXPORT(0x02630abc, &GanonApproachOnWallRoot::loadParams_);

} // namespace uking::ai

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <cmath>

#include "Game/Actor/AI/aiFlyInsectRoam.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool FlyInsectRoam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bfd8u, 0x1048bfd4u, 0x100f7f6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f7f5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f7f4cu>>(type);
}

bool FlyInsectRoam::init_(sead::Heap* heap) {
    (void)heap;
    const f32 rand_range = static_cast<f32>(*rawPtr(mTerritoryRadiusRand_s));
    const f32 r = randomF32(globalRandom());
    const f32 base = static_cast<f32>(*rawPtr(mTerritoryRadius_s));
    mTerritoryRadius = std::fmaf(r, rand_range, base);
    return true;
}

void FlyInsectRoam::leave_() {}

void FlyInsectRoam::loadParams_() {
    getStaticParam(&mTerritoryRadius_s, "TerritoryRadius");
    getStaticParam(&mTerritoryRadiusRand_s, "TerritoryRadiusRand");
    getStaticParam(&mMinHeight_s, "MinHeight");
    getStaticParam(&mMaxHeight_s, "MaxHeight");
    getStaticParam(&mRePathDist_s, "RePathDist");
    getStaticParam(&mRePathDistRand_s, "RePathDistRand");
    getStaticParam(&mRePathYDistRand_s, "RePathYDistRand");
    getStaticParam(&mMaxRotRand_s, "MaxRotRand");
    getStaticParam(&mMaxRotRandOuter_s, "MaxRotRandOuter");
    getStaticParam(&mIsEnableOnLand_s, "IsEnableOnLand");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0261aed0, &FlyInsectRoam::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02619bc0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02619c14, &FlyInsectRoam::init_);
BOTW_EXPORT(0x0261a860, &FlyInsectRoam::leave_);
BOTW_EXPORT(0x0261a864, &FlyInsectRoam::loadParams_);

} // namespace uking::ai

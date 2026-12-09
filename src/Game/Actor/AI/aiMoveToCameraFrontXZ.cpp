// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMoveToCameraFrontXZ.h"

namespace uking::ai {

bool MoveToCameraFrontXZ::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cd04u, 0x1048cd00u, 0x1012ac90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012ac80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012ac70u>>(type);
}

bool MoveToCameraFrontXZ::init_(sead::Heap* heap) { return true; }

void MoveToCameraFrontXZ::leave_() {}

void MoveToCameraFrontXZ::loadParams_() {
    getStaticParam(&mReverseTimer_s, "ReverseTimer");
    getStaticParam(&mReverseCount_s, "ReverseCount");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mDistFromPlayer_s, "DistFromPlayer");
    getStaticParam(&mMinDistFromPlayer_s, "MinDistFromPlayer");
    getStaticParam(&mAvoidPlayerDist_s, "AvoidPlayerDist");
    getStaticParam(&mAddLineCheckNavRadius_s, "AddLineCheckNavRadius");
    getStaticParam(&mReachableRadius_s, "ReachableRadius");
    getStaticParam(&mIsSuccessByLineReachable_s, "IsSuccessByLineReachable");
}

BOTW_EXPORT(0x0277bfb4, &MoveToCameraFrontXZ::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0277a1b4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0277a208, &MoveToCameraFrontXZ::init_);
BOTW_EXPORT(0x0277bab4, &MoveToCameraFrontXZ::leave_);
BOTW_EXPORT(0x0277bab8, &MoveToCameraFrontXZ::loadParams_);

} // namespace uking::ai

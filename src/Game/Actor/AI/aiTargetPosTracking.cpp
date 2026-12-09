// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTargetPosTracking.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void TargetPosTracking::loadParams_() {
    getStaticParam(&mTrackSpeed_s, "TrackSpeed");
    getStaticParam(&mIsStoppedByJustAvoid_s, "IsStoppedByJustAvoid");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool TargetPosTracking::init_(sead::Heap* heap) { return true; }

void TargetPosTracking::leave_() {}

bool TargetPosTracking::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df7cu, 0x1048df80u, 0x10168f24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10168f14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10168f04u>>(type);
}

bool TargetPosTracking::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetPosTracking::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0292f5c0, &TargetPosTracking::loadParams_);

BOTW_EXPORT(0x0292f21c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0292f270, &TargetPosTracking::init_);
BOTW_EXPORT(0x0292f5bc, &TargetPosTracking::leave_);
BOTW_EXPORT(0x0292fe54, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0292fe9c, &TargetPosTracking::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0292ff58, &TargetPosTracking::isFinished);

BOTW_EXPORT(0x0292ff94, &TargetPosTracking::isFailed);

} // namespace uking::ai

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTargetDistanceSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void TargetDistanceSelect::loadParams_() {
    getStaticParam(&mBoundaryDistance_s, "BoundaryDistance");
    getStaticParam(&mOverlapDistance_s, "OverlapDistance");
    getStaticParam(&mIsUpdateTarget_s, "IsUpdateTarget");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool TargetDistanceSelect::init_(sead::Heap* heap) { return true; }

void TargetDistanceSelect::leave_() {}

bool TargetDistanceSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de1cu, 0x1048de20u, 0x10165a28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10165a18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10165a08u>>(type);
}

bool TargetDistanceSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

bool TargetDistanceSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

BOTW_EXPORT(0x0291f758, &TargetDistanceSelect::loadParams_);

BOTW_EXPORT(0x0291f184, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0291f1d8, &TargetDistanceSelect::init_);
BOTW_EXPORT(0x0291f754, &TargetDistanceSelect::leave_);
BOTW_EXPORT(0x0291fe80, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0291fec8, &TargetDistanceSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0291ff84, &TargetDistanceSelect::isFailed);
BOTW_EXPORT(0x0291ffe8, &TargetDistanceSelect::isFinished);

} // namespace uking::ai

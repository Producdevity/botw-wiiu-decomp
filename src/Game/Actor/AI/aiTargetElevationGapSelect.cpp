// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTargetElevationGapSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool TargetElevationGapSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de84u, 0x1048de88u, 0x10165da0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10165d90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10165d80u>>(type);
}

bool TargetElevationGapSelect::init_(sead::Heap* heap) { return true; }

void TargetElevationGapSelect::leave_() {}

void TargetElevationGapSelect::loadParams_() { getStaticParam(&mElvGap_s, "ElvGap"); }

bool TargetElevationGapSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetElevationGapSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02920ad0, &TargetElevationGapSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02920884, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029208d8, &TargetElevationGapSelect::init_);
BOTW_EXPORT(0x029209bc, &TargetElevationGapSelect::leave_);
BOTW_EXPORT(0x029209c0, &TargetElevationGapSelect::loadParams_);

BOTW_EXPORT(0x02920b8c, &TargetElevationGapSelect::isFinished);
BOTW_EXPORT(0x02920bc8, &TargetElevationGapSelect::isFailed);

BOTW_EXPORT(0x02920818, (&constructAiZero<TargetElevationGapSelect, kAiCtor, 0x10165dd0u>));

} // namespace uking::ai

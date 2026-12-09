// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEscapeOppositeToTargetInWater.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EscapeOppositeToTargetInWater::loadParams_() {
    getStaticParam(&mRunAwayDistanceMax_s, "RunAwayDistanceMax");
    getStaticParam(&mAllowRandAngleVertical_s, "AllowRandAngleVertical");
    getStaticParam(&mAllowRandAngleHorizontal_s, "AllowRandAngleHorizontal");
    getStaticParam(&mDivePercent_s, "DivePercent");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool EscapeOppositeToTargetInWater::init_(sead::Heap* heap) { return true; }

void EscapeOppositeToTargetInWater::leave_() {}

bool EscapeOppositeToTargetInWater::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf28u, 0x1048bf24u, 0x100f5874u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f5864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f5854u>>(type);
}

BOTW_EXPORT(0x02607f2c, &EscapeOppositeToTargetInWater::loadParams_);

BOTW_EXPORT(0x02607bcc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02607c20, &EscapeOppositeToTargetInWater::init_);
BOTW_EXPORT(0x02607f28, &EscapeOppositeToTargetInWater::leave_);
BOTW_EXPORT(0x02608794, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026087dc, &EscapeOppositeToTargetInWater::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

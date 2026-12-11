#include "Game/Actor/AI/aiDistanceLostCheck.h"

namespace uking::ai {

bool DistanceLostCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ba50u, 0x1048ba54u, 0x100e11d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e11c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e11b0u>>(type);
}

bool DistanceLostCheck::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool DistanceLostCheck::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool DistanceLostCheck::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

void DistanceLostCheck::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mAddAwarenessRangeType_s, "AddAwarenessRangeType");
    getStaticParam(&mLostRange_s, "LostRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02565bac, &DistanceLostCheck::loadParams_);
BOTW_EXPORT(0x025654ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025662e8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02566324, &aiPostLeave);
BOTW_EXPORT(0x02566498, &DistanceLostCheck::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02566554, &DistanceLostCheck::isChangeable);
BOTW_EXPORT(0x02566590, &DistanceLostCheck::isFinished);

BOTW_EXPORT(0x025665cc, &DistanceLostCheck::isFailed);

} // namespace uking::ai

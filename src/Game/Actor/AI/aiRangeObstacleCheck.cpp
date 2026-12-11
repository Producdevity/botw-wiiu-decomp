#include "Game/Actor/AI/aiRangeObstacleCheck.h"

namespace uking::ai {

bool RangeObstacleCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d678u, 0x1048d67cu, 0x10145f18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10145f08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10145ef8u>>(type);
}

bool RangeObstacleCheck::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool RangeObstacleCheck::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool RangeObstacleCheck::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

void RangeObstacleCheck::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRangeDist_s, "RangeDist");
    getStaticParam(&mHeightMin_s, "HeightMin");
    getStaticParam(&mHeightMax_s, "HeightMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0284fd20, &RangeObstacleCheck::loadParams_);
BOTW_EXPORT(0x0284f5b8, (&constructAiZero<RangeObstacleCheck, kAiCtor, 0x10145fdcu>));
BOTW_EXPORT(0x0284f678, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02850420, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0285045c, &aiPostLeave);
BOTW_EXPORT(0x02850468, &RangeObstacleCheck::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028505ec, &RangeObstacleCheck::isChangeable);

BOTW_EXPORT(0x02850524, &RangeObstacleCheck::isFinished);
BOTW_EXPORT(0x02850588, &RangeObstacleCheck::isFailed);

} // namespace uking::ai

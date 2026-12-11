#include "Game/Actor/AI/aiRangeAttackSelect.h"

namespace uking::ai {

bool RangeAttackSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d654u, 0x1048d650u, 0x101458b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014587cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014586cu>>(type);
}

bool RangeAttackSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool RangeAttackSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

void RangeAttackSelect::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRangeDist_s, "RangeDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsIgnoreSmallHit_s, "IsIgnoreSmallHit");
}

BOTW_EXPORT(0x0284dda0, &RangeAttackSelect::loadParams_);
BOTW_EXPORT(0x0284e480, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0284e4bc, &aiPostLeave);
BOTW_EXPORT(0x0284e4c8, &RangeAttackSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0284e60c, &RangeAttackSelect::isFinished);
BOTW_EXPORT(0x0284e670, &RangeAttackSelect::isFailed);

} // namespace uking::ai

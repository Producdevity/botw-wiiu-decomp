#include "Game/Actor/AI/aiNavViewMove.h"

namespace uking::ai {

bool NavViewMove::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool NavViewMove::isFailed() const { return forwardChildBool<0x24u>(this); }

bool NavViewMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cdb4u, 0x1048cdb0u, 0x1012c108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012c0f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012c0e8u>>(type);
}

void NavViewMove::loadParams_() {
    getStaticParam(&mSubsAngle_s, "SubsAngle");
    getStaticParam(&mCheckOnce_s, "CheckOnce");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02786574, &NavViewMove::loadParams_);
BOTW_EXPORT(0x027859a0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02786718, &NavViewMove::isFinished);
BOTW_EXPORT(0x02786754, &NavViewMove::isFailed);
BOTW_EXPORT(0x02786cac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02786ce8, &aiPostLeave);
BOTW_EXPORT(0x02786cf4, &NavViewMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

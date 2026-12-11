#include "Game/Actor/AI/aiGuardAndRevenge.h"

namespace uking::ai {

bool GuardAndRevenge::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c324u, 0x1048c328u, 0x10105a78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10105a68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10105a58u>>(type);
}

void GuardAndRevenge::loadParams_() {
    getStaticParam(&mDrownDepth_s, "DrownDepth");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02671914, &GuardAndRevenge::loadParams_);
BOTW_EXPORT(0x02671524, (&constructAiZero<GuardAndRevenge, kAiCtor, 0x10105af8u>));
BOTW_EXPORT(0x02671fac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02671fe8, &aiPostLeave);
BOTW_EXPORT(0x02671ff4, &GuardAndRevenge::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0267215c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai

#include "Game/Actor/AI/aiWaitAndFaceLeader.h"

namespace uking::ai {

bool WaitAndFaceLeader::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e190u, 0x1048e194u, 0x1016ef48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016ef38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016ef28u>>(type);
}

void WaitAndFaceLeader::loadParams_() {
    getStaticParam(&mTurnThreshold_s, "TurnThreshold");
    getDynamicParam(&mLeaderActor_d, "LeaderActor");
}

BOTW_EXPORT(0x029648c0, &WaitAndFaceLeader::loadParams_);
BOTW_EXPORT(0x02964138, (&constructAiZero<WaitAndFaceLeader, kAiCtor, 0x1016eff0u>));
BOTW_EXPORT(0x029641a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02964dc4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02964e00, &aiPostLeave);
BOTW_EXPORT(0x02964e0c, &WaitAndFaceLeader::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

#include "Game/Actor/AI/aiLastBossShieldBash.h"

namespace uking::ai {

bool LastBossShieldBash::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8e4u, 0x1048c8e8u, 0x1011d818u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011d808u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011d7f8u>>(type);
}

void LastBossShieldBash::loadParams_() {
    getDynamicParam(&mIsAttackPatternFixed_d, "IsAttackPatternFixed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0272129c, &LastBossShieldBash::loadParams_);
BOTW_EXPORT(0x02720d1c, (&constructAiZero<LastBossShieldBash, kAiCtor, 0x1011d8b8u>));
BOTW_EXPORT(0x02720d8c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02721de4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02721e20, &aiPostLeave);
BOTW_EXPORT(0x02721e2c, &LastBossShieldBash::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

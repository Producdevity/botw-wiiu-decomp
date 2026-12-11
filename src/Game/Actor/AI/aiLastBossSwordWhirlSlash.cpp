#include "Game/Actor/AI/aiLastBossSwordWhirlSlash.h"

namespace uking::ai {

bool LastBossSwordWhirlSlash::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8f4u, 0x1048c8f8u, 0x1011e0d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011e0c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011e0b0u>>(type);
}

void LastBossSwordWhirlSlash::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mIsNoCharge_d, "IsNoCharge");
}

BOTW_EXPORT(0x02726304, &LastBossSwordWhirlSlash::loadParams_);
BOTW_EXPORT(0x02725e4c, (&constructAiZero<LastBossSwordWhirlSlash, kAiCtor, 0x1011e154u>));
BOTW_EXPORT(0x02725ebc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02726c24, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02726c60, &aiPostLeave);
BOTW_EXPORT(0x02726c6c, &LastBossSwordWhirlSlash::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

#include "Game/Actor/AI/aiWeaponOnetimeUse.h"

namespace uking::ai {

bool WeaponOnetimeUse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e24cu, 0x1048e250u, 0x101711d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101711c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101711b0u>>(type);
}

void WeaponOnetimeUse::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

BOTW_EXPORT(0x029711a0, &WeaponOnetimeUse::loadParams_);
BOTW_EXPORT(0x02970d44, (&constructAiZero<WeaponOnetimeUse, kAiCtor, 0x10171238u>));
BOTW_EXPORT(0x02970db4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02971844, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02971880, &aiPostLeave);
BOTW_EXPORT(0x0297188c, &WeaponOnetimeUse::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

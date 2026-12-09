// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLizalfosBreathAttack.h"

namespace uking::ai {

bool LizalfosBreathAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca60u, 0x1048ca64u, 0x1011fec0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011feb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011fea0u>>(type);
}

void LizalfosBreathAttack::leave_() {}

void LizalfosBreathAttack::loadParams_() {
    getStaticParam(&mMinAttackTimeForTired_s, "MinAttackTimeForTired");
    getStaticParam(&mMinTiredTime_s, "MinTiredTime");
    getStaticParam(&mTiredTimeRate_s, "TiredTimeRate");
}

BOTW_EXPORT(0x0273159c, &LizalfosBreathAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02730ef0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0273131c, &LizalfosBreathAttack::leave_);
BOTW_EXPORT(0x02731320, &LizalfosBreathAttack::loadParams_);

} // namespace uking::ai

#include "Game/Actor/AI/aiGuardianBattleBeamAttack.h"

namespace uking::ai {

bool GuardianBattleBeamAttack::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02674a78u, this, heap);
}

void GuardianBattleBeamAttack::leave_() { botw::abi::call<void>(0x02674a88u, this); }

bool GuardianBattleBeamAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c344u, 0x1048c348u, 0x10106584u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c33cu, 0x1048c340u, 0x10106574u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10106564u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10106554u>>(type);
}

void GuardianBattleBeamAttack::loadParams_() { botw::abi::call<void>(0x02674a8cu, this); }

BOTW_EXPORT(0x026753d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02674a24u>);
BOTW_EXPORT(0x02675424, &GuardianBattleBeamAttack::init_);
BOTW_EXPORT(0x02675460, &GuardianBattleBeamAttack::leave_);
BOTW_EXPORT(0x026756dc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02675718, &aiPostLeave);
BOTW_EXPORT(0x02675724, &GuardianBattleBeamAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02675464, &GuardianBattleBeamAttack::loadParams_);

} // namespace uking::ai

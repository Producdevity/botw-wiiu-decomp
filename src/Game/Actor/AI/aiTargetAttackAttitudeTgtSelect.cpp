#include "Game/Actor/AI/aiTargetAttackAttitudeTgtSelect.h"

namespace uking::ai {

bool TargetAttackAttitudeTgtSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de44u, 0x1048de48u, 0x10164efcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048de40u, 0x1048de3cu, 0x10164eecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10164edcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10164eccu>>(type);
}

void TargetAttackAttitudeTgtSelect::loadParams_() {
    botw::abi::call<void>(0x0291b054u, this);
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0291b694, &TargetAttackAttitudeTgtSelect::loadParams_);
BOTW_EXPORT(0x0291b4e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0291a998u>);
BOTW_EXPORT(0x0291be48, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0291be84, &aiPostLeave);
BOTW_EXPORT(0x0291be90, &TargetAttackAttitudeTgtSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

#include "Game/Actor/AI/aiPriestBossAttackGrave.h"

namespace uking::ai {

bool PriestBossAttackGrave::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02504eacu, this, heap);
}

void PriestBossAttackGrave::leave_() { botw::abi::call<void>(0x025054fcu, this); }

bool PriestBossAttackGrave::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d2bcu, 0x1048d2b8u, 0x1013b9e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b530u, 0x1048b534u, 0x1013b9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013b9c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013b9b8u>>(type);
}

void PriestBossAttackGrave::loadParams_() { botw::abi::call<void>(0x02505500u, this); }

BOTW_EXPORT(0x0280c9dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02504de4u>);
BOTW_EXPORT(0x0280ccd4, &PriestBossAttackGrave::init_);
BOTW_EXPORT(0x0280cd5c, &PriestBossAttackGrave::leave_);
BOTW_EXPORT(0x0280cdfc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0280ce38, &aiPostLeave);
BOTW_EXPORT(0x0280ce44, &PriestBossAttackGrave::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0280cd60, &PriestBossAttackGrave::loadParams_);

} // namespace uking::ai

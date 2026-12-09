#include "Game/Actor/AI/aiSeqGroundHitAssassinBoss.h"

namespace uking::ai {

bool SeqGroundHitAssassinBoss::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02890c0cu, this, heap);
}

void SeqGroundHitAssassinBoss::leave_() { botw::abi::call<void>(0x02890e28u, this); }

bool SeqGroundHitAssassinBoss::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d930u, 0x1048d934u, 0x1014f8ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c0f4u, 0x1048c0f8u, 0x1014f8dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014f8ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014f8bcu>>(type);
}

void SeqGroundHitAssassinBoss::loadParams_() { botw::abi::call<void>(0x02890e2cu, this); }

BOTW_EXPORT(0x02891214, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02890bb8u>);
BOTW_EXPORT(0x02891268, &SeqGroundHitAssassinBoss::init_);
BOTW_EXPORT(0x028912bc, &SeqGroundHitAssassinBoss::leave_);
BOTW_EXPORT(0x02891338, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02891374, &aiPostLeave);
BOTW_EXPORT(0x028914f0, &SeqGroundHitAssassinBoss::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028912c0, &SeqGroundHitAssassinBoss::loadParams_);

} // namespace uking::ai

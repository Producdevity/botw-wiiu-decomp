#include "Game/Actor/AI/aiPriestBossCircleFormationShoot.h"

namespace uking::ai {

bool PriestBossCircleFormationShoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0281b804u, this, heap);
}

void PriestBossCircleFormationShoot::leave_() { botw::abi::call<void>(0x0281bdccu, this); }

bool PriestBossCircleFormationShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d308u, 0x1048d30cu, 0x1013c8f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d2f8u, 0x1048d2fcu, 0x1013c8d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013c8c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013c8b0u>>(type);
}

BOTW_EXPORT(0x02811584, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0281b7a8u>);
BOTW_EXPORT(0x028115d8, &PriestBossCircleFormationShoot::init_);
BOTW_EXPORT(0x02811b9c, &PriestBossCircleFormationShoot::leave_);
BOTW_EXPORT(0x0281235c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02812398, &aiPostLeave);
BOTW_EXPORT(0x028123b0, &PriestBossCircleFormationShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

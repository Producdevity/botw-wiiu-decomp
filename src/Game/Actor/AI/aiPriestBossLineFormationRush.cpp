#include "Game/Actor/AI/aiPriestBossLineFormationRush.h"

namespace uking::ai {

bool PriestBossLineFormationRush::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0281b804u, this, heap);
}

void PriestBossLineFormationRush::leave_() { botw::abi::call<void>(0x0281bdccu, this); }

bool PriestBossLineFormationRush::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d42cu, 0x1048d428u, 0x10140524u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d2f8u, 0x1048d2fcu, 0x101404acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014049cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014048cu>>(type);
}

void PriestBossLineFormationRush::loadParams_() { botw::abi::call<void>(0x0281bfc0u, this); }

BOTW_EXPORT(0x0282d00c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0281b7a8u>);
BOTW_EXPORT(0x0282d060, &PriestBossLineFormationRush::init_);
BOTW_EXPORT(0x0282d258, &PriestBossLineFormationRush::leave_);
BOTW_EXPORT(0x0282dc38, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0282dc74, &aiPostLeave);
BOTW_EXPORT(0x0282dc88, &PriestBossLineFormationRush::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0282d25c, &PriestBossLineFormationRush::loadParams_);

} // namespace uking::ai

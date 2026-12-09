#include "Game/Actor/AI/aiPriestBossLineFormationAppear.h"

namespace uking::ai {

bool PriestBossLineFormationAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d418u, 0x1048d41cu, 0x10140074u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1b4u, 0x1048b1b8u, 0x10140064u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10140054u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10140044u>>(type);
}

void PriestBossLineFormationAppear::loadParams_() { botw::abi::call<void>(0x028986c0u, this); }

BOTW_EXPORT(0x0282b9bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0282bbb0, &aiPostLeave);
BOTW_EXPORT(0x0282bcc0, &PriestBossLineFormationAppear::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0282bb08, &PriestBossLineFormationAppear::loadParams_);

} // namespace uking::ai

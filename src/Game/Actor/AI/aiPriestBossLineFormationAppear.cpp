#include "Game/Actor/AI/aiPriestBossLineFormationAppear.h"

#include "Game/Actor/AI/aiGuest.h"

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

bool PriestBossLineFormationAppear::isChangeable() const {
    if (*rawPtr(mIsNotChangeable_s) != 0u)
        return false;
    const auto* child = vcallSelf<const ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (virtualCall<u32>(child, 0x0Cu, 5) != 0u)
        return true;
    if (*rawPtr(mIsEndChangeable_s) == 0u)
        return false;
    return virtualCall<u32>(child, 0x0Cu, 4) != 0u || virtualCall<u32>(child, 0x0Cu, 3) != 0u;
}

BOTW_EXPORT(0x0282b9bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0282bbbc, &PriestBossLineFormationAppear::isChangeable);
BOTW_EXPORT(0x0282bbb0, &aiPostLeave);
BOTW_EXPORT(0x0282bcc0, &PriestBossLineFormationAppear::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0282bb08, &PriestBossLineFormationAppear::loadParams_);

} // namespace uking::ai

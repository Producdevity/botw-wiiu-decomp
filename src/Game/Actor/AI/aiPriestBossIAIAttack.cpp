#include "Game/Actor/AI/aiPriestBossIAIAttack.h"

namespace uking::ai {

bool PriestBossIAIAttack::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026c9ee8u, this, heap);
}

void PriestBossIAIAttack::leave_() { botw::abi::call<void>(0x026ca378u, this); }

bool PriestBossIAIAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d390u, 0x1048d394u, 0x1013f44cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c690u, 0x1048c68cu, 0x1013f43cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013f42cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013f41cu>>(type);
}

void PriestBossIAIAttack::loadParams_() { botw::abi::call<void>(0x026ca37cu, this); }

BOTW_EXPORT(0x028240d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026c9e94u>);
BOTW_EXPORT(0x02824128, &PriestBossIAIAttack::init_);
BOTW_EXPORT(0x02824298, &PriestBossIAIAttack::leave_);
BOTW_EXPORT(0x02824518, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02824554, &aiPostLeave);
BOTW_EXPORT(0x02824568, &PriestBossIAIAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02824070, (&constructAiZero<PriestBossIAIAttack, 0x026c9df8u, 0x1013f4a0u, 0x0u>));
BOTW_EXPORT(0x0282429c, &PriestBossIAIAttack::loadParams_);

} // namespace uking::ai

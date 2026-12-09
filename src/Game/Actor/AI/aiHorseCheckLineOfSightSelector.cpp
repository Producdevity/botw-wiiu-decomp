#include "Game/Actor/AI/aiHorseCheckLineOfSightSelector.h"

namespace uking::ai {

bool HorseCheckLineOfSightSelector::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0253b118u, this, heap);
}

void HorseCheckLineOfSightSelector::leave_() { botw::abi::call<void>(0x0253b710u, this); }

bool HorseCheckLineOfSightSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5b0u, 0x1048c5b4u, 0x1010f3bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b780u, 0x1048b784u, 0x1010f3acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010f39cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010f38cu>>(type);
}

void HorseCheckLineOfSightSelector::loadParams_() { botw::abi::call<void>(0x0253b714u, this); }

BOTW_EXPORT(0x026b2e4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0253b0c4u>);
BOTW_EXPORT(0x026b2ea0, &HorseCheckLineOfSightSelector::init_);
BOTW_EXPORT(0x026b2eac, &HorseCheckLineOfSightSelector::leave_);
BOTW_EXPORT(0x026b2fa8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026b2fe4, &aiPostLeave);
BOTW_EXPORT(0x026b30d0, &HorseCheckLineOfSightSelector::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026b2eb0, &HorseCheckLineOfSightSelector::loadParams_);

} // namespace uking::ai

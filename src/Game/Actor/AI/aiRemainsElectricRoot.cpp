#include "Game/Actor/AI/aiRemainsElectricRoot.h"

namespace uking::ai {

bool RemainsElectricRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02862e28u, this, heap);
}

void RemainsElectricRoot::leave_() { botw::abi::call<void>(0x02863280u, this); }

bool RemainsElectricRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d720u, 0x1048d724u, 0x10147ddcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d718u, 0x1048d71cu, 0x10147dccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10147dbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10147dacu>>(type);
}

void RemainsElectricRoot::loadParams_() { botw::abi::call<void>(0x02863284u, this); }

BOTW_EXPORT(0x0285c22c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02862dd4u>);
BOTW_EXPORT(0x0285c280, &RemainsElectricRoot::init_);
BOTW_EXPORT(0x0285c360, &RemainsElectricRoot::leave_);
BOTW_EXPORT(0x0285c40c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0285c448, &aiPostLeave);
BOTW_EXPORT(0x0285c454, &RemainsElectricRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0285c1c8, (&constructAiZero<RemainsElectricRoot, 0x02862d5cu, 0x10147df4u, 0x0u>));
BOTW_EXPORT(0x0285c364, &RemainsElectricRoot::loadParams_);

} // namespace uking::ai

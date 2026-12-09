#include "Game/Actor/AI/aiRegistedActorNumTwoSelect.h"

namespace uking::ai {

bool RegistedActorNumTwoSelect::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02858434u, this, heap);
}

void RegistedActorNumTwoSelect::leave_() { botw::abi::call<void>(0x0285851cu, this); }

bool RegistedActorNumTwoSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d6f8u, 0x1048d6fcu, 0x10147598u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d6f0u, 0x1048d6f4u, 0x10147588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10147578u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10147568u>>(type);
}

BOTW_EXPORT(0x02858828, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028583e0u>);
BOTW_EXPORT(0x0285887c, &RegistedActorNumTwoSelect::init_);
BOTW_EXPORT(0x02858888, &RegistedActorNumTwoSelect::leave_);
BOTW_EXPORT(0x02858978, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028589b4, &aiPostLeave);
BOTW_EXPORT(0x02858aa0, &RegistedActorNumTwoSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

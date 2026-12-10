// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionElectricDie.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ElectricDie::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488140u, 0x10488144u, 0x10038140u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488130u, 0x10488134u, 0x10038130u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048710cu, 0x10487110u, 0x10038120u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x10038110u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10038100u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100380f0u>>(type);
}

void ElectricDie::loadParams_() { botw::abi::tail_call<void>(0x02180708u, this); }

BOTW_EXPORT(0x021810e0, &ElectricDie::loadParams_);
BOTW_EXPORT(0x02181020, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0217fca0u>);
BOTW_EXPORT(0x021811ec, &ElectricDie::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02180fbc, &constructActionWithPad<ElectricDie, 0x10038158u, 0x0217fa9cu, 0xf4u>);

} // namespace uking::action

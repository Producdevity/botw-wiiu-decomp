// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionElectricDie.h"

#include "Game/Actor/Action/actionCommon.h"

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

void ElectricDie::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02180440u, this);
    botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));
}

void ElectricDie::leave_() {
    botw::abi::call<void>(0x02c1a75cu, detail::ptrOf(mActor));
    botw::abi::call<void>(0x021806c8u, this);
}

bool ElectricDie::isChangeable() const {
    u32 val_1 = detail::readField<u32>(this, 0x8c);
    return (((val_1 ^ 1u) == 0 ? 1u : 0u)) != 0;
}

BOTW_EXPORT(0x02181074, &ElectricDie::enter_);
BOTW_EXPORT(0x021810a8, &ElectricDie::leave_);
BOTW_EXPORT(0x021811d8, &ElectricDie::isChangeable);
BOTW_EXPORT(0x021810e0, &ElectricDie::loadParams_);
BOTW_EXPORT(0x02181020, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0217fca0u>);
BOTW_EXPORT(0x021811ec, &ElectricDie::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02180fbc, &constructActionWithPad<ElectricDie, 0x10038158u, 0x0217fa9cu, 0xf4u>);

} // namespace uking::action

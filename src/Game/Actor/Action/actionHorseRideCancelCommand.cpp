// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideCancelCommand.h"

namespace uking::action {

bool HorseRideCancelCommand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489520u, 0x10489524u, 0x1006db88u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f8u, 0x104894fcu, 0x1006db60u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f0u, 0x104894f4u, 0x1006db50u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e8u, 0x104894ecu, 0x1006db40u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006db30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006db20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006db10u>>(type);
}

bool HorseRideCancelCommand::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02297cc8u, this, heap);
}
void HorseRideCancelCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02297d30u, this, params);
}
void HorseRideCancelCommand::calc_() { botw::abi::tail_call<void>(0x02297dacu, this); }
void HorseRideCancelCommand::leave_() { botw::abi::tail_call<void>(0x02297e00u, this); }
void HorseRideCancelCommand::loadParams_() { botw::abi::tail_call<void>(0x02297e04u, this); }

BOTW_EXPORT(0x02296e2c, &HorseRideCancelCommand::init_);
BOTW_EXPORT(0x02296e30, &HorseRideCancelCommand::enter_);
BOTW_EXPORT(0x02296e34, &HorseRideCancelCommand::calc_);
BOTW_EXPORT(0x02296e38, &HorseRideCancelCommand::leave_);
BOTW_EXPORT(0x02296e3c, &HorseRideCancelCommand::loadParams_);
BOTW_EXPORT(0x02296dd8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02297c74u>);
BOTW_EXPORT(0x02296f2c, &HorseRideCancelCommand::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

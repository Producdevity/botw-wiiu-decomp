// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideChargeCommand.h"

namespace uking::action {

bool HorseRideChargeCommand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489530u, 0x10489534u, 0x1006dd48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489528u, 0x1048952cu, 0x1006dd38u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f8u, 0x104894fcu, 0x1006dd10u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f0u, 0x104894f4u, 0x1006dd00u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e8u, 0x104894ecu, 0x1006dcf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006dce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006dcd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006dcc0u>>(type);
}

bool HorseRideChargeCommand::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0229ae38u, this, heap);
}
void HorseRideChargeCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0229ae3cu, this, params);
}
void HorseRideChargeCommand::calc_() { botw::abi::tail_call<void>(0x0229ae40u, this); }
void HorseRideChargeCommand::leave_() { botw::abi::tail_call<void>(0x0229ae44u, this); }
void HorseRideChargeCommand::loadParams_() { botw::abi::tail_call<void>(0x0229ae48u, this); }

BOTW_EXPORT(0x02297284, &HorseRideChargeCommand::init_);
BOTW_EXPORT(0x02297288, &HorseRideChargeCommand::enter_);
BOTW_EXPORT(0x0229728c, &HorseRideChargeCommand::calc_);
BOTW_EXPORT(0x02297290, &HorseRideChargeCommand::leave_);
BOTW_EXPORT(0x02297294, &HorseRideChargeCommand::loadParams_);
BOTW_EXPORT(0x02297434, &HorseRideChargeCommand::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

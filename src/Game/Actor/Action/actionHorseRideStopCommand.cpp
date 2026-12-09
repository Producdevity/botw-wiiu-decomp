// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideStopCommand.h"

namespace uking::action {

bool HorseRideStopCommand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489580u, 0x10489584u, 0x1006f2d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f8u, 0x104894fcu, 0x1006f2acu>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f0u, 0x104894f4u, 0x1006f29cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e8u, 0x104894ecu, 0x1006f28cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006f27cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006f26cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006f25cu>>(type);
}

bool HorseRideStopCommand::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02297cc8u, this, heap);
}
void HorseRideStopCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02297d30u, this, params);
}
void HorseRideStopCommand::calc_() { botw::abi::tail_call<void>(0x02297dacu, this); }
void HorseRideStopCommand::leave_() { botw::abi::tail_call<void>(0x02297e00u, this); }
void HorseRideStopCommand::loadParams_() { botw::abi::tail_call<void>(0x02297e04u, this); }

BOTW_EXPORT(0x0229c274, &HorseRideStopCommand::init_);
BOTW_EXPORT(0x0229c278, &HorseRideStopCommand::enter_);
BOTW_EXPORT(0x0229c27c, &HorseRideStopCommand::calc_);
BOTW_EXPORT(0x0229c280, &HorseRideStopCommand::leave_);
BOTW_EXPORT(0x0229c284, &HorseRideStopCommand::loadParams_);
BOTW_EXPORT(0x0229c220, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02297c74u>);
BOTW_EXPORT(0x0229c374, &HorseRideStopCommand::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

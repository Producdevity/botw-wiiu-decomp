// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideAngryGear1Coomand.h"

namespace uking::action {

bool HorseRideAngryGear1Coomand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489500u, 0x10489504u, 0x1006d518u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f8u, 0x104894fcu, 0x1006d4f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f0u, 0x104894f4u, 0x1006d4e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e8u, 0x104894ecu, 0x1006d4d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006d4c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006d4b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006d4a0u>>(type);
}

bool HorseRideAngryGear1Coomand::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02297cc8u, this, heap);
}
void HorseRideAngryGear1Coomand::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02297d30u, this, params);
}
void HorseRideAngryGear1Coomand::calc_() { botw::abi::tail_call<void>(0x02297dacu, this); }
void HorseRideAngryGear1Coomand::leave_() { botw::abi::tail_call<void>(0x02297e00u, this); }
void HorseRideAngryGear1Coomand::loadParams_() { botw::abi::tail_call<void>(0x02297e04u, this); }

BOTW_EXPORT(0x022954a4, &HorseRideAngryGear1Coomand::init_);
BOTW_EXPORT(0x022954a8, &HorseRideAngryGear1Coomand::enter_);
BOTW_EXPORT(0x022954ac, &HorseRideAngryGear1Coomand::calc_);
BOTW_EXPORT(0x022954b0, &HorseRideAngryGear1Coomand::leave_);
BOTW_EXPORT(0x022954b4, &HorseRideAngryGear1Coomand::loadParams_);
BOTW_EXPORT(0x02295450, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02297c74u>);
BOTW_EXPORT(0x022955a4, &HorseRideAngryGear1Coomand::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

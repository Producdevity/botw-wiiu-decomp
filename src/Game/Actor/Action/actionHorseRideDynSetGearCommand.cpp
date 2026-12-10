// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideDynSetGearCommand.h"

namespace uking::action {

bool HorseRideDynSetGearCommand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489540u, 0x10489544u, 0x1006e280u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f8u, 0x104894fcu, 0x1006e228u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f0u, 0x104894f4u, 0x1006e218u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e8u, 0x104894ecu, 0x1006e208u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006e1f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006e1e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006e1d8u>>(type);
}

bool HorseRideDynSetGearCommand::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02297cc8u, this, heap);
}
void HorseRideDynSetGearCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02297d30u, this, params);
}
void HorseRideDynSetGearCommand::calc_() { botw::abi::tail_call<void>(0x02297dacu, this); }
void HorseRideDynSetGearCommand::leave_() { botw::abi::tail_call<void>(0x02297e00u, this); }

void HorseRideDynSetGearCommand::loadParams_() {
    botw::abi::call<void>(0x02297e04u, this);
    getDynamicParam(&mGear_d, "Gear");
}

BOTW_EXPORT(0x02298284, &HorseRideDynSetGearCommand::loadParams_);
BOTW_EXPORT(0x02298274, &HorseRideDynSetGearCommand::init_);
BOTW_EXPORT(0x02298278, &HorseRideDynSetGearCommand::enter_);
BOTW_EXPORT(0x0229827c, &HorseRideDynSetGearCommand::calc_);
BOTW_EXPORT(0x02298280, &HorseRideDynSetGearCommand::leave_);
BOTW_EXPORT(0x02298220, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02297c74u>);
BOTW_EXPORT(0x022986e0, &HorseRideDynSetGearCommand::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideMoveToCommand.h"

namespace uking::action {

bool HorseRideMoveToCommand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489550u, 0x10489554u, 0x1006e798u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489528u, 0x1048952cu, 0x1006e758u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f8u, 0x104894fcu, 0x1006e730u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f0u, 0x104894f4u, 0x1006e720u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e8u, 0x104894ecu, 0x1006e710u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006e700u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006e6f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006e6e0u>>(type);
}

bool HorseRideMoveToCommand::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0229ae38u, this, heap);
}
void HorseRideMoveToCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0229ae3cu, this, params);
}
void HorseRideMoveToCommand::calc_() { botw::abi::tail_call<void>(0x0229ae40u, this); }
void HorseRideMoveToCommand::leave_() { botw::abi::tail_call<void>(0x0229ae44u, this); }
void HorseRideMoveToCommand::loadParams_() { botw::abi::tail_call<void>(0x0229ae48u, this); }

BOTW_EXPORT(0x02299aa4, &HorseRideMoveToCommand::init_);
BOTW_EXPORT(0x02299aa8, &HorseRideMoveToCommand::enter_);
BOTW_EXPORT(0x02299aac, &HorseRideMoveToCommand::calc_);
BOTW_EXPORT(0x02299ab0, &HorseRideMoveToCommand::leave_);
BOTW_EXPORT(0x02299ab4, &HorseRideMoveToCommand::loadParams_);
BOTW_EXPORT(0x02299c28, &HorseRideMoveToCommand::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

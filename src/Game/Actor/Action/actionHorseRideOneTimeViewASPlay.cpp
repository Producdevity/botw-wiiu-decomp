// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideOneTimeViewASPlay.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HorseRideOneTimeViewASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489568u, 0x1048956cu, 0x1006eba0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489560u, 0x10489564u, 0x1006eb90u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006eb80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006eb70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006eb60u>>(type);
}

bool HorseRideOneTimeViewASPlay::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0229cbc8u, this, heap);
}
void HorseRideOneTimeViewASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0229cbccu, this, params);
    mFlags.reset(Flag_Changeable);
}
void HorseRideOneTimeViewASPlay::leave_() { botw::abi::tail_call<void>(0x0229cc78u, this); }
void HorseRideOneTimeViewASPlay::loadParams_() { botw::abi::tail_call<void>(0x0229ccacu, this); }

BOTW_EXPORT(0x0229a5c0, &HorseRideOneTimeViewASPlay::init_);
BOTW_EXPORT(0x0229a5c4, &HorseRideOneTimeViewASPlay::enter_);
BOTW_EXPORT(0x0229a640, &HorseRideOneTimeViewASPlay::leave_);
BOTW_EXPORT(0x0229a644, &HorseRideOneTimeViewASPlay::loadParams_);
BOTW_EXPORT(0x0229a56c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0229cb74u>);
BOTW_EXPORT(0x0229a6e8, &HorseRideOneTimeViewASPlay::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0229a508,
            &constructActionWithPad<HorseRideOneTimeViewASPlay, 0x1006ebb0u, 0x0229cab4u, 0x18u>);

} // namespace uking::action

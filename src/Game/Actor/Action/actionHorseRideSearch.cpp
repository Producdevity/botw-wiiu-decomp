// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideSearch.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool HorseRideSearch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489570u, 0x10489574u, 0x1006ecf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006ecd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006ecc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006ecb0u>>(type);
}

bool HorseRideSearch::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02296accu, this, heap);
}
void HorseRideSearch::leave_() { botw::abi::tail_call<void>(0x02296adcu, this); }
void HorseRideSearch::loadParams_() { botw::abi::tail_call<void>(0x02296ae0u, this); }
bool HorseRideSearch::isFinished() const { return botw::abi::tail_call<bool>(0x02296aa0u, this); }

void HorseRideSearch::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02296ad4u, this, params);
    detail::writeField<f32>(this, 0x1c, 5.0f);
    detail::writeField<f32>(this, 0x20, -1.0f);
    detail::writeField<f32>(this, 0x18, 5.0f);
    botw::abi::call<void>(0x02296894u, this, detail::globalPtr(0x1006ed2cu), 1u);
    u8 val_1 = detail::readField<u8>(this, 0xb);
    detail::writeField<u8>(this, 0xb, static_cast<u8>((val_1 & 0xfffffffbu)));
    botw::abi::call<void>(0x0229a980u, this);
}

void HorseRideSearch::calc_() {
    botw::abi::call<void>(0x02296ad8u, this);
    f32 fval_1 = detail::readField<f32>(this, 0x18);
    if (fval_1 > 1.1920929e-07f) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x18));
        return;
    }
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x0229a9c8, &HorseRideSearch::enter_);
BOTW_EXPORT(0x0229aa38, &HorseRideSearch::calc_);
BOTW_EXPORT(0x0229a97c, &HorseRideSearch::init_);
BOTW_EXPORT(0x0229aaa0, &HorseRideSearch::leave_);
BOTW_EXPORT(0x0229aaa4, &HorseRideSearch::loadParams_);
BOTW_EXPORT(0x0229ac8c, &HorseRideSearch::isFinished);
BOTW_EXPORT(0x0229a928, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02296800u>);
BOTW_EXPORT(0x0229ab90, &HorseRideSearch::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

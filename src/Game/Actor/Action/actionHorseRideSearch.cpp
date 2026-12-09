// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideSearch.h"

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

BOTW_EXPORT(0x0229a97c, &HorseRideSearch::init_);
BOTW_EXPORT(0x0229aaa0, &HorseRideSearch::leave_);
BOTW_EXPORT(0x0229aaa4, &HorseRideSearch::loadParams_);
BOTW_EXPORT(0x0229ac8c, &HorseRideSearch::isFinished);
BOTW_EXPORT(0x0229a928, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02296800u>);
BOTW_EXPORT(0x0229ab90, &HorseRideSearch::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

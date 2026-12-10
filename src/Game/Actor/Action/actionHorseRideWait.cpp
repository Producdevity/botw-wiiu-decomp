// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideWait.h"

namespace uking::action {

bool HorseRideWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489590u, 0x10489594u, 0x1006f778u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006f768u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006f758u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006f748u>>(type);
}

bool HorseRideWait::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02296accu, this, heap);
}
void HorseRideWait::leave_() { botw::abi::tail_call<void>(0x02296adcu, this); }

void HorseRideWait::loadParams_() {
    botw::abi::call<void>(0x02296ae0u, this);
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
}

BOTW_EXPORT(0x0229d438, &HorseRideWait::loadParams_);
BOTW_EXPORT(0x0229d30c, &HorseRideWait::init_);
BOTW_EXPORT(0x0229d434, &HorseRideWait::leave_);
BOTW_EXPORT(0x0229d2b8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02296800u>);
BOTW_EXPORT(0x0229d554, &HorseRideWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

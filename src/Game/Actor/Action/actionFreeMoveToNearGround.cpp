// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreeMoveToNearGround.h"

namespace uking::action {

bool FreeMoveToNearGround::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ec8u, 0x10488ec4u, 0x1005c7c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104882a8u, 0x104882a4u, 0x1005c7b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104882a0u, 0x1048829cu, 0x1005c7a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005c798u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005c788u>>(type);
}

bool FreeMoveToNearGround::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0222f1f8u, this, heap);
}
void FreeMoveToNearGround::leave_() { botw::abi::tail_call<void>(0x0222f338u, this); }

void FreeMoveToNearGround::loadParams_() {
    botw::abi::call<void>(0x0222f33cu, this);
    getStaticParam(&mReduceSpeedRateWithWind_s, "ReduceSpeedRateWithWind");
    getStaticParam(&mWindVelocityLimit4Reduce_s, "WindVelocityLimit4Reduce");
}

BOTW_EXPORT(0x0222eaf8, &FreeMoveToNearGround::loadParams_);
BOTW_EXPORT(0x0222e6ec, &FreeMoveToNearGround::init_);
BOTW_EXPORT(0x0222eaf4, &FreeMoveToNearGround::leave_);
BOTW_EXPORT(0x0222e698, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0222f1a4u>);
BOTW_EXPORT(0x0222efa4, &FreeMoveToNearGround::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

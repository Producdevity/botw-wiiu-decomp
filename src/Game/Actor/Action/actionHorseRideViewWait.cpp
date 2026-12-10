// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideViewWait.h"

namespace uking::action {

bool HorseRideViewWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489560u, 0x10489564u, 0x1006f610u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006f600u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006f5f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006f5e0u>>(type);
}

bool HorseRideViewWait::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02296accu, this, heap);
}

void HorseRideViewWait::loadParams_() {
    botw::abi::call<void>(0x02296ae0u, this);
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0229ccac, &HorseRideViewWait::loadParams_);
BOTW_EXPORT(0x0229cbc8, &HorseRideViewWait::init_);
BOTW_EXPORT(0x0229cb74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02296800u>);
BOTW_EXPORT(0x0229d120, &HorseRideViewWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonBeastWeakPoint.h"

namespace uking::action {

void ForkGanonBeastWeakPoint::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mTargetSlotIdx_s, "TargetSlotIdx");
    getAITreeVariable(&mIsWeakPointAppearMode_a, "IsWeakPointAppearMode");
    getAITreeVariable(&mWeakPointActiveFlag_a, "WeakPointActiveFlag");
    getAITreeVariable(&mWeakPointAliveFlag_a, "WeakPointAliveFlag");
}

bool ForkGanonBeastWeakPoint::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b30u, 0x10488b34u, 0x100536e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x1005365cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005364cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005363cu>>(type);
}

bool ForkGanonBeastWeakPoint::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}
void ForkGanonBeastWeakPoint::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }

BOTW_EXPORT(0x022092c0, &ForkGanonBeastWeakPoint::init_);
BOTW_EXPORT(0x022094c4, &ForkGanonBeastWeakPoint::leave_);
BOTW_EXPORT(0x022094c8, &ForkGanonBeastWeakPoint::loadParams_);

BOTW_EXPORT(0x0220926c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x02209834, &ForkGanonBeastWeakPoint::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

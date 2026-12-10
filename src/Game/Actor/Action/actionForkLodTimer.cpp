// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkLodTimer.h"

namespace uking::action {

bool ForkLodTimer::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488bf0u, 0x10488bf4u, 0x100555f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x100555e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100555d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100555c8u>>(type);
}

bool ForkLodTimer::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}
void ForkLodTimer::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }

void ForkLodTimer::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this);
    getStaticParam(&mWaitFrame_s, "WaitFrame");
}

BOTW_EXPORT(0x02211658, &ForkLodTimer::loadParams_);
BOTW_EXPORT(0x02211538, &ForkLodTimer::init_);
BOTW_EXPORT(0x02211654, &ForkLodTimer::leave_);
BOTW_EXPORT(0x022114e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x0221178c, &ForkLodTimer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

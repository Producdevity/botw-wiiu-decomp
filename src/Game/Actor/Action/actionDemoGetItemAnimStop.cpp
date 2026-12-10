// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoGetItemAnimStop.h"

namespace uking::action {

bool DemoGetItemAnimStop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e40u, 0x10487e44u, 0x100304b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e38u, 0x10487e3cu, 0x100304a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10030494u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10030484u>>(type);
}

bool DemoGetItemAnimStop::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x031124f8u, this, heap);
}

void DemoGetItemAnimStop::loadParams_() {
    botw::abi::call<void>(0x03112500u, this);
    getStaticParam(&mWaitASKeyName_s, "WaitASKeyName");
}

BOTW_EXPORT(0x0215856c, &DemoGetItemAnimStop::loadParams_);
BOTW_EXPORT(0x02158568, &DemoGetItemAnimStop::init_);
BOTW_EXPORT(0x02158448, &ksys::act::ai::ActionBase::destroyBaseDefault<0x03112434u>);
BOTW_EXPORT(0x021586a4, &DemoGetItemAnimStop::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

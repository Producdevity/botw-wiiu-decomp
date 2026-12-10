// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNpcRideWaitAction.h"

namespace uking::action {

bool NpcRideWaitAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489dc8u, 0x10489dccu, 0x10085288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489dc0u, 0x10489dc4u, 0x10085278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085258u>>(type);
}

void NpcRideWaitAction::leave_() { botw::abi::tail_call<void>(0x03329004u, this); }

void NpcRideWaitAction::loadParams_() {
    botw::abi::call<void>(0x03329040u, this);
    getDynamicParam(&mGearSpeed_d, "GearSpeed");
}

BOTW_EXPORT(0x0231dd50, &NpcRideWaitAction::loadParams_);
BOTW_EXPORT(0x0231dd4c, &NpcRideWaitAction::leave_);
BOTW_EXPORT(0x0231e178, &NpcRideWaitAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

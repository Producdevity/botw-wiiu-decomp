// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventCreateParaShawlSetToPlayer.h"

namespace uking::action {

bool EventCreateParaShawlSetToPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488328u, 0x1048832cu, 0x1003d264u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003d1ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003d1dcu>>(type);
}

bool EventCreateParaShawlSetToPlayer::init_(sead::Heap* heap) { return true; }

void EventCreateParaShawlSetToPlayer::leave_() {}

void EventCreateParaShawlSetToPlayer::loadParams_() {
    getDynamicParam(&mParaShawlType_d, "ParaShawlType");
}

BOTW_EXPORT(0x021a1238, &EventCreateParaShawlSetToPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021a0498, &EventCreateParaShawlSetToPlayer::init_);
BOTW_EXPORT(0x021a0a60, &EventCreateParaShawlSetToPlayer::leave_);
BOTW_EXPORT(0x021a0a64, &EventCreateParaShawlSetToPlayer::loadParams_);

} // namespace uking::action

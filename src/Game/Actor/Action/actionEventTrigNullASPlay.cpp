// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventTrigNullASPlay.h"

namespace uking::action {

void EventTrigNullASPlay::loadParams_() {
    getDynamicParam(&mASSlot_d, "ASSlot");
    getDynamicParam(&mSequenceBank_d, "SequenceBank");
    getDynamicParam(&mIsIgnoreSame_d, "IsIgnoreSame");
    getDynamicParam(&mASName_d, "ASName");
}

bool EventTrigNullASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885a0u, 0x104885a4u, 0x10043dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10043decu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10043ddcu>>(type);
}

BOTW_EXPORT(0x021c4d68, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021c4e30, &EventTrigNullASPlay::loadParams_);
BOTW_EXPORT(0x021c5928, &EventTrigNullASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventIncreasePorchItemAction.h"

namespace uking::action {

void EventIncreasePorchItemAction::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mPorchItemName_d, "PorchItemName");
}

bool EventIncreasePorchItemAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd78u, 0x10492c80u, 0x102a5358u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a5348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a5338u>>(type);
}

BOTW_EXPORT(0x032b42d0, &EventIncreasePorchItemAction::loadParams_);
BOTW_EXPORT(0x032b4b9c, &EventIncreasePorchItemAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032b4c58, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

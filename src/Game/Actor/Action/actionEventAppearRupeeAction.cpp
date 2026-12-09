// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventAppearRupeeAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventAppearRupeeAction::loadParams_() { getDynamicParam(&mIsVisible_d, "IsVisible"); }

bool EventAppearRupeeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd48u, 0x10492c60u, 0x102a47b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a47a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a4794u>>(type);
}

BOTW_EXPORT(0x032b0cd4, &constructAction<EventAppearRupeeAction, 0x102a47d0u>);
BOTW_EXPORT(0x032b0d84, &EventAppearRupeeAction::loadParams_);
BOTW_EXPORT(0x032b116c, &EventAppearRupeeAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032b1228, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

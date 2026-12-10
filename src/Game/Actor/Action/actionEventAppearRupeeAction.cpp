// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventAppearRupeeAction.h"

#include "Game/Actor/Action/actionCommon.h"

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

bool EventAppearRupeeAction::oneShot_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mIsVisible_d), 0x0);
    if (val_1 == 0) {
        botw::abi::call<void>(0x03392224u, nullptr);
        return true;
    } else {
        botw::abi::call<void>(0x0339227cu, this);
        return true;
    }
}

BOTW_EXPORT(0x032b0d40, &EventAppearRupeeAction::oneShot_);
BOTW_EXPORT(0x032b0cd4, &constructAction<EventAppearRupeeAction, 0x102a47d0u>);
BOTW_EXPORT(0x032b0d84, &EventAppearRupeeAction::loadParams_);
BOTW_EXPORT(0x032b116c, &EventAppearRupeeAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032b1228, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

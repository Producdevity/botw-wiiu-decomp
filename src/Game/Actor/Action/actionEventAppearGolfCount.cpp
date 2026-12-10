// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventAppearGolfCount.h"

namespace uking::action {

void EventAppearGolfCount::loadParams_() {
    getDynamicParam(&mGameDataIntTargetCounter_d, "GameDataIntTargetCounter");
}

bool EventAppearGolfCount::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104882d4u, 0x104882d8u, 0x1003bf0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003befcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003beecu>>(type);
}

bool EventAppearGolfCount::oneShot_() {
    botw::abi::call<void>(0x03077480u, &mGameDataIntTargetCounter_d);
    return true;
}

BOTW_EXPORT(0x02198ec8, &EventAppearGolfCount::oneShot_);
BOTW_EXPORT(0x02198e74, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02198ef8, &EventAppearGolfCount::loadParams_);
BOTW_EXPORT(0x021994d0, &EventAppearGolfCount::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

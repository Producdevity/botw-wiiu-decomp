#include "Game/Actor/Action/actionEventBgmStartAction.h"

namespace uking::action {

bool EventBgmStartAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd54u, 0x10494000u, 0x102d1808u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d17f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d17e8u>>(type);
}

void EventBgmStartAction::loadParams_() { getDynamicParam(&mBgmName_d, "BgmName"); }

BOTW_EXPORT(0x03500bc4, &EventBgmStartAction::loadParams_);
BOTW_EXPORT(0x03500b30, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03500fc8, &EventBgmStartAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

#include "Game/Actor/Action/actionEventBgmCtrlAction.h"

namespace uking::action {

bool EventBgmCtrlAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd50u, 0x10493ff8u, 0x102d1670u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d1660u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d1650u>>(type);
}

void EventBgmCtrlAction::loadParams_() { getDynamicParam(&mCtrlType_d, "CtrlType"); }

BOTW_EXPORT(0x035005dc, &EventBgmCtrlAction::loadParams_);
BOTW_EXPORT(0x03500328, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x035009e0, &EventBgmCtrlAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

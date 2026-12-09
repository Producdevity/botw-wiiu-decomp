// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventControlRupeeUI.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventControlRupeeUI::loadParams_() {
    getDynamicParam(&mTargetValue_d, "TargetValue");
    getDynamicParam(&mIsAppear_d, "IsAppear");
}

bool EventControlRupeeUI::init_(sead::Heap* heap) { return true; }

bool EventControlRupeeUI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488320u, 0x10488324u, 0x1003d0a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003d090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003d080u>>(type);
}

BOTW_EXPORT(0x0219fa40, &EventControlRupeeUI::loadParams_);

BOTW_EXPORT(0x0219f92c, &constructAction<EventControlRupeeUI, 0x1003d0dcu>);
BOTW_EXPORT(0x0219f99c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0219fa38, &EventControlRupeeUI::init_);
BOTW_EXPORT(0x021a030c, &EventControlRupeeUI::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

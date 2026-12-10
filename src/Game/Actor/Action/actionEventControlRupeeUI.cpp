// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventControlRupeeUI.h"

#include "Game/Actor/Action/actionCommon.h"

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

bool EventControlRupeeUI::oneShot_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsAppear_d), 0x0);
    if (val_1 == 0) {
        botw::abi::call<void>(0x030778f4u, this);
        return true;
    } else {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mTargetValue_d), 0x0);
        botw::abi::call<void>(0x03077824u, val_2);
        return true;
    }
}

BOTW_EXPORT(0x0219f9f0, &EventControlRupeeUI::oneShot_);
BOTW_EXPORT(0x0219fa40, &EventControlRupeeUI::loadParams_);

BOTW_EXPORT(0x0219f92c, &constructAction<EventControlRupeeUI, 0x1003d0dcu>);
BOTW_EXPORT(0x0219f99c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0219fa38, &EventControlRupeeUI::init_);
BOTW_EXPORT(0x021a030c, &EventControlRupeeUI::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

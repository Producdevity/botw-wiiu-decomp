// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayUiStaffRollImage.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventPlayUiStaffRollImage::loadParams_() {
    getDynamicParam(&mClipIndex_d, "ClipIndex");
    getDynamicParam(&mStartIdx_d, "StartIdx");
    getDynamicParam(&mEndIdx_d, "EndIdx");
}

bool EventPlayUiStaffRollImage::init_(sead::Heap* heap) { return true; }

void EventPlayUiStaffRollImage::leave_() {}

bool EventPlayUiStaffRollImage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488484u, 0x10488488u, 0x10040dc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10040db4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10040da4u>>(type);
}

BOTW_EXPORT(0x021b60f8, &EventPlayUiStaffRollImage::loadParams_);

BOTW_EXPORT(0x021b5d84, &constructAction<EventPlayUiStaffRollImage, 0x10041034u>);
BOTW_EXPORT(0x021b5e10, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b5e64, &EventPlayUiStaffRollImage::init_);
BOTW_EXPORT(0x021b60f4, &EventPlayUiStaffRollImage::leave_);
BOTW_EXPORT(0x021b7070, &EventPlayUiStaffRollImage::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

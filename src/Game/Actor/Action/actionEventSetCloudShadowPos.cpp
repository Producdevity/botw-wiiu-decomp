// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetCloudShadowPos.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventSetCloudShadowPos::loadParams_() {
    getDynamicParam(&msetPos_x_d, "setPos_x");
    getDynamicParam(&msetPos_y_d, "setPos_y");
}

bool EventSetCloudShadowPos::init_(sead::Heap* heap) { return true; }

void EventSetCloudShadowPos::calc_() {}

void EventSetCloudShadowPos::leave_() {}

bool EventSetCloudShadowPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104884f8u, 0x104884fcu, 0x100422d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100422c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100422b8u>>(type);
}

BOTW_EXPORT(0x021bc044, &EventSetCloudShadowPos::loadParams_);

BOTW_EXPORT(0x021bbf38, &constructAction<EventSetCloudShadowPos, 0x10042308u>);
BOTW_EXPORT(0x021bbfa8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021bbffc, &EventSetCloudShadowPos::init_);
BOTW_EXPORT(0x021bc03c, &EventSetCloudShadowPos::calc_);
BOTW_EXPORT(0x021bc040, &EventSetCloudShadowPos::leave_);
BOTW_EXPORT(0x021bc55c, &EventSetCloudShadowPos::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetCloudShadowMove.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/worldMgrView.h"

namespace uking::action {

void EventSetCloudShadowMove::calc_() {
    void* cloud = getWorldMgr()->getSubMgr(1);
    botw::abi::call<void>(0x0365b350u, cloud, static_cast<f32>(*msetSpeed_x_d),
                          static_cast<f32>(*msetSpeed_y_d));
}

void EventSetCloudShadowMove::loadParams_() {
    getDynamicParam(&msetSpeed_x_d, "setSpeed_x");
    getDynamicParam(&msetSpeed_y_d, "setSpeed_y");
}

bool EventSetCloudShadowMove::init_(sead::Heap* heap) { return true; }

void EventSetCloudShadowMove::enter_(ksys::act::ai::InlineParamPack* params) {}

void EventSetCloudShadowMove::leave_() {}

bool EventSetCloudShadowMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104884f0u, 0x104884f4u, 0x10042188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10042178u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10042168u>>(type);
}

BOTW_EXPORT(0x021bb964, &EventSetCloudShadowMove::loadParams_);

BOTW_EXPORT(0x021bb858, &constructAction<EventSetCloudShadowMove, 0x100421b8u>);
BOTW_EXPORT(0x021bb8c8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021bb91c, &EventSetCloudShadowMove::init_);
BOTW_EXPORT(0x021bb924, &EventSetCloudShadowMove::enter_);
BOTW_EXPORT(0x021bb928, &EventSetCloudShadowMove::calc_);
BOTW_EXPORT(0x021bb960, &EventSetCloudShadowMove::leave_);
BOTW_EXPORT(0x021bbe7c, &EventSetCloudShadowMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

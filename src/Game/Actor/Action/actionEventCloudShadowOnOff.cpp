// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventCloudShadowOnOff.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/worldMgrView.h"

namespace uking::action {

void EventCloudShadowOnOff::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* cloud = getWorldMgr()->getSubMgr<WorldCloudSubMgrView>(1);
    cloud->mCloudShadowFlag = 1u;
}

void EventCloudShadowOnOff::calc_() {
    auto* cloud = getWorldMgr()->getSubMgr<WorldCloudSubMgrView>(1);
    cloud->mCloudShadowFlag = 1u;
}

bool EventCloudShadowOnOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488314u, 0x10488318u, 0x1003cf68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003cf58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003cf48u>>(type);
}

BOTW_EXPORT(0x0219f670, &constructAction<EventCloudShadowOnOff, 0x1003cf80u>);
BOTW_EXPORT(0x0219f6d4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0219f730, &EventCloudShadowOnOff::enter_);
BOTW_EXPORT(0x0219f75c, &EventCloudShadowOnOff::calc_);
BOTW_EXPORT(0x0219f870, &EventCloudShadowOnOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

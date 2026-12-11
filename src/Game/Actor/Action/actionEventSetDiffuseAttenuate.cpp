// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetDiffuseAttenuate.h"
#include "Game/Actor/Action/eventEnvViews.h"
#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventSetDiffuseAttenuate::calc_() {
    auto* env = getWorldMgr()->getSubMgr<WorldEnvSubMgrView>(6);
    env->mDiffuseAttenuate = quietF32(static_cast<f32>(*detail::ptrOf(mdiameter_d)));
    env->mDiffuseAttenuateMode = 2;
    detail::setFinished(this);
}

bool EventSetDiffuseAttenuate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488500u, 0x10488504u, 0x10042428u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10042418u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10042408u>>(type);
}

bool EventSetDiffuseAttenuate::init_(sead::Heap* heap) { return true; }

void EventSetDiffuseAttenuate::enter_(ksys::act::ai::InlineParamPack* params) {}

void EventSetDiffuseAttenuate::leave_() {}

void EventSetDiffuseAttenuate::loadParams_() { getDynamicParam(&mdiameter_d, "diameter"); }

BOTW_EXPORT(0x021bc6e4, &EventSetDiffuseAttenuate::calc_);
BOTW_EXPORT(0x021bcb40, &EventSetDiffuseAttenuate::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021bc684, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021bc6d8, &EventSetDiffuseAttenuate::init_);
BOTW_EXPORT(0x021bc6e0, &EventSetDiffuseAttenuate::enter_);
BOTW_EXPORT(0x021bc720, &EventSetDiffuseAttenuate::leave_);
BOTW_EXPORT(0x021bc724, &EventSetDiffuseAttenuate::loadParams_);

BOTW_EXPORT(0x021bc618, &constructAction<EventSetDiffuseAttenuate, 0x1004244cu>);

} // namespace uking::action

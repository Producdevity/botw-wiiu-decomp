// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetCharAmbientScale.h"
#include "Game/Actor/Action/eventEnvViews.h"
#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventSetCharAmbientScale::calc_() {
    botw::GuestLocal<EventColorScale> color;
    color->r = quietF32(static_cast<f32>(*detail::ptrOf(mRscale_d)));
    color->g = quietF32(static_cast<f32>(*detail::ptrOf(mGscale_d)));
    color->b = quietF32(static_cast<f32>(*detail::ptrOf(mBscale_d)));
    color->scale = 1.0f;
    auto* wm = getWorldMgr();
    if (!wm) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }
    botw::abi::call<void>(0x0364c320u, wm->getSubMgr(6), color.ptr());
    detail::setFinished(this);
}

void EventSetCharAmbientScale::loadParams_() {
    getDynamicParam(&mRscale_d, "Rscale");
    getDynamicParam(&mGscale_d, "Gscale");
    getDynamicParam(&mBscale_d, "Bscale");
}

bool EventSetCharAmbientScale::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104884e8u, 0x104884ecu, 0x10042034u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10042024u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10042014u>>(type);
}

BOTW_EXPORT(0x021bb094, &EventSetCharAmbientScale::calc_);
BOTW_EXPORT(0x021bafa8, &constructAction<EventSetCharAmbientScale, 0x10042068u>);
BOTW_EXPORT(0x021bb034, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021bb170, &EventSetCharAmbientScale::loadParams_);
BOTW_EXPORT(0x021bb79c, &EventSetCharAmbientScale::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

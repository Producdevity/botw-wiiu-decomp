// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetCharaMainLightScale.h"
#include "Game/Actor/Action/eventEnvViews.h"
#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventSetCharaMainLightScale::calc_() {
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
    botw::abi::call<void>(0x0364c350u, wm->getSubMgr(6), color.ptr());
    detail::setFinished(this);
}

void EventSetCharaMainLightScale::loadParams_() {
    getDynamicParam(&mRscale_d, "Rscale");
    getDynamicParam(&mGscale_d, "Gscale");
    getDynamicParam(&mBscale_d, "Bscale");
}

bool EventSetCharaMainLightScale::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104884e0u, 0x104884e4u, 0x10041ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10041ed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10041ec0u>>(type);
}

BOTW_EXPORT(0x021ba7e4, &EventSetCharaMainLightScale::calc_);
BOTW_EXPORT(0x021ba6f8, &constructAction<EventSetCharaMainLightScale, 0x10041f14u>);
BOTW_EXPORT(0x021ba784, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021ba8c0, &EventSetCharaMainLightScale::loadParams_);
BOTW_EXPORT(0x021baeec, &EventSetCharaMainLightScale::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

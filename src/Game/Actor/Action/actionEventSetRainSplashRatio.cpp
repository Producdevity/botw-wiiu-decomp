// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetRainSplashRatio.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/eventEnvViews.h"
#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventSetRainSplashRatio::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x24) != 0)
        return;
    auto* wm = getWorldMgr();
    if (!wm) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }
    auto* rain = wm->getSubMgr<WorldRainSubMgrView>(3);
    const f32 ratio = static_cast<f32>(*detail::ptrOf(mRainSplashRatio_d));
    rain->mSplashMode = 1;
    rain->mSplashRatio = detail::floatToS32(static_cast<f64>(ratio));
    detail::setFinished(this);
}

bool EventSetRainSplashRatio::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488560u, 0x10488564u, 0x100433e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100433d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100433c4u>>(type);
}

bool EventSetRainSplashRatio::init_(sead::Heap* heap) { return true; }

void EventSetRainSplashRatio::enter_(ksys::act::ai::InlineParamPack* params) {}

void EventSetRainSplashRatio::leave_() {}

void EventSetRainSplashRatio::loadParams_() {
    getDynamicParam(&mRainSplashRatio_d, "RainSplashRatio");
}

BOTW_EXPORT(0x021c208c, &EventSetRainSplashRatio::calc_);
BOTW_EXPORT(0x021c2568, &EventSetRainSplashRatio::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021c202c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021c2080, &EventSetRainSplashRatio::init_);
BOTW_EXPORT(0x021c2088, &EventSetRainSplashRatio::enter_);
BOTW_EXPORT(0x021c2148, &EventSetRainSplashRatio::leave_);
BOTW_EXPORT(0x021c214c, &EventSetRainSplashRatio::loadParams_);

BOTW_EXPORT(0x021c1fc0, &constructAction<EventSetRainSplashRatio, 0x1004340cu>);

} // namespace uking::action

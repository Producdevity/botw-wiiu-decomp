// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventChangeShadowNearAndFar.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct ShadowSubView {
    BOTW_PAD(0x00, 0x0a);
    be<u16> mFlags{};
    BOTW_PAD(0x0c, 0x538 - 0x0c);
    be<f32> mNearVal{};
    be<f32> mFarVal{};
};
BOTW_CHECK_OFFSET(ShadowSubView, mFlags, 0x0a);
BOTW_CHECK_OFFSET(ShadowSubView, mNearVal, 0x538);
BOTW_CHECK_OFFSET(ShadowSubView, mFarVal, 0x53c);

struct ShadowMgrView {
    BOTW_PAD(0x00, 0x84c);
    gptr<ShadowSubView> mShadowSub{};
};
BOTW_CHECK_OFFSET(ShadowMgrView, mShadowSub, 0x84c);

} // namespace

void EventChangeShadowNearAndFar::calc_() {
    auto* mgr = detail::readGlobalPtr<ShadowMgrView>(0x1046f428u);
    if (mgr == nullptr)
        return;
    auto* sub = detail::ptrOf(mgr->mShadowSub);
    if (sub == nullptr)
        return;
    if (detail::readBool(*mIsNearSetManual_d)) {
        sub->mNearVal = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(*detail::ptrOf(mManualNearValue_d))));
        sub->mFlags = static_cast<u16>(static_cast<u16>(sub->mFlags) | 0x100u);
    }
    if (detail::readBool(*mIsFarSetManual_d)) {
        sub->mFarVal =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(*detail::ptrOf(mManualFarValue_d))));
        sub->mFlags = static_cast<u16>(static_cast<u16>(sub->mFlags) | 0x200u);
    }
}

void EventChangeShadowNearAndFar::loadParams_() {
    getDynamicParam(&mManualNearValue_d, "ManualNearValue");
    getDynamicParam(&mManualFarValue_d, "ManualFarValue");
    getDynamicParam(&mIsNearSetManual_d, "IsNearSetManual");
    getDynamicParam(&mIsFarSetManual_d, "IsFarSetManual");
}

bool EventChangeShadowNearAndFar::init_(sead::Heap* heap) { return true; }

void EventChangeShadowNearAndFar::enter_(ksys::act::ai::InlineParamPack* params) {}

void EventChangeShadowNearAndFar::leave_() {}

bool EventChangeShadowNearAndFar::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f0cu, 0x10486f10u, 0x1000d6a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000d694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000d684u>>(type);
}

BOTW_EXPORT(0x0207871c, &EventChangeShadowNearAndFar::loadParams_);

BOTW_EXPORT(0x020785b8, &constructAction<EventChangeShadowNearAndFar, 0x1000d6fcu>);
BOTW_EXPORT(0x02078648, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0207869c, &EventChangeShadowNearAndFar::init_);
BOTW_EXPORT(0x020786a4, &EventChangeShadowNearAndFar::enter_);
BOTW_EXPORT(0x020786a8, &EventChangeShadowNearAndFar::calc_);
BOTW_EXPORT(0x02078718, &EventChangeShadowNearAndFar::leave_);
BOTW_EXPORT(0x02079038, &EventChangeShadowNearAndFar::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

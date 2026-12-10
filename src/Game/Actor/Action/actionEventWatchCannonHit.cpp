// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventWatchCannonHit.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EventWatchCannonHit::loadParams_() {
    getDynamicParam(&mWatchFrame_d, "WatchFrame");
    getDynamicParam(&mXLinkKey_d, "XLinkKey");
}

bool EventWatchCannonHit::init_(sead::Heap* heap) { return true; }

void EventWatchCannonHit::leave_() {}

bool EventWatchCannonHit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885d8u, 0x104885dcu, 0x10044d40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10044d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10044d20u>>(type);
}

void EventWatchCannonHit::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<f32>(this, 0x1c, 0.0f);
}

BOTW_EXPORT(0x021c9be8, &EventWatchCannonHit::enter_);
BOTW_EXPORT(0x021c9da4, &EventWatchCannonHit::loadParams_);

BOTW_EXPORT(0x021c9b8c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021c9be0, &EventWatchCannonHit::init_);
BOTW_EXPORT(0x021c9da0, &EventWatchCannonHit::leave_);
BOTW_EXPORT(0x021ca494, &EventWatchCannonHit::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

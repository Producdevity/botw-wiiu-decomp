// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventChangeFadeColor.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventChangeFadeColor::loadParams_() {
    getDynamicParam(&mFrame_d, "Frame");
    getDynamicParam(&mColor_d, "Color");
}

bool EventChangeFadeColor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488304u, 0x10488308u, 0x1003cbb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003cba4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003cb94u>>(type);
}

void EventChangeFadeColor::enter_(ksys::act::ai::InlineParamPack* params) {
    u32 res_1 = botw::abi::call<u32>(0x0219da54u, this, params);
    if (res_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mColor_d), 0x0);
    if (val_2 == 0) {
        botw::abi::call<void>(0x035f3e04u, res_1, 1u);
        return;
    }
    detail::setFailed(this);
}

void EventChangeFadeColor::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    detail::vcallAt<void>(this, 0xc, 0x24);
}

BOTW_EXPORT(0x0219daf0, &EventChangeFadeColor::enter_);
BOTW_EXPORT(0x0219db58, &EventChangeFadeColor::calc_);
BOTW_EXPORT(0x0219d988, &constructAction<EventChangeFadeColor, 0x1003cc0cu>);
BOTW_EXPORT(0x0219d9f8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0219dbb0, &EventChangeFadeColor::loadParams_);
BOTW_EXPORT(0x0219e0c8, &EventChangeFadeColor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

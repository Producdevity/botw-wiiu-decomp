// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventAppearRaceResult.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventAppearRaceResult::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104882dcu, 0x104882e0u, 0x1003c06cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003c05cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003c04cu>>(type);
}

bool EventAppearRaceResult::init_(sead::Heap* heap) { return true; }

void EventAppearRaceResult::loadParams_() { getDynamicParam(&mResultType_d, "ResultType"); }

bool EventAppearRaceResult::oneShot_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mResultType_d), 0x0);
    botw::abi::call<void>(0x030777a0u, val_1);
    return true;
}

BOTW_EXPORT(0x0219964c, &EventAppearRaceResult::oneShot_);
BOTW_EXPORT(0x02199c74, &EventAppearRaceResult::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021995f8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02199678, &EventAppearRaceResult::init_);
BOTW_EXPORT(0x02199680, &EventAppearRaceResult::loadParams_);

BOTW_EXPORT(0x0219958c, &constructAction<EventAppearRaceResult, 0x1003c09cu>);

} // namespace uking::action

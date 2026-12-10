// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventCancelGet.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventCancelGet::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104882f4u, 0x104882f8u, 0x1003c72cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003c71cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003c70cu>>(type);
}

bool EventCancelGet::oneShot_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x364, static_cast<u32>((val_1 & 0xffffffdfu)));
    return true;
}

BOTW_EXPORT(0x0219c860, &EventCancelGet::oneShot_);
BOTW_EXPORT(0x0219c7a8, &constructAction<EventCancelGet, 0x1003c744u>);
BOTW_EXPORT(0x0219c80c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0219c968, &EventCancelGet::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

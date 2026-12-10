// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventEnableModelDraw.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventEnableModelDraw::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488378u, 0x1048837cu, 0x1003de70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003de60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003de50u>>(type);
}

bool EventEnableModelDraw::oneShot_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x364, static_cast<u32>((val_1 & 0xffffffdfu)));
    return true;
}

BOTW_EXPORT(0x021a3f40, &EventEnableModelDraw::oneShot_);
BOTW_EXPORT(0x021a3e88, &constructAction<EventEnableModelDraw, 0x1003de88u>);
BOTW_EXPORT(0x021a3eec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a4048, &EventEnableModelDraw::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

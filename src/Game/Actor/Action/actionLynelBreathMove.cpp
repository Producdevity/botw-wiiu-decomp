// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelBreathMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool LynelBreathMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104899e8u, 0x104899e4u, 0x1007ab94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007ab84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007ab74u>>(type);
}

bool LynelBreathMove::init_(sead::Heap* heap) {
    (void)heap;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x364, static_cast<u32>((val_1 | 0x2000u)));
    return true;
}

BOTW_EXPORT(0x022ec034, &LynelBreathMove::init_);
BOTW_EXPORT(0x022ebfe0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022ec874, &LynelBreathMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

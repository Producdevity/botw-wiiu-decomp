// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerBindSheikPad.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerBindSheikPad::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe60u, 0x10490ed4u, 0x101c8f34u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c8f24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c8f14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c8f04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c8ef4u>>(type);
}

bool PlayerBindSheikPad::oneShot_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x840);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x840, static_cast<u32>((val_1 | 0x8000u)));
    return true;
}

BOTW_EXPORT(0x02c65198, &PlayerBindSheikPad::oneShot_);
BOTW_EXPORT(0x02c65144, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c65484, &PlayerBindSheikPad::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02c650e0,
            &constructActionWithPad<PlayerBindSheikPad, 0x101c8f58u, 0x02c6430cu, 0x4u>);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerUnbindSheikPad.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerUnbindSheikPad::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490098u, 0x1049113cu, 0x101dbcd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dbcc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dbcb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dbca0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dbc90u>>(type);
}

bool PlayerUnbindSheikPad::oneShot_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x840);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x840, static_cast<u32>((val_1 & 0xffff7fffu)));
    return true;
}

BOTW_EXPORT(0x02cede18, &PlayerUnbindSheikPad::oneShot_);
BOTW_EXPORT(0x02ceddc4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cee104, &PlayerUnbindSheikPad::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02cedd60,
            &constructActionWithPad<PlayerUnbindSheikPad, 0x101dbcf4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action

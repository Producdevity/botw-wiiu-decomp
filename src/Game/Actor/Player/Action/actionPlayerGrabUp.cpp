// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGrabUp.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerGrabUp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff1cu, 0x10490fbcu, 0x101cf784u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cf774u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cf754u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cf744u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cf734u>>(type);
}

void PlayerGrabUp::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x848);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x848, static_cast<u32>((val_1 & 0xffffbfffu)));
}

BOTW_EXPORT(0x02c92818, &PlayerGrabUp::leave_);
BOTW_EXPORT(0x02c92af4, &PlayerGrabUp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c92c34, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c920fc, &constructActionWithPad<PlayerGrabUp, 0x101cf7c0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action

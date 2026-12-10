// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerBackJumpLand.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerBackJumpLand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe58u, 0x10490eccu, 0x101c8ab8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c8aa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c8a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c8a88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c8a78u>>(type);
}

void PlayerBackJumpLand::leave_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x17a4, -1.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x179c, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x17a0, 0.0f);
}

bool PlayerBackJumpLand::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c63e84, &PlayerBackJumpLand::leave_);
BOTW_EXPORT(0x02c64304, &PlayerBackJumpLand::isChangeable);
BOTW_EXPORT(0x02c64170, &PlayerBackJumpLand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c642b0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c63a1c,
            &constructActionWithPad<PlayerBackJumpLand, 0x101c8af4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action

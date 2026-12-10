// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSideStepLand.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSideStepLand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490008u, 0x104910a8u, 0x101d7d74u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d7d64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d7d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d7d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d7d34u>>(type);
}

void PlayerSideStepLand::leave_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x17a4, -1.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x179c, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x17a0, 0.0f);
}

bool PlayerSideStepLand::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cd22a0, &PlayerSideStepLand::leave_);
BOTW_EXPORT(0x02cd2720, &PlayerSideStepLand::isChangeable);
BOTW_EXPORT(0x02cd258c, &PlayerSideStepLand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd26cc, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd1bf4,
            &constructActionWithPad<PlayerSideStepLand, 0x101d7dc0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action

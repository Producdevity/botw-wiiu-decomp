// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSpAttack.h"
#include "Game/Actor/Player/playerHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSpAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049002cu, 0x104910c8u, 0x101d8ad4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8ac4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8a84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8a74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8a64u>>(type);
}

void PlayerSpAttack::loadParams_() {
    getStaticParam(&mSwordSearchFrame_s, "SwordSearchFrame");
    getStaticParam(&mSwordSearchAngle_s, "SwordSearchAngle");
}

bool PlayerSpAttack::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

void PlayerSpAttack::leave_() {
    constexpr s32 kIsAttacking = 0xfc4;
    detail::writeField<u8>(detail::ptrOf(mActor), kIsAttacking, 0);
    player::putRemoteBombAway(mActor);
    player::endWeaponAttack(detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02cd764c, &PlayerSpAttack::isChangeable);
BOTW_EXPORT(0x02cd7180, &PlayerSpAttack::loadParams_);
BOTW_EXPORT(0x02cd74b8, &PlayerSpAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd75f8, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd63f4, &constructActionWithPad<PlayerSpAttack, 0x101d8b3cu, 0x02c6430cu, 0x4u>);
BOTW_EXPORT(0x02cd7024, &PlayerSpAttack::leave_);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutFall.h"
#include "Game/Actor/Player/playerHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerCutFall::loadParams_() {
    getStaticParam(&mParashawlInvalidTime_s, "ParashawlInvalidTime");
    getStaticParam(&mFallSpAttackHeight_s, "FallSpAttackHeight");
    getStaticParam(&mFallSpAttackRadiusMin_s, "FallSpAttackRadiusMin");
    getStaticParam(&mFallSpAttackRadiusMax_s, "FallSpAttackRadiusMax");
    getStaticParam(&mFallSpAttackRadiusAdd_s, "FallSpAttackRadiusAdd");
    getStaticParam(&mFallSpAttackRadiusAddLSword_s, "FallSpAttackRadiusAddLSword");
    getStaticParam(&mFallSpLargeAttackRadius_s, "FallSpLargeAttackRadius");
    getStaticParam(&mRumbleType_s, "RumbleType");
    getStaticParam(&mRumblePowerMin_s, "RumblePowerMin");
    getStaticParam(&mRumblePowerMax_s, "RumblePowerMax");
}

bool PlayerCutFall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe90u, 0x10490f04u, 0x101ca290u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ca280u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ca240u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ca230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ca220u>>(type);
}

bool PlayerCutFall::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

void PlayerCutFall::leave_() {
    constexpr s32 kIsAttacking = 0xfc4;
    detail::writeField<u8>(detail::ptrOf(mActor), kIsAttacking, 0);
    player::endWeaponAttack(detail::ptrOf(mActor));
    player::putRemoteBombAway(mActor);
}

BOTW_EXPORT(0x02c6e6f4, &PlayerCutFall::isChangeable);
BOTW_EXPORT(0x02c6e128, &PlayerCutFall::loadParams_);

BOTW_EXPORT(0x02c6e560, &PlayerCutFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c6e6a0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c6dfa0, &PlayerCutFall::leave_);

} // namespace uking::action

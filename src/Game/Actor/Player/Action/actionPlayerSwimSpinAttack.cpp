// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSwimSpinAttack.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSwimSpinAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490078u, 0x10491114u, 0x101dab9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dab8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dab7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dab6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dab5cu>>(type);
}

void PlayerSwimSpinAttack::loadParams_() { getStaticParam(&mEnergyDash_s, "EnergyDash"); }

bool PlayerSwimSpinAttack::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ce5938, &PlayerSwimSpinAttack::isChangeable);
BOTW_EXPORT(0x02ce54a0, &PlayerSwimSpinAttack::loadParams_);
BOTW_EXPORT(0x02ce57a4, &PlayerSwimSpinAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce58e4, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ce5004,
            &constructActionWithPad<PlayerSwimSpinAttack, 0x101dabfcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action

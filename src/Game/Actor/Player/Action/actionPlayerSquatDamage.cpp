// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSquatDamage.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSquatDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490030u, 0x104910ccu, 0x101d8c84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8c74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8c64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8c54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8c44u>>(type);
}

void PlayerSquatDamage::calc_() {
    botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
    detail::vcallAt<void>(this, 0xc, 0x104);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

bool PlayerSquatDamage::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cd7780, &PlayerSquatDamage::calc_);
BOTW_EXPORT(0x02cd7c9c, &PlayerSquatDamage::isChangeable);
BOTW_EXPORT(0x02cd7b08, &PlayerSquatDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd7c48, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd7654, &constructActionWithPad<PlayerSquatDamage, 0x101d8cb8u, 0x02c6430cu, 0x4u>);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLargeDamage.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PlayerLargeDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffa0u, 0x10491040u, 0x101d329cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d328cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d326cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d325cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d324cu>>(type);
}

bool PlayerLargeDamage::isChangeable() const { return false; }

void PlayerLargeDamage::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x1700);
    botw::abi::call<void>(0x0344a830u, res_1, val_2);
}

BOTW_EXPORT(0x02cab2b0, &PlayerLargeDamage::leave_);
BOTW_EXPORT(0x02cac5e8, &PlayerLargeDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cac728, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cac77c, &PlayerLargeDamage::isChangeable);

} // namespace uking::action

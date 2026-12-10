// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDeadWait.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerDeadWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048feb8u, 0x10490f54u, 0x101cc2bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cc2acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cc29cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cc28cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cc27cu>>(type);
}

void PlayerDeadWait::calc_() { botw::abi::tail_call<void>(0x02ddfcbcu, detail::ptrOf(mActor)); }

bool PlayerDeadWait::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c7b54c, &PlayerDeadWait::calc_);
BOTW_EXPORT(0x02c7c134, &PlayerDeadWait::isChangeable);
BOTW_EXPORT(0x02c7bfa0, &PlayerDeadWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c7c0e0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c7b410, &constructActionWithPad<PlayerDeadWait, 0x101cc4ccu, 0x02c6430cu, 0x4u>);

} // namespace uking::action

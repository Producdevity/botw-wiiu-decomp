// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHell.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerHell::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff3cu, 0x10490fdcu, 0x101d04ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d04dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d049cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d048cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d047cu>>(type);
}

void PlayerHell::loadParams_() { getDynamicParam(&mIsNoDamage_d, "IsNoDamage"); }

BOTW_EXPORT(0x02c97478, &PlayerHell::loadParams_);
BOTW_EXPORT(0x02c97a78, &PlayerHell::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c97bb8, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c96580, &constructActionWithPad<PlayerHell, 0x101d05f4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action

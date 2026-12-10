// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWakeBoardEnd.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerWakeBoardEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900acu, 0x10491150u, 0x101dc97cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dc96cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dc95cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dc94cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dc93cu>>(type);
}

void PlayerWakeBoardEnd::calc_() { botw::abi::tail_call<void>(0x030ea2ccu, this); }

BOTW_EXPORT(0x02cf3b88, &PlayerWakeBoardEnd::calc_);
BOTW_EXPORT(0x02cf3e50, &PlayerWakeBoardEnd::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf3f90, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cf3a68,
            &constructActionWithPad<PlayerWakeBoardEnd, 0x101dc9b0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action

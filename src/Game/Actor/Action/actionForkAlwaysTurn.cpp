// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysTurn.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkAlwaysTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488804u, 0x10488808u, 0x1004bfc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e58u, 0x10487e5cu, 0x1004bfb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004bfa4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004bf94u>>(type);
}

void ForkAlwaysTurn::calc_() { botw::abi::tail_call<void>(0x02227334u, this); }

BOTW_EXPORT(0x021e7098, &ForkAlwaysTurn::calc_);
BOTW_EXPORT(0x021e703c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02226e7cu>);
BOTW_EXPORT(0x021e74cc, &ForkAlwaysTurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021e6fd0, &constructActionWithPad<ForkAlwaysTurn, 0x1004bfe8u, 0x02226da4u, 0x6cu>);

} // namespace uking::action

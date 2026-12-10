// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTargetCircleWalk.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool TargetCircleWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104892e8u, 0x104892ecu, 0x100b045cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104892e0u, 0x104892e4u, 0x100b044cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b043cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b042cu>>(type);
}

void TargetCircleWalk::loadParams_() { botw::abi::tail_call<void>(0x0241ef88u, this); }

BOTW_EXPORT(0x024202d0, &TargetCircleWalk::loadParams_);
BOTW_EXPORT(0x02420380, &TargetCircleWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02420210, &constructActionWithPad<TargetCircleWalk, 0x100b047cu, 0x0241e4fcu, 0x4cu>);

} // namespace uking::action

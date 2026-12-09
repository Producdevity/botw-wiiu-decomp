// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgEmitChmFieldPos.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkASTrgEmitChmFieldPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104888dcu, 0x104888e0u, 0x1004d8d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888d4u, 0x104888d8u, 0x1004d8c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888ccu, 0x104888d0u, 0x1004d8b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004d8a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004d890u>>(type);
}

BOTW_EXPORT(0x021ed350, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022264f8u>);
BOTW_EXPORT(0x021ed5ac, &ForkASTrgEmitChmFieldPos::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021ed2e4,
            &constructActionWithPad<ForkASTrgEmitChmFieldPos, 0x1004d8f4u, 0x0222645cu, 0x4cu>);

} // namespace uking::action

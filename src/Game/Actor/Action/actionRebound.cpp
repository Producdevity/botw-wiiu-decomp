// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRebound.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Rebound::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a1c8u, 0x1048a1ccu, 0x10091774u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x10091764u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10091754u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10091744u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10091734u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10091724u>>(type);
}

BOTW_EXPORT(0x0236f028, &Rebound::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0236f1b0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x0236ee94, &constructActionWithPad<Rebound, 0x10091790u, 0x023455c0u, 0x8u>);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppear.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Appear::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875a8u, 0x104875acu, 0x1001a14cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1001a13cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1001a12cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1001a11cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001a10cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001a0fcu>>(type);
}

BOTW_EXPORT(0x020d4228, &Appear::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020d43a8, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x020d40b8, &constructActionWithPad<Appear, 0x1001a168u, 0x023455c0u, 0x8u>);

} // namespace uking::action

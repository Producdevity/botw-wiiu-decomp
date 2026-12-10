// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordGuard.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SiteBossSwordGuard::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7e8u, 0x1048a7ecu, 0x100a53bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489250u, 0x1048924cu, 0x100a53acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x100a539cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a538cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a537cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a536cu>>(type);
}

void SiteBossSwordGuard::loadParams_() { botw::abi::tail_call<void>(0x0226b3ccu, this); }

BOTW_EXPORT(0x023df960, &SiteBossSwordGuard::loadParams_);
BOTW_EXPORT(0x023dff8c, &SiteBossSwordGuard::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023df3d0,
            &constructActionWithPad<SiteBossSwordGuard, 0x100a5518u, 0x0226abccu, 0x5cu>);

} // namespace uking::action

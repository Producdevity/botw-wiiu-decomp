// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordGuardBreak.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SiteBossSwordGuardBreak::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7f0u, 0x1048a7f4u, 0x100a56b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100a56a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100a5690u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100a5680u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a5670u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a5660u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a5650u>>(type);
}

BOTW_EXPORT(0x023e0620, &SiteBossSwordGuardBreak::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023e010c,
            &constructActionWithPad<SiteBossSwordGuardBreak, 0x100a5744u, 0x02344874u, 0x14u>);

} // namespace uking::action

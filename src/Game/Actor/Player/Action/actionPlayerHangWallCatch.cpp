// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHangWallCatch.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerHangWallCatch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff38u, 0x10490fd8u, 0x101d0328u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d0318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d0308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d02f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d02e8u>>(type);
}

BOTW_EXPORT(0x02c963e4, &PlayerHangWallCatch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c96524, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c9589c,
            &constructActionWithPad<PlayerHangWallCatch, 0x101d036cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action

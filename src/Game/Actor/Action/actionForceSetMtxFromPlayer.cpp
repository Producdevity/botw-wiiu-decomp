// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceSetMtxFromPlayer.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForceSetMtxFromPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488794u, 0x10488798u, 0x1004a510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004a500u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004a4f0u>>(type);
}

BOTW_EXPORT(0x021e07b8, &constructAction<ForceSetMtxFromPlayer, 0x1004a544u>);
BOTW_EXPORT(0x021e081c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e0ccc, &ForceSetMtxFromPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

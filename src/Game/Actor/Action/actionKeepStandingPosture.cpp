// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKeepStandingPosture.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool KeepStandingPosture::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048980cu, 0x10489810u, 0x10074da8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10074d98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10074d88u>>(type);
}

BOTW_EXPORT(0x022c2d18, &constructAction<KeepStandingPosture, 0x10074dccu>);
BOTW_EXPORT(0x022c2d7c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022c2f50, &KeepStandingPosture::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

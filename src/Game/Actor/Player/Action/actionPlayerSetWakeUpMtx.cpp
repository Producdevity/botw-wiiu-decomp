// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSetWakeUpMtx.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSetWakeUpMtx::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fff8u, 0x10491098u, 0x101d72c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d72b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d72a8u>>(type);
}

BOTW_EXPORT(0x02ccbaec, &constructAction<PlayerSetWakeUpMtx, 0x101d74e8u>);
BOTW_EXPORT(0x02ccbb50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02ccc628, &PlayerSetWakeUpMtx::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

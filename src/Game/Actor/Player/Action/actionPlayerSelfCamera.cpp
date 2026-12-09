// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSelfCamera.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSelfCamera::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fff0u, 0x10491090u, 0x101d6fa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d6f90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d6f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d6f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d6f30u>>(type);
}

BOTW_EXPORT(0x02ccaf00, &PlayerSelfCamera::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ccb040, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cc9f28, &constructActionWithPad<PlayerSelfCamera, 0x101d7014u, 0x02c6430cu, 0x4u>);

} // namespace uking::action

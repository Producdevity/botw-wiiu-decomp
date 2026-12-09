// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalNavMeshMove.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnimalNavMeshMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874c0u, 0x104874c4u, 0x10017fd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104874b0u, 0x104874bcu, 0x10017fc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10017fb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10017fa8u>>(type);
}

BOTW_EXPORT(0x020c7db0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020c7ef8, &AnimalNavMeshMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020c7d4c,
            &constructActionWithPad<AnimalNavMeshMove, 0x10017ff0u, 0x032ca7ccu, 0x30u>);

} // namespace uking::action

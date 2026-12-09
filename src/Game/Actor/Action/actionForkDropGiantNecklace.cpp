// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkDropGiantNecklace.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkDropGiantNecklace::loadParams_() {
    getAITreeVariable(&mGiantNecklaceUnit_a, "GiantNecklaceUnit");
}

bool ForkDropGiantNecklace::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a28u, 0x10488a2cu, 0x10050968u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10050958u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10050948u>>(type);
}

BOTW_EXPORT(0x021fc9f4, &constructAction<ForkDropGiantNecklace, 0x100509a4u>);
BOTW_EXPORT(0x021fca60, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021fcb84, &ForkDropGiantNecklace::loadParams_);
BOTW_EXPORT(0x021fcca4, &ForkDropGiantNecklace::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

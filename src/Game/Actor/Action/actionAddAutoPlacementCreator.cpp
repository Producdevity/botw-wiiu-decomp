// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAddAutoPlacementCreator.h"

namespace uking::action {

bool AddAutoPlacementCreator::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487280u, 0x1048727cu, 0x10014e80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10014e70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10014e60u>>(type);
}

void AddAutoPlacementCreator::loadParams_() {
    getMapUnitParam(&mCount_m, "Count");
    getMapUnitParam(&mActorName_m, "ActorName");
    getMapUnitParam(&mShape_m, "Shape");
}

BOTW_EXPORT(0x020b43ec, &AddAutoPlacementCreator::loadParams_);
BOTW_EXPORT(0x020b3f9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b4574, &AddAutoPlacementCreator::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

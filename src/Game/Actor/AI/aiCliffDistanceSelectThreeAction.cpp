// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCliffDistanceSelectThreeAction.h"

namespace uking::ai {

bool CliffDistanceSelectThreeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b89cu, 0x1048b898u, 0x100dc534u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dc524u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dc514u>>(type);
}

bool CliffDistanceSelectThreeAction::init_(sead::Heap* heap) { return true; }

void CliffDistanceSelectThreeAction::leave_() {}

void CliffDistanceSelectThreeAction::loadParams_() {
    getStaticParam(&mCheckDist_s, "CheckDist");
    getStaticParam(&mNearCliffDist_s, "NearCliffDist");
}

BOTW_EXPORT(0x0254bca4, &CliffDistanceSelectThreeAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0254b918, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0254b96c, &CliffDistanceSelectThreeAction::init_);
BOTW_EXPORT(0x0254bb5c, &CliffDistanceSelectThreeAction::leave_);
BOTW_EXPORT(0x0254bb60, &CliffDistanceSelectThreeAction::loadParams_);

} // namespace uking::ai

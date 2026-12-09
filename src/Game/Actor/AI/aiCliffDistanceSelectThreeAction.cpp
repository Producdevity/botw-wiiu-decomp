// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCliffDistanceSelectThreeAction.h"
#include "Game/Actor/AI/aiSkeleton.h"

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

bool CliffDistanceSelectThreeAction::isFinished() const {
    return forwardOrFlagBool<0x01u, 0x2cu>(this);
}

bool CliffDistanceSelectThreeAction::isFailed() const {
    return forwardOrFlagBool<0x02u, 0x24u>(this);
}

BOTW_EXPORT(0x0254bca4, &CliffDistanceSelectThreeAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0254b918, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0254b96c, &CliffDistanceSelectThreeAction::init_);
BOTW_EXPORT(0x0254bb5c, &CliffDistanceSelectThreeAction::leave_);
BOTW_EXPORT(0x0254bb60, &CliffDistanceSelectThreeAction::loadParams_);

BOTW_EXPORT(0x0254b8a8, (&constructAiZero<CliffDistanceSelectThreeAction, kAiCtor, 0x100dc5a4u>));
BOTW_EXPORT(0x0254bd60, &CliffDistanceSelectThreeAction::isFinished);
BOTW_EXPORT(0x0254bdc4, &CliffDistanceSelectThreeAction::isFailed);

} // namespace uking::ai

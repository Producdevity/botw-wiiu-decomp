// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSetTargetPosForFlyThroughMove.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SetTargetPosForFlyThroughMove::loadParams_() {
    getStaticParam(&mTargetPosFixDist_s, "TargetPosFixDist");
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SetTargetPosForFlyThroughMove::init_(sead::Heap* heap) { return true; }

void SetTargetPosForFlyThroughMove::leave_() {}

bool SetTargetPosForFlyThroughMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da14u, 0x1048da10u, 0x1015204cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015203cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015202cu>>(type);
}

bool SetTargetPosForFlyThroughMove::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool SetTargetPosForFlyThroughMove::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0289bd40, &SetTargetPosForFlyThroughMove::loadParams_);

BOTW_EXPORT(0x0289b548, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0289b59c, &SetTargetPosForFlyThroughMove::init_);
BOTW_EXPORT(0x0289bd3c, &SetTargetPosForFlyThroughMove::leave_);
BOTW_EXPORT(0x0289c448, &SetTargetPosForFlyThroughMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0289c504, &SetTargetPosForFlyThroughMove::isFinished);
BOTW_EXPORT(0x0289c540, &SetTargetPosForFlyThroughMove::isFailed);

} // namespace uking::ai

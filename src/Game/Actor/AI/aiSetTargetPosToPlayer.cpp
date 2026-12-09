// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSetTargetPosToPlayer.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SetTargetPosToPlayer::loadParams_() {
    getStaticParam(&mUpdateTargetInterval_s, "UpdateTargetInterval");
    getStaticParam(&mMaxUpdateNum_s, "MaxUpdateNum");
    getStaticParam(&mAddLength_s, "AddLength");
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getStaticParam(&mRandRange_s, "RandRange");
    getStaticParam(&mRandRate_s, "RandRate");
}

bool SetTargetPosToPlayer::init_(sead::Heap* heap) { return true; }

void SetTargetPosToPlayer::leave_() {}

bool SetTargetPosToPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da1cu, 0x1048da18u, 0x10152220u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10152210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10152200u>>(type);
}

bool SetTargetPosToPlayer::isFailed() const { return forwardChildBool<0x24u>(this); }

bool SetTargetPosToPlayer::isFinished() const { return forwardChildBool<0x2cu>(this); }

BOTW_EXPORT(0x0289cd40, &SetTargetPosToPlayer::loadParams_);

BOTW_EXPORT(0x0289c644, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0289c698, &SetTargetPosToPlayer::init_);
BOTW_EXPORT(0x0289cd3c, &SetTargetPosToPlayer::leave_);
BOTW_EXPORT(0x0289d1c4, &SetTargetPosToPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0289d280, &SetTargetPosToPlayer::isFailed);
BOTW_EXPORT(0x0289d2bc, &SetTargetPosToPlayer::isFinished);

} // namespace uking::ai

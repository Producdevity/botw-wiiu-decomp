// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMoveToTargetCollisionFeedback.h"

namespace uking::ai {

bool MoveToTargetCollisionFeedback::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cd0cu, 0x1048cd08u, 0x1012af24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012af14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012af04u>>(type);
}

bool MoveToTargetCollisionFeedback::init_(sead::Heap* heap) { return true; }

void MoveToTargetCollisionFeedback::leave_() {}

void MoveToTargetCollisionFeedback::loadParams_() {
    getStaticParam(&mCooldownFramesTargetAdjust_s, "CooldownFramesTargetAdjust");
    getStaticParam(&mFramesUntilRetryOriginalPos_s, "FramesUntilRetryOriginalPos");
    getStaticParam(&mIdealDepthMin_s, "IdealDepthMin");
    getStaticParam(&mIdealDepthMax_s, "IdealDepthMax");
    getStaticParam(&mIgnoreYComponentThreshold_s, "IgnoreYComponentThreshold");
    getStaticParam(&mUseMoveAwayFromPos_s, "UseMoveAwayFromPos");
    getStaticParam(&mRetryOriginalPos_s, "RetryOriginalPos");
    getStaticParam(&mIsAdjustDepthOnCollision_s, "IsAdjustDepthOnCollision");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveAwayFromPos_d, "MoveAwayFromPos");
}

BOTW_EXPORT(0x0277d248, &MoveToTargetCollisionFeedback::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0277c1e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0277c238, &MoveToTargetCollisionFeedback::init_);
BOTW_EXPORT(0x0277cb30, &MoveToTargetCollisionFeedback::leave_);
BOTW_EXPORT(0x0277cb34, &MoveToTargetCollisionFeedback::loadParams_);

} // namespace uking::ai

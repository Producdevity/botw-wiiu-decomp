// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNavMoveTarget.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void NavMoveTarget::loadParams_() {
    getStaticParam(&mVibrateCheckTime_s, "VibrateCheckTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mReachTargetArea_s, "ReachTargetArea");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTooFarDist_s, "TooFarDist");
    getStaticParam(&mUseCharacterRadius_s, "UseCharacterRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mRefPosVibrateCheckerForAI_a, "RefPosVibrateCheckerForAI");
    getAITreeVariable(&mRefVelRotVibrateCheckerforAI_a, "RefVelRotVibrateCheckerforAI");
    getStaticParam(&mIsLastLineReachCheck_s, "IsLastLineReachCheck");
    getStaticParam(&mRotVibrateCheckTime_s, "RotVibrateCheckTime");
}

bool NavMoveTarget::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool NavMoveTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b82cu, 0x1048b828u, 0x1012b95cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012b94cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012b93cu>>(type);
}

BOTW_EXPORT(0x02780ac4, &NavMoveTarget::loadParams_);

BOTW_EXPORT(0x02780a88, &NavMoveTarget::isChangeable);
BOTW_EXPORT(0x02784014, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027842ec, &NavMoveTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

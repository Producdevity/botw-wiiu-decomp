// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionJumpMainRigidBody.h"

namespace uking::action {

bool JumpMainRigidBody::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104897e8u, 0x104897e4u, 0x10073ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10073ed4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10073ec4u>>(type);
}

void JumpMainRigidBody::loadParams_() {
    getStaticParam(&mPower_s, "Power");
    getStaticParam(&mVibrateStopCheck_s, "VibrateStopCheck");
    getStaticParam(&mVibrateCheckFrame_s, "VibrateCheckFrame");
    getStaticParam(&mVibrateMemoryStep_s, "VibrateMemoryStep");
    getStaticParam(&mIsRotJumpDir_s, "IsRotJumpDir");
    getStaticParam(&mPostBoundReactionKeys_s, "PostBoundReactionKeys");
    getStaticParam(&mJumpDir_s, "JumpDir");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mRefPosVibrateChecker_a, "RefPosVibrateChecker");
}

BOTW_EXPORT(0x022bdf94, &JumpMainRigidBody::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022bd6b0, &JumpMainRigidBody::loadParams_);

} // namespace uking::action

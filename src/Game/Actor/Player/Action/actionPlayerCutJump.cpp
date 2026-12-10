// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutJump.h"

namespace uking::action {

void PlayerCutJump::loadParams_() {
    getStaticParam(&mAttackRatioNSword_s, "AttackRatioNSword");
    getStaticParam(&mAttackRatioLSword_s, "AttackRatioLSword");
    getStaticParam(&mAttackRatioSpear_s, "AttackRatioSpear");
    getStaticParam(&mCutJumpSpeedF_s, "CutJumpSpeedF");
    getStaticParam(&mCutJumpHeight_s, "CutJumpHeight");
    getStaticParam(&mCutJumpShortSpeedF_s, "CutJumpShortSpeedF");
    getStaticParam(&mCutJumpShortHeight_s, "CutJumpShortHeight");
    getStaticParam(&mCutJumpSpeedFLSword_s, "CutJumpSpeedFLSword");
    getStaticParam(&mAimDistOffset_s, "AimDistOffset");
    getStaticParam(&mSwingFrameBeforeGround_s, "SwingFrameBeforeGround");
    getStaticParam(&mFallSpAttackHeight_s, "FallSpAttackHeight");
    getStaticParam(&mFallSpAttackRadiusMin_s, "FallSpAttackRadiusMin");
    getStaticParam(&mFallSpAttackRadiusMax_s, "FallSpAttackRadiusMax");
    getStaticParam(&mFallSpAttackRadiusAdd_s, "FallSpAttackRadiusAdd");
    getStaticParam(&mFallSpAttackRadiusAddLSword_s, "FallSpAttackRadiusAddLSword");
    getStaticParam(&mFallSpAttackCheckUnderDist_s, "FallSpAttackCheckUnderDist");
    getStaticParam(&mFallSpLargeAttackRadius_s, "FallSpLargeAttackRadius");
    getStaticParam(&mRumbleType_s, "RumbleType");
    getStaticParam(&mRumblePowerMin_s, "RumblePowerMin");
    getStaticParam(&mRumblePowerMax_s, "RumblePowerMax");
    getStaticParam(&mParashawlInvalidTime_s, "ParashawlInvalidTime");
}

bool PlayerCutJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe9cu, 0x10490f10u, 0x101ca9e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ca9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ca998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ca988u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ca978u>>(type);
}

void PlayerCutJump::calc_() { botw::abi::tail_call<void>(0x037b84ecu, this); }

BOTW_EXPORT(0x02d032ec, &PlayerCutJump::calc_);
BOTW_EXPORT(0x02c716c0, &PlayerCutJump::loadParams_);

BOTW_EXPORT(0x02c71c88, &PlayerCutJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c71dc8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

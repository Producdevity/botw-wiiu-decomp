// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutJump.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct CutJumpAiView {
    BOTW_PAD(0x00, 0x14);
    be<u16> mChildIdx{};
};
BOTW_CHECK_OFFSET(CutJumpAiView, mChildIdx, 0x14);

} // namespace

void PlayerCutJump::enter_(ksys::act::ai::InlineParamPack* params) {
    if (botw::abi::call<u32>(0x037b7cacu, this, params) != 0) {
        const auto* view = reinterpret_cast<const CutJumpAiView*>(this);
        botw::abi::call<void>(0x037b7e9cu, this,
                              static_cast<u32>(static_cast<u16>(view->mChildIdx)), 0u);
        return;
    }
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x614) != 0) {
        botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x101ded30u), 0u);
        return;
    }
    botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x101ded40u), 0u);
}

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

BOTW_EXPORT(0x02d03244, &PlayerCutJump::enter_);
BOTW_EXPORT(0x02d032ec, &PlayerCutJump::calc_);
BOTW_EXPORT(0x02c716c0, &PlayerCutJump::loadParams_);

BOTW_EXPORT(0x02c71c88, &PlayerCutJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c71dc8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWallSlip.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct WallSlipPlayerView {
    BOTW_PAD(0x00, 0x8dc);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x04);
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x12ec - 0x8e8);
    be<u32> mFacingAngle{};
    BOTW_PAD(0x12f0, 0x1694 - 0x12f0);
    be<u32> mTargetAngle{};
    BOTW_PAD(0x1698, 0x16b0 - 0x1698);
    be<u32> mWallAngle{};
    BOTW_PAD(0x16b4, 0x1ae4 - 0x16b4);
    be<f32> mSpeed1{};
    be<f32> mSpeed2{};
};
BOTW_CHECK_OFFSET(WallSlipPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(WallSlipPlayerView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(WallSlipPlayerView, mFacingAngle, 0x12ec);
BOTW_CHECK_OFFSET(WallSlipPlayerView, mTargetAngle, 0x1694);
BOTW_CHECK_OFFSET(WallSlipPlayerView, mWallAngle, 0x16b0);
BOTW_CHECK_OFFSET(WallSlipPlayerView, mSpeed1, 0x1ae4);
BOTW_CHECK_OFFSET(WallSlipPlayerView, mSpeed2, 0x1ae8);

} // namespace

void PlayerWallSlip::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<WallSlipPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 2u;
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x00200000u;
    const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
    player->mFacingAngle = (static_cast<u32>(player->mWallAngle) + 0x80000000u) & mask;
    botw::abi::call<void>(0x02d4ad40u, player, detail::globalPtr(0x101dd1d8u), 1u, -1.0f);
    player->mTargetAngle = static_cast<u32>(player->mFacingAngle);
    const f32 half_speed = static_cast<f32>(player->mSpeed1) * 0.5f;
    player->mSpeed1 = half_speed;
    player->mSpeed2 = half_speed;
    if (void* obj = botw::abi::call<void*>(0x037966a8u, player); obj != nullptr) {
        botw::abi::call<void>(0x0344a3e8u, obj, 1u);
        const f32 scale = botw::abi::call<f32>(0x02d5fe98u, player);
        botw::abi::call<void>(0x0344e840u, obj, static_cast<f32>(*mJumpHeight_s) * scale);
    }
    botw::abi::call<void>(0x02d97c40u, player, 0u, 0u);
}

bool PlayerWallSlip::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900c0u, 0x10491164u, 0x101dd1c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dd1b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dd1a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dd190u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dd180u>>(type);
}

void PlayerWallSlip::loadParams_() { getStaticParam(&mJumpHeight_s, "JumpHeight"); }

bool PlayerWallSlip::isFinished() const {
    u32 res_1 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
    if (res_1 != 0) {
        return true;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    u32 res_3 = botw::abi::call<u32>(0x0370e3bcu, val_2, 0x0u, 0x0u);
    if (res_3 == 0) {
        return false;
    }
    return true;
}

bool PlayerWallSlip::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cf75e0, &PlayerWallSlip::isFinished);
BOTW_EXPORT(0x02cf7650, &PlayerWallSlip::enter_);
BOTW_EXPORT(0x02cf7e24, &PlayerWallSlip::isChangeable);
BOTW_EXPORT(0x02cf7998, &PlayerWallSlip::loadParams_);
BOTW_EXPORT(0x02cf7c90, &PlayerWallSlip::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf7dd0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cf7574, &constructActionWithPad<PlayerWallSlip, 0x101dd1fcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action

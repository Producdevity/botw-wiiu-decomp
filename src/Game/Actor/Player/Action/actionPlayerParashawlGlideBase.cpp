// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerParashawlGlideBase.h"
#include <cmath>
#include "Game/Actor/Action/actionMath.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct GlidingPlayer {
    BOTW_PAD(0x000, 0x25c);
    sead::Vector3f mVelocity;
    BOTW_PAD(0x268, 0x674);
    be<u32> mStateFlags;
    BOTW_PAD(0x8e0, 0x04);
    be<u32> mActionFlags;
    BOTW_PAD(0x8e8, 0x9d4);
    be<f32> mGlideRotX;
    be<f32> mGlideRotZ;
    BOTW_PAD(0x12c4, 0x10);
    be<f32> mGlideDirX;
    BOTW_PAD(0x12d8, 0x04);
    be<f32> mGlideDirZ;
    BOTW_PAD(0x12e0, 0x804);
    be<f32> mGlideSpeed;
    BOTW_PAD(0x1ae8, 0x08);
    be<f32> mGlideSpeedMax;
};
BOTW_CHECK_OFFSET(GlidingPlayer, mVelocity, 0x25c);
BOTW_CHECK_OFFSET(GlidingPlayer, mStateFlags, 0x8dc);
BOTW_CHECK_OFFSET(GlidingPlayer, mActionFlags, 0x8e4);
BOTW_CHECK_OFFSET(GlidingPlayer, mGlideRotX, 0x12bc);
BOTW_CHECK_OFFSET(GlidingPlayer, mGlideDirX, 0x12d4);
BOTW_CHECK_OFFSET(GlidingPlayer, mGlideDirZ, 0x12dc);
BOTW_CHECK_OFFSET(GlidingPlayer, mGlideSpeed, 0x1ae4);
BOTW_CHECK_OFFSET(GlidingPlayer, mGlideSpeedMax, 0x1af0);

} // namespace

void PlayerParashawlGlideBase::loadParams_() {
    getStaticParam(&mGlideSpeedMax_s, "GlideSpeedMax");
    getStaticParam(&mLv2GlideSpeedMax_s, "Lv2GlideSpeedMax");
    getStaticParam(&mGlideBodyFrontX_s, "GlideBodyFrontX");
    getStaticParam(&mGlideBodyBackX_s, "GlideBodyBackX");
    getStaticParam(&mGlideBodySideZ_s, "GlideBodySideZ");
    getStaticParam(&mGlideRotMax_s, "GlideRotMax");
    getStaticParam(&mGlideRotMin_s, "GlideRotMin");
    getStaticParam(&mGlideRotRate_s, "GlideRotRate");
    getStaticParam(&mWindScale_s, "WindScale");
    getStaticParam(&mOverSpeedDec_s, "OverSpeedDec");
    getStaticParam(&mGlideRotSpeed_s, "GlideRotSpeed");
    getStaticParam(&mGlideNoSideAngle_s, "GlideNoSideAngle");
}

bool PlayerParashawlGlideBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff70u, 0x10491010u, 0x101d5038u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d5028u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d5018u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d5008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d4ff8u>>(type);
}

bool PlayerParashawlGlideBase::isChangeable() const { return true; }

bool PlayerParashawlGlideBase::isFinished() const {
    return botw::abi::tail_call<bool>(0x02d82148u, detail::ptrOf(mActor));
}

void PlayerParashawlGlideBase::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr s32 kGetChemical = 0x30c;
    constexpr s32 kWindScale = 0x114;
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = static_cast<GlidingPlayer*>(static_cast<void*>(detail::ptrOf(mActor)));
    player->mStateFlags = player->mStateFlags | 0x8000u;
    player->mActionFlags = player->mActionFlags | 0x02000000u;
    player->mStateFlags = player->mStateFlags | 2u;
    auto* chemical = detail::vcallAt<void*>(player, 0xe8, kGetChemical);
    detail::writeField<f32>(chemical, kWindScale, static_cast<f32>(*mWindScale_s));

    f32 x = player->mVelocity.x;
    f32 z = player->mVelocity.z;
    const f32 sq_speed = std::fma(x, x, z * z);
    if (sq_speed > 0.0f) {
        const f32 inv_speed = detail::invSqrt(sq_speed);
        x *= inv_speed;
        z *= inv_speed;
    }
    player->mGlideDirX = player->mGlideSpeed * x;
    player->mGlideDirZ = player->mGlideSpeed * z;
    player->mGlideRotX = 0.0f;
    player->mGlideRotZ = 0.0f;
    player->mGlideSpeedMax = static_cast<f32>(*mLv2GlideSpeedMax_s);
}

BOTW_EXPORT(0x02cb7aa4, &PlayerParashawlGlideBase::isFinished);
BOTW_EXPORT(0x02cb8a48, &PlayerParashawlGlideBase::loadParams_);

BOTW_EXPORT(0x02cb8eb4, &PlayerParashawlGlideBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cb8ff4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cb9048, &PlayerParashawlGlideBase::isChangeable);
BOTW_EXPORT(0x02cb7aac, &PlayerParashawlGlideBase::enter_);

} // namespace uking::action

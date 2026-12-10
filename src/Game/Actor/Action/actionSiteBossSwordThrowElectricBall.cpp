// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordThrowElectricBall.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ActorMtxPosView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX;
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY;
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ;
};
BOTW_CHECK_OFFSET(ActorMtxPosView, mPosX, 0x204);
BOTW_CHECK_OFFSET(ActorMtxPosView, mPosY, 0x214);
BOTW_CHECK_OFFSET(ActorMtxPosView, mPosZ, 0x224);

} // namespace

bool SiteBossSwordThrowElectricBall::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x023e60f8u, this, heap))
        return false;
    botw::abi::call<void>(0x030b0e10u, mEffectName1, detail::globalPtr(0x100a5fd8u));
    botw::abi::call<void>(0x030b0e10u, mEffectName2, detail::globalPtr(0x100a5fe8u));
    botw::abi::call<void>(0x030b0e10u, mEffectName3, detail::globalPtr(0x100a5ff8u));
    return true;
}

void SiteBossSwordThrowElectricBall::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x023e6100u, this, params);
    const auto* actor = reinterpret_cast<const ActorMtxPosView*>(detail::ptrOf(mActor));
    const f32 ax = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosX)));
    mTargetPos.x = ax;
    const f32 ay = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosY)));
    const auto* offset = detail::ptrOf(mMoveOffset_s);
    mTargetPos.y = ay;
    const f32 az = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosZ)));
    mTargetPos.z = az;

    mTargetPos.x = static_cast<f32>(mTargetPos.x) + static_cast<f32>(offset->x);
    mTargetPos.y = static_cast<f32>(mTargetPos.y) + static_cast<f32>(offset->y);
    mTargetPos.z = az + static_cast<f32>(offset->z);

    const f32 y_scale = detail::readGlobal<f32>(0x100a6008u);
    const sead::Vector3f base_pos = *detail::ptrOf(mBaseTargetPos);
    const f32 max_y = std::fmaf(static_cast<f32>(offset->y), y_scale, static_cast<f32>(base_pos.y));
    if (static_cast<f32>(mTargetPos.y) > max_y)
        mTargetPos.y = max_y;

    mTimer = detail::readGlobal<f32>(0x100a5fd4u);
    botw::abi::call<void>(0x02b7f8a0u, mSubHelper, detail::ptrOf(mActor));
}

bool SiteBossSwordThrowElectricBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a81cu, 0x1048a818u, 0x100a5f1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a814u, 0x1048a810u, 0x100a5f0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a5efcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a5eecu>>(type);
}

void SiteBossSwordThrowElectricBall::loadParams_() {
    botw::abi::call<void>(0x023e6234u, this);
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mMoveOffset_s, "MoveOffset");
}

bool SiteBossSwordThrowElectricBall::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this);
}

BOTW_EXPORT(0x023e4920, &SiteBossSwordThrowElectricBall::init_);
BOTW_EXPORT(0x023e49ac, &SiteBossSwordThrowElectricBall::enter_);
BOTW_EXPORT(0x023e5458, &SiteBossSwordThrowElectricBall::isFinished);
BOTW_EXPORT(0x023e4fe4, &SiteBossSwordThrowElectricBall::loadParams_);
BOTW_EXPORT(0x023e546c, &SiteBossSwordThrowElectricBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

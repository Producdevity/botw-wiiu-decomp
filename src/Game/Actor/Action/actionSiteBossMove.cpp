// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct SiteBossMoveActorView {
    BOTW_PAD(0x00, 0x25c);
    sead::Vector3f mVel;
};
BOTW_CHECK_OFFSET(SiteBossMoveActorView, mVel, 0x25c);

} // namespace

void SiteBossMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor)) == 0) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    detail::vcallAt<void>(&mASName_s, 0x04, 0x1c);
    botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), 1u, 0u, 0u,
                          detail::readGlobal<f32>(0x100a2dd4u));

    auto* actor = reinterpret_cast<SiteBossMoveActorView*>(detail::ptrOf(mActor));
    mPrevVel.x = static_cast<f32>(actor->mVel.x);
    mPrevVel.y = static_cast<f32>(actor->mVel.y);
    mPrevVel.z = static_cast<f32>(actor->mVel.z);
    mSpeedVal = botw::abi::call<f32>(0x03c6fcf0u, &actor->mVel);
    botw::abi::call<void>(0x02b7f998u, mSub50, detail::ptrOf(mActor), 1u);

    auto* dst = detail::ptrOf(mMoveDstPos_d);
    mMoveDst.x = static_cast<f32>(dst->x);
    mMoveDst.y = static_cast<f32>(dst->y);
    mMoveDst.z = static_cast<f32>(dst->z);
    mFlags.set(Flag_Changeable);
    mElapsed = detail::readGlobal<f32>(0x100a2dd0u);
}

void SiteBossMove::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mUpdownSpeed_s, "UpdownSpeed");
    getStaticParam(&mAmplitude_s, "Amplitude");
    getStaticParam(&mRotateRate_s, "RotateRate");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveDstPos_d, "MoveDstPos");
}

bool SiteBossMove::init_(sead::Heap* heap) { return true; }

void SiteBossMove::leave_() {}

bool SiteBossMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a758u, 0x1048a754u, 0x100a2dc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a2db0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a2da0u>>(type);
}

BOTW_EXPORT(0x023cffe0, &SiteBossMove::loadParams_);

BOTW_EXPORT(0x023cf2a4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023cf2f8, &SiteBossMove::init_);
BOTW_EXPORT(0x023cf300, &SiteBossMove::enter_);
BOTW_EXPORT(0x023cffdc, &SiteBossMove::leave_);
BOTW_EXPORT(0x023d07bc, &SiteBossMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

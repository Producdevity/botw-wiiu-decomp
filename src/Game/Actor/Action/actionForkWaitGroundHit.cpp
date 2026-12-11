// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkWaitGroundHit.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct WaterCtrlView {
    BOTW_PAD(0x00, 0xe6);
    be<u16> mFlagsE6;
    BOTW_PAD(0xe8, 0xe4);
    be<f32> mWaterDepth;
};
BOTW_CHECK_OFFSET(WaterCtrlView, mFlagsE6, 0xe6);
BOTW_CHECK_OFFSET(WaterCtrlView, mWaterDepth, 0x1cc);

struct GroundHitActorView {
    BOTW_PAD(0x00, 0x214);
    be<f32> mPosY;
    BOTW_PAD(0x218, 0x21f);
    be<u8> mIsInWater;
    BOTW_PAD(0x438, 0x3c);
    be<f32> mWaterSurfaceY;
};
BOTW_CHECK_OFFSET(GroundHitActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(GroundHitActorView, mIsInWater, 0x437);
BOTW_CHECK_OFFSET(GroundHitActorView, mWaterSurfaceY, 0x474);

} // namespace

void ForkWaitGroundHit::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
}

bool ForkWaitGroundHit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e74u, 0x10488e78u, 0x1005b720u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005b710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005b700u>>(type);
}

void ForkWaitGroundHit::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsChangeable_s), 0x0);
    if (val_1 == 0) {
        return;
    }
    mFlags.set(Flag_Changeable);
}

bool ForkWaitGroundHit::isFinished() {
    auto* actor = reinterpret_cast<GroundHitActorView*>(detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02c1b6c0u, actor, 0u) != 0)
        return true;

    const f32 in_water_depth = static_cast<f32>(*detail::ptrOf(mInWaterDepth_s));
    if (in_water_depth < 0.0f)
        return false;

    if (botw::abi::call<WaterCtrlView*>(0x037966a8u, actor) != nullptr) {
        auto* ctrl = botw::abi::call<WaterCtrlView*>(0x037966a8u, actor);
        if ((static_cast<u16>(ctrl->mFlagsE6) & 4u) != 0) {
            auto* ctrl2 = botw::abi::call<WaterCtrlView*>(0x037966a8u, actor);
            return !(static_cast<f32>(ctrl2->mWaterDepth) <
                     static_cast<f32>(*detail::ptrOf(mInWaterDepth_s)));
        }
    }

    if (static_cast<u8>(actor->mIsInWater) != 0) {
        const f32 submerge =
            static_cast<f32>(actor->mWaterSurfaceY) - static_cast<f32>(actor->mPosY);
        return !(submerge < static_cast<f32>(*detail::ptrOf(mInWaterDepth_s)));
    }
    return false;
}

BOTW_EXPORT(0x02228270, &ForkWaitGroundHit::enter_);
BOTW_EXPORT(0x0222830c, &ForkWaitGroundHit::isFinished);
BOTW_EXPORT(0x022281a4, &constructAction<ForkWaitGroundHit, 0x1005b75cu>);
BOTW_EXPORT(0x02228214, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02228298, &ForkWaitGroundHit::loadParams_);
BOTW_EXPORT(0x02228508, &ForkWaitGroundHit::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

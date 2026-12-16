// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseFollowBase.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct HorseFollowLinkView {
    gptr<void> mHandle{};
    be<s32> mId{};
    be<u8> mFlag8{};
};
BOTW_CHECK_OFFSET(HorseFollowLinkView, mHandle, 0x00);
BOTW_CHECK_OFFSET(HorseFollowLinkView, mId, 0x04);
BOTW_CHECK_OFFSET(HorseFollowLinkView, mFlag8, 0x08);

struct HorseFollowActorHolder {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    be<u32> mPtr4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(HorseFollowActorHolder, 0x0c);

struct HorseNavCtrlView {
    BOTW_PAD(0x00, 0x198);
    u8 mLock[0x3c]{};
    be<u32> mFlags{};
    BOTW_PAD(0x1d8, 0x260 - 0x1d8);
    be<f32> mRadius{};
};
BOTW_CHECK_OFFSET(HorseNavCtrlView, mLock, 0x198);
BOTW_CHECK_OFFSET(HorseNavCtrlView, mFlags, 0x1d4);
BOTW_CHECK_OFFSET(HorseNavCtrlView, mRadius, 0x260);

} // namespace

void HorseFollowBase::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mNavState = -1;
    const f32 zero = detail::readGlobal<f32>(0x1006c268u);
    mFlags.set(Flag_Changeable);
    mSavedRadius = zero;
    auto* nav = detail::vcallAt<HorseNavCtrlView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (nav) {
        if (!detail::readBool(*detail::ptrOf(mIsAvoidNavMeshActor_s))) {
            botw::GuestLocal<HorseFollowActorHolder> holder;
            holder->mFlag0 = 0;
            holder->mPtr4 = 0;
            holder->mFlag8 = 0;
            const auto* link = detail::vcallAt<const HorseFollowLinkView*>(this, 0x0c, 0x10c);
            if (static_cast<s32>(link->mId) != -1) {
                auto* lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link->mHandle));
                auto* leader = botw::abi::call<ksys::act::Actor*>(
                    0x0378d8dcu, detail::ptrOf(link->mHandle), static_cast<s32>(link->mId),
                    static_cast<u8>(link->mFlag8));
                void* cast_leader = nullptr;
                if (leader) {
                    cast_leader =
                        dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x1006c248u>(leader);
                }
                botw::abi::call<void>(0x031f9dc0u, holder.ptr(), cast_leader);
                if (lock)
                    botw::abi::call<void>(0x030bb69cu, lock);
            } else {
                botw::abi::call<void>(0x031f9dc0u, holder.ptr(), nullptr);
            }
            if (auto* target = botw::abi::call<void*>(0x030e16fcu, holder.ptr())) {
                mNavState = botw::abi::call<s32>(0x0347145cu, nav, target);
            }
            botw::abi::call<void>(0x031f9d70u, holder.ptr(), 2u);
        }

        const f32 one = detail::readGlobal<f32>(0x1006c26cu);
        const f32 scale = static_cast<f32>(*detail::ptrOf(mNavMeshCharacterRadiusScale_s));
        if (scale != one) {
            const f32 cur_r = static_cast<f32>(nav->mRadius);
            mSavedRadius = cur_r;
            const f32 scaled =
                cur_r * static_cast<f32>(*detail::ptrOf(mNavMeshCharacterRadiusScale_s));
            if (scaled == scaled && !(detail::readGlobal<f32>(0x1006c270u) < std::fabs(scaled)) &&
                static_cast<f32>(nav->mRadius) != scaled) {
                botw::abi::call<void>(0x030bb668u, nav->mLock);
                nav->mRadius = scaled;
                nav->mFlags = static_cast<u32>(nav->mFlags) | 0x10u;
                botw::abi::call<void>(0x030bb69cu, nav->mLock);
            }
        }
    }
    mElapsedTime = zero;
    mFlag64 = 0;
}

void HorseFollowBase::leave_() {
    auto* nav = detail::vcallAt<HorseNavCtrlView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (!nav)
        return;
    if (static_cast<s32>(mNavState) >= 0) {
        botw::abi::call<void>(0x034715b4u, nav);
    }
    const f32 radius = static_cast<f32>(static_cast<f64>(static_cast<f32>(mSavedRadius)));
    if (radius != 0.0f && radius == radius && !(3.4028234663852886e+38f < std::fabs(radius)) &&
        static_cast<f32>(nav->mRadius) != radius) {
        botw::abi::call<void>(0x030bb668u, nav->mLock);
        nav->mRadius = radius;
        nav->mFlags = static_cast<u32>(nav->mFlags) | 0x10u;
        botw::abi::call<void>(0x030bb69cu, nav->mLock);
    }
    botw::abi::call<void>(0x034679dcu, nav);
}

void HorseFollowBase::loadParams_() {
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mWaitDistanceToLeader_s, "WaitDistanceToLeader");
    getStaticParam(&mGear1DistanceToLeader_s, "Gear1DistanceToLeader");
    getStaticParam(&mGear2DistanceToLeader_s, "Gear2DistanceToLeader");
    getStaticParam(&mGear3DistanceToLeader_s, "Gear3DistanceToLeader");
    getStaticParam(&mDistanceFactorAtGearDown_s, "DistanceFactorAtGearDown");
    getStaticParam(&mWaitDistanceIncreaseDistance_s, "WaitDistanceIncreaseDistance");
    getStaticParam(&mWaitDistanceIncreasePerFrame_s, "WaitDistanceIncreasePerFrame");
    getStaticParam(&mAutoStopAndTurnDistance_s, "AutoStopAndTurnDistance");
    getStaticParam(&mDesiredDirAngleDeltaSecMax_s, "DesiredDirAngleDeltaSecMax");
    getStaticParam(&mNavMeshCharacterRadiusScale_s, "NavMeshCharacterRadiusScale");
    getStaticParam(&mCanUseHorseGearInput_s, "CanUseHorseGearInput");
    getStaticParam(&mIsAutoGearDownEnabled_s, "IsAutoGearDownEnabled");
    getStaticParam(&mIsEndAtAutoStop_s, "IsEndAtAutoStop");
    getStaticParam(&mUseMinRadius_s, "UseMinRadius");
    getStaticParam(&mIsAvoidNavMeshActor_s, "IsAvoidNavMeshActor");
    getStaticParam(&mIsTargetPosEqualToLeaderPos_s, "IsTargetPosEqualToLeaderPos");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool HorseFollowBase::init_(sead::Heap* heap) { return true; }

bool HorseFollowBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487478u, 0x1048747cu, 0x1006c258u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006c238u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006c228u>>(type);
}

BOTW_EXPORT(0x022831f8, &HorseFollowBase::leave_);
BOTW_EXPORT(0x022832e8, &HorseFollowBase::loadParams_);

BOTW_EXPORT(0x02281e58, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02281eac, &HorseFollowBase::init_);
BOTW_EXPORT(0x02281eb4, &HorseFollowBase::enter_);
BOTW_EXPORT(0x02283934, &HorseFollowBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseRandomMoveAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct HorseRandomNavView {
    BOTW_PAD(0x00, 0xd0);
    sead::Vector3f mPosD0{};
};
BOTW_CHECK_OFFSET(HorseRandomNavView, mPosD0, 0xd0);

struct HorseRandomBodyView {
    BOTW_PAD(0x000, 0x15c);
    sead::Vector3f mVec15c{};
    sead::Vector3f mVec168{};
    BOTW_PAD(0x174, 0x23);
    be<u8> mFlag197{};
    u8 mMutex198[0x3c]{};
    be<u32> mFlags1d4{};
    BOTW_PAD(0x1d8, 0x18);
    sead::Vector3f mVec1f0{};
    BOTW_PAD(0x1fc, 0x4c);
    be<u8> mFlag248{};
    BOTW_PAD(0x249, 0x37);
    be<f32> mFloat280{};
};
BOTW_CHECK_OFFSET(HorseRandomBodyView, mVec15c, 0x15c);
BOTW_CHECK_OFFSET(HorseRandomBodyView, mVec168, 0x168);
BOTW_CHECK_OFFSET(HorseRandomBodyView, mFlag197, 0x197);
BOTW_CHECK_OFFSET(HorseRandomBodyView, mMutex198, 0x198);
BOTW_CHECK_OFFSET(HorseRandomBodyView, mFlags1d4, 0x1d4);
BOTW_CHECK_OFFSET(HorseRandomBodyView, mVec1f0, 0x1f0);
BOTW_CHECK_OFFSET(HorseRandomBodyView, mFlag248, 0x248);
BOTW_CHECK_OFFSET(HorseRandomBodyView, mFloat280, 0x280);

f32 getQuietNanGlobal() {
    if (detail::readGlobal<s32>(0x10485d38u) == 0) {
        detail::writeGlobal<s32>(0x10485d38u, 1);
        detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
    }
    return detail::readGlobal<f32>(0x10486b1cu);
}

} // namespace

bool HorseRandomMoveAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fddcu, 0x10492cf0u, 0x102a85c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104874b0u, 0x104874bcu, 0x102a85b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a85a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8590u>>(type);
}

void HorseRandomMoveAction::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x032ca8b8u, this, params);
    auto* nav = detail::vcallAt<HorseRandomNavView*>(detail::ptrOf(mActor), 0xe8, 0x424);
    const void* base_pos =
        nav ? static_cast<const void*>(&nav->mPosD0) : detail::globalPtr(0x10549dd0u);
    auto* body = detail::vcallAt<HorseRandomBodyView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (body && detail::readBool(*detail::ptrOf(mIsCancelRequestedPathFirst_s))) {
        botw::abi::call<void>(0x030bb668u, body->mMutex198);
        body->mFlags1d4 = (static_cast<u32>(body->mFlags1d4) | 0x00010000u) & 0xffdfefffu;
        body->mFlag248 = 0;
        const f32 nan1 = getQuietNanGlobal();
        body->mVec15c.x = nan1;
        body->mVec15c.y = nan1;
        body->mVec15c.z = nan1;
        const f32 nan2 = getQuietNanGlobal();
        const f32 zero = detail::readGlobal<f32>(0x102a85d0u);
        body->mVec168.x = nan2;
        body->mVec168.y = nan2;
        body->mVec168.z = nan2;
        body->mVec1f0.x = zero;
        body->mVec1f0.y = zero;
        body->mVec1f0.z = zero;
        body->mFloat280 = zero;
        body->mFlag197 = 0;
        botw::abi::call<void>(0x030bb69cu, body->mMutex198);
    }
    const f32 angle_rad =
        static_cast<f32>(*detail::ptrOf(mDirRangeDegree_s)) * detail::readGlobal<f32>(0x102a85d4u);
    const s32 ok =
        botw::abi::call<s32>(0x0330cc44u, detail::ptrOf(mActor), base_pos, angle_rad,
                             static_cast<f32>(*detail::ptrOf(mRadiusLimit_s)),
                             static_cast<f32>(*detail::ptrOf(mDirRandomValue_s)),
                             static_cast<f32>(*detail::ptrOf(mForwardDirDistCoefficient_s)),
                             static_cast<f32>(*detail::ptrOf(mRejectDistRatioByNavMeshQuery_s)));
    if (ok == 0)
        detail::setFailed(this);
}

void HorseRandomMoveAction::loadParams_() {
    botw::abi::call<void>(0x032cbc04u, this); // uking::action::AnimalMoveGuidedBase::loadParams_
    getStaticParam(&mRadiusLimit_s, "RadiusLimit");
    getStaticParam(&mForwardDirDistCoefficient_s, "ForwardDirDistCoefficient");
    getStaticParam(&mDirRandomValue_s, "DirRandomValue");
    getStaticParam(&mDirRangeDegree_s, "DirRangeDegree");
    getStaticParam(&mRejectDistRatioByNavMeshQuery_s, "RejectDistRatioByNavMeshQuery");
    getStaticParam(&mIsCancelRequestedPathFirst_s, "IsCancelRequestedPathFirst");
}

BOTW_EXPORT(0x032cc44c, &HorseRandomMoveAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032cc548, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032cc0a0, &HorseRandomMoveAction::enter_);
BOTW_EXPORT(0x032cc25c, &HorseRandomMoveAction::loadParams_);

} // namespace uking::action

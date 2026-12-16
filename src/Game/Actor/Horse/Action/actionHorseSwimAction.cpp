// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseSwimAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct HorseSwimBodyView {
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
BOTW_CHECK_OFFSET(HorseSwimBodyView, mVec15c, 0x15c);
BOTW_CHECK_OFFSET(HorseSwimBodyView, mVec168, 0x168);
BOTW_CHECK_OFFSET(HorseSwimBodyView, mFlag197, 0x197);
BOTW_CHECK_OFFSET(HorseSwimBodyView, mMutex198, 0x198);
BOTW_CHECK_OFFSET(HorseSwimBodyView, mFlags1d4, 0x1d4);
BOTW_CHECK_OFFSET(HorseSwimBodyView, mVec1f0, 0x1f0);
BOTW_CHECK_OFFSET(HorseSwimBodyView, mFlag248, 0x248);
BOTW_CHECK_OFFSET(HorseSwimBodyView, mFloat280, 0x280);

f32 getQuietNanGlobal() {
    if (detail::readGlobal<s32>(0x10485d38u) == 0) {
        detail::writeGlobal<s32>(0x10485d38u, 1);
        detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
    }
    return detail::readGlobal<f32>(0x10486b1cu);
}

} // namespace

bool HorseSwimAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdf0u, 0x10492d04u, 0x102a9090u>,
        sead::RuntimeTypeInfo::TypeNode<0x104895a0u, 0x104895a4u, 0x102a9000u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8fe0u>>(type);
}

bool HorseSwimAction::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032d17f4u, this, heap);
}

void HorseSwimAction::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x032d17fcu, this, params);
    auto* body = detail::vcallAt<HorseSwimBodyView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (!body) {
        detail::setFailed(this);
        return;
    }
    botw::abi::call<void>(0x032d0830u, this, body);
    botw::abi::call<void>(0x030bb668u, body->mMutex198);
    body->mFlags1d4 = (static_cast<u32>(body->mFlags1d4) | 0x00010000u) & 0xffdfefffu;
    body->mFlag248 = 0;
    const f32 nan1 = getQuietNanGlobal();
    body->mVec15c.x = nan1;
    body->mVec15c.y = nan1;
    body->mVec15c.z = nan1;
    const f32 nan2 = getQuietNanGlobal();
    const f32 zero = detail::readGlobal<f32>(0x102a90b4u);
    body->mVec168.x = nan2;
    body->mVec168.y = nan2;
    body->mVec168.z = nan2;
    body->mVec1f0.x = zero;
    body->mVec1f0.y = zero;
    body->mVec1f0.z = zero;
    body->mFloat280 = zero;
    body->mFlag197 = 0;
    botw::abi::call<void>(0x030bb69cu, body->mMutex198);
    mLandSearchTimer = zero;
}

void HorseSwimAction::calc_() {
    botw::abi::call<void>(0x032d1abcu, this);
    auto* body = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (!body) {
        detail::setFailed(this);
        return;
    }
    if (static_cast<s32>(mSwimState) == 0) {
        if (static_cast<u8>(mHasLandTarget) != 0) {
            botw::abi::call<void>(0x032d0c80u, this, body);
        } else if (static_cast<f32>(mLandSearchTimer) >
                   static_cast<f32>(*detail::ptrOf(mLandSearchIntervalFrames_s))) {
            botw::abi::call<void>(0x032d0830u, this, body);
            mLandSearchTimer = detail::readGlobal<f32>(0x102a90b4u);
        } else {
            botw::abi::call<void>(0x0379241cu, &mLandSearchTimer,
                                  detail::readGlobal<f32>(0x102a90c0u));
        }
    } else if (static_cast<u8>(mHasLandTarget) == 0) {
        botw::abi::call<void>(0x032d0ec0u, this, body);
    }
}

void HorseSwimAction::loadParams_() {
    botw::abi::call<void>(0x032d2510u, this); // base::loadParams_
    getStaticParam(&mLandSearchRadius_s, "LandSearchRadius");
    getStaticParam(&mLandSearchNormalCos_s, "LandSearchNormalCos");
    getStaticParam(&mLandSearchMinArea_s, "LandSearchMinArea");
    getStaticParam(&mLandSearchIntervalFrames_s, "LandSearchIntervalFrames");
    getStaticParam(&mResolvePenetrationRadiusScale_s, "ResolvePenetrationRadiusScale");
    getStaticParam(&mResolvePenetrationSearchRadius_s, "ResolvePenetrationSearchRadius");
}

BOTW_EXPORT(0x032d1454, &HorseSwimAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032d07d8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x032d17a0u>);
BOTW_EXPORT(0x032d082c, &HorseSwimAction::init_);
BOTW_EXPORT(0x032d0b04, &HorseSwimAction::enter_);
BOTW_EXPORT(0x032d10d4, &HorseSwimAction::calc_);
BOTW_EXPORT(0x032d1264, &HorseSwimAction::loadParams_);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPlayerToReferenceAnchor.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct WarpSafeString {
    gptr<const char> mStringTop{};
    be<u32> mVptr{};
};
BOTW_CHECK_SIZE(WarpSafeString, 0x08);

struct WarpRawVec3 {
    be<u32> x{};
    be<u32> y{};
    be<u32> z{};
};
BOTW_CHECK_SIZE(WarpRawVec3, 0x0c);

struct WarpAnchorView {
    BOTW_PAD(0x00, 0x38);
    WarpRawVec3 mPosRaw{};
};
BOTW_CHECK_OFFSET(WarpAnchorView, mPosRaw, 0x38);

struct WarpGameDataView {
    BOTW_PAD(0x00, 0x17c);
    sead::Vector3f mWarpPos{};
    be<s32> mHasWarpPos{};
};
BOTW_CHECK_OFFSET(WarpGameDataView, mWarpPos, 0x17c);
BOTW_CHECK_OFFSET(WarpGameDataView, mHasWarpPos, 0x188);

} // namespace

void WarpPlayerToReferenceAnchor::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* warpMgrSlot = reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x10463ee8u));
    if (!detail::ptrOf(*warpMgrSlot)) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }
    auto* actor = detail::ptrOf(mActor);
    if (!actor) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }
    botw::GuestLocal<WarpSafeString> anchorKey;
    anchorKey->mStringTop = reinterpret_cast<const char*>(detail::globalPtr(0x100b99e8u));
    anchorKey->mVptr = 0x10263910u;
    botw::GuestLocal<WarpSafeString> emptyStr;
    emptyStr->mStringTop = reinterpret_cast<const char*>(detail::globalPtr(0x100b99e4u));
    emptyStr->mVptr = 0x10263910u;
    auto* anchor =
        botw::abi::call<WarpAnchorView*>(0x0339a630u, actor, anchorKey.ptr(), emptyStr.ptr(), 0u);
    if (!anchor) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }
    botw::GuestLocal<sead::Vector3f> rotRad;
    botw::abi::call<void>(0x031380f0u, rotRad.ptr(), anchor);
    botw::GuestLocal<sead::Vector3f> rotDeg;
    rotDeg->x = 0.0f;
    rotDeg->y = static_cast<f32>(rotRad->y) * 57.2957763671875f;
    rotDeg->z = 0.0f;
    botw::GuestLocal<WarpRawVec3> pos;
    pos->x = anchor->mPosRaw.x;
    pos->y = anchor->mPosRaw.y;
    pos->z = anchor->mPosRaw.z;
    botw::GuestLocal<be<s32>> warpType;
    *warpType = 0;
    botw::GuestLocal<be<s32>> warpMode;
    *warpMode = 1;
    emptyStr->mStringTop = reinterpret_cast<const char*>(detail::globalPtr(0x100b99e4u));
    emptyStr->mVptr = 0x10263910u;
    if (botw::abi::call<u32>(0x02c585b8u, detail::ptrOf(*warpMgrSlot), warpType.ptr(),
                             warpMode.ptr(), pos.ptr(), rotDeg.ptr(), &mPlayerScale, emptyStr.ptr(),
                             0x0u) != 0) {
        auto* gameData = detail::ptrOf(
            *reinterpret_cast<const gptr<WarpGameDataView>*>(detail::globalPtr(0x1047c318u)));
        gameData->mHasWarpPos = 1;
        auto* fPos = reinterpret_cast<const sead::Vector3f*>(&anchor->mPosRaw);
        gameData->mWarpPos.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(fPos->x)));
        gameData->mWarpPos.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(fPos->y)));
        gameData->mWarpPos.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(fPos->z)));
    } else {
        botw::abi::call<void>(0x030ea2e0u, this);
    }
}

bool WarpPlayerToReferenceAnchor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aed4u, 0x1048aed8u, 0x100b99c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b99b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b99a8u>>(type);
}

void WarpPlayerToReferenceAnchor::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0)
        return;
    if (detail::vcallAt<u32>(this, 0x0c, 0x24) != 0)
        return;
    auto* mgr = detail::readGlobalPtr<void>(0x10463ee8u);
    if (!mgr) {
        detail::setFailed(this);
        return;
    }
    if (botw::abi::call<u32>(0x02c581dcu, mgr) != 0) {
        detail::setFinished(this);
    }
}

bool WarpPlayerToReferenceAnchor::init_(sead::Heap* heap) {
    (void)heap;
    actor::ActorAccess player;
    botw::abi::call<void>(0x02d41c94u, player.ptr());
    mPlayerScale = player.hasProc()
                       ? *botw::abi::call<const sead::Vector3f*>(0x030e85ccu, player.ptr())
                       : sead::Vector3f{1.0f, 1.0f, 1.0f};
    return true;
}

BOTW_EXPORT(0x02453260, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02453358, &WarpPlayerToReferenceAnchor::enter_);
BOTW_EXPORT(0x024534c4, &WarpPlayerToReferenceAnchor::calc_);
BOTW_EXPORT(0x02453830, &WarpPlayerToReferenceAnchor::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024532b4, &WarpPlayerToReferenceAnchor::init_);

} // namespace uking::action

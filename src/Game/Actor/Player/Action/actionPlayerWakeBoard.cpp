// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWakeBoard.h"

#include "Game/Actor/Action/actionCommon.h"
#include "math/seadVector.h"

namespace uking::action {

namespace {

struct WakeBoardSubObjView {
    BOTW_PAD(0x00, 0x27c);
    be<u32> mFlags27c{};
};
BOTW_CHECK_OFFSET(WakeBoardSubObjView, mFlags27c, 0x27c);

struct WakeBoardCamView {
    BOTW_PAD(0x00, 0x70);
    gptr<void> mSub70{};
};
BOTW_CHECK_OFFSET(WakeBoardCamView, mSub70, 0x70);

struct WakeBoardPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0xfc4 - 0x398);
    be<u8> mFlagFc4{};
};
BOTW_CHECK_OFFSET(WakeBoardPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(WakeBoardPlayerView, mFlagFc4, 0xfc4);

bool safeStringsEqual(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    const char* a = detail::ptrOf(lhs->mStringTop);
    detail::vcallAt<void>(rhs, 0x04, 0x1c);
    const char* b = detail::ptrOf(rhs->mStringTop);
    if (a == b)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

} // namespace

void PlayerWakeBoard::leave_() {
    auto* player = reinterpret_cast<WakeBoardPlayerView*>(detail::ptrOf(mActor));
    player->mFlagFc4 = 0;

    if (auto* obj =
            botw::abi::call<WakeBoardSubObjView*>(0x031cb9ecu, detail::readGlobalPtr(0x1046d3acu));
        obj != nullptr && (static_cast<u32>(obj->mFlags27c) & 0x80000000u) != 0u) {
        player = reinterpret_cast<WakeBoardPlayerView*>(detail::ptrOf(mActor));
        botw::GuestLocal<sead::SafeString> target(
            reinterpret_cast<const char*>(detail::globalPtr(0x101dc81cu)));
        const auto* cur = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
        if (!safeStringsEqual(cur, target.ptr()))
            return;
    }

    auto* cam = detail::vcallAt<WakeBoardCamView*>(detail::ptrOf(mActor), 0xe8, 0x83c);
    if (void* sub70 = detail::ptrOf(cam->mSub70); sub70 != nullptr)
        botw::abi::call<void>(0x03364334u, sub70);

    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0u);

    const f32 xz = detail::readGlobal<f32>(0x101dc75cu);
    botw::GuestLocal<sead::Vector3f> vec{};
    vec->x = xz;
    vec->y = detail::readGlobal<f32>(0x101dc77cu);
    vec->z = xz;
    botw::abi::call<void>(0x02d68cecu, detail::ptrOf(mActor), vec.ptr(),
                          detail::readGlobal<f32>(0x101dc780u));
    botw::abi::call<void>(0x02d976ecu, detail::ptrOf(mActor));
}

bool PlayerWakeBoard::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900a8u, 0x1049114cu, 0x101dc560u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dc550u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dc530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dc520u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dc510u>>(type);
}

BOTW_EXPORT(0x02cf2be4, &PlayerWakeBoard::leave_);
BOTW_EXPORT(0x02cf3888, &PlayerWakeBoard::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf39c8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

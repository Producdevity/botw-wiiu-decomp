// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerAtnMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include <math/seadVector.h>

namespace uking::action {

namespace {

struct PlayerAtnMoveActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x850 - 0x398);
    be<u32> mFlags850{};
    BOTW_PAD(0x854, 0x88);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x9e0);
    sead::Vector3f mVec12c8{};
    BOTW_PAD(0x12d4, 0x528);
    be<f32> mTimer17fc{};
    be<f32> mTimer1800{};
    be<f32> mTimer1804{};
    BOTW_PAD(0x1808, 0x90);
    be<f32> mVal1898{};
    be<f32> mVal189c{};
    BOTW_PAD(0x18a0, 0x244);
    be<f32> mSpeed1ae4{};
};
BOTW_CHECK_OFFSET(PlayerAtnMoveActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(PlayerAtnMoveActorView, mFlags850, 0x850);
BOTW_CHECK_OFFSET(PlayerAtnMoveActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(PlayerAtnMoveActorView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(PlayerAtnMoveActorView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(PlayerAtnMoveActorView, mVec12c8, 0x12c8);
BOTW_CHECK_OFFSET(PlayerAtnMoveActorView, mTimer17fc, 0x17fc);
BOTW_CHECK_OFFSET(PlayerAtnMoveActorView, mVal1898, 0x1898);
BOTW_CHECK_OFFSET(PlayerAtnMoveActorView, mSpeed1ae4, 0x1ae4);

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

void PlayerAtnMove::enter_(ksys::act::ai::InlineParamPack* params) {
    const u32 prevState = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5e4);
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* p = reinterpret_cast<PlayerAtnMoveActorView*>(detail::ptrOf(mActor));
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 0x18000000u;
    p->mFlags8e0 = static_cast<u32>(p->mFlags8e0) | 0x00000204u;
    p->mFlags8e4 = static_cast<u32>(p->mFlags8e4) | 0x00406010u;
    const f32 targetSpd = botw::abi::call<f32>(0x02d9f388u, p);
    botw::GuestLocal<be<f32>> spdArg;
    *spdArg = targetSpd;
    botw::abi::call<void>(0x037941a4u, &p->mSpeed1ae4, spdArg.ptr());
    if (prevState == 0 && static_cast<f32>(p->mTimer17fc) < 2.0f) {
        p->mTimer1800 = 2.0f;
        p->mTimer17fc = 2.0f;
        p->mTimer1804 = -1.0f;
    }
    p->mVec12c8.x = 0.0f;
    p->mVec12c8.y = 1.0f;
    p->mVec12c8.z = 0.0f;
    if ((static_cast<u32>(p->mFlags850) & 4u) != 0) {
        p->mVal189c = 15.0f;
        p->mVal1898 = 15.0f;
    }
}

void PlayerAtnMove::leave_() {
    auto* p = reinterpret_cast<PlayerAtnMoveActorView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> target1(
        reinterpret_cast<const char*>(detail::globalPtr(0x101c852cu)));
    const auto* cur1 =
        botw::abi::call<const sead::SafeString*>(0x0370e458u, detail::ptrOf(p->mSub394), 1u, 1u);
    if (safeStringsEqual(cur1, target1.ptr()))
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);

    p = reinterpret_cast<PlayerAtnMoveActorView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> target2(
        reinterpret_cast<const char*>(detail::globalPtr(0x101c8518u)));
    const auto* cur2 =
        botw::abi::call<const sead::SafeString*>(0x0370e458u, detail::ptrOf(p->mSub394), 1u, 1u);
    if (safeStringsEqual(cur2, target2.ptr()))
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
}

bool PlayerAtnMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe4cu, 0x10490ec0u, 0x101c84ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c84dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c84ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c84bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c84acu>>(type);
}

BOTW_EXPORT(0x02c609ac, &PlayerAtnMove::enter_);
BOTW_EXPORT(0x02c60f68, &PlayerAtnMove::leave_);
BOTW_EXPORT(0x02c61410, &PlayerAtnMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c61550, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c60948, &constructActionWithPad<PlayerAtnMove, 0x101c854cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action

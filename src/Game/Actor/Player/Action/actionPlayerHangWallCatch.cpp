// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHangWallCatch.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct PlayerHangWallActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mCtrl394{};
    BOTW_PAD(0x398, 0x544);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x95c);
    be<f32> mPosY123c{};
    BOTW_PAD(0x1240, 0x454);
    be<u32> mAngle1694{};
    BOTW_PAD(0x1698, 0x18);
    be<u32> mAngle16b0{};
    BOTW_PAD(0x16b4, 0x430);
    be<f32> mSpeed1ae4{};
    be<f32> mSpeed1ae8{};
    BOTW_PAD(0x1aec, 0xa0);
    be<f32> mWallY1b8c{};
};
BOTW_CHECK_OFFSET(PlayerHangWallActorView, mCtrl394, 0x394);
BOTW_CHECK_OFFSET(PlayerHangWallActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(PlayerHangWallActorView, mPosY123c, 0x123c);
BOTW_CHECK_OFFSET(PlayerHangWallActorView, mAngle1694, 0x1694);
BOTW_CHECK_OFFSET(PlayerHangWallActorView, mAngle16b0, 0x16b0);
BOTW_CHECK_OFFSET(PlayerHangWallActorView, mSpeed1ae4, 0x1ae4);
BOTW_CHECK_OFFSET(PlayerHangWallActorView, mWallY1b8c, 0x1b8c);

} // namespace

void PlayerHangWallCatch::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* p = reinterpret_cast<PlayerHangWallActorView*>(detail::ptrOf(mActor));
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 0x42u;
    f32 diff =
        (static_cast<f32>(p->mWallY1b8c) - static_cast<f32>(p->mPosY123c)) - 1.399999976158142f;
    if (diff < 0.0f) {
        diff = 0.0f;
    } else if (diff > 0.5f) {
        diff = 0.5f;
    }
    botw::abi::call<void>(0x03713060u, detail::ptrOf(p->mCtrl394), 16u, 0u, diff);
    botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101d0344u), 1u, -1.0f);
    const u32 mask = *reinterpret_cast<const be<u32>*>(detail::globalPtr(0x1031c9f4u));
    botw::GuestLocal<be<u32>> oppAngle;
    *oppAngle = (static_cast<u32>(p->mAngle16b0) + 0x80000000u) & mask;
    botw::abi::call<void>(0x02d66930u, p, oppAngle.ptr());
    p->mAngle1694 = (static_cast<u32>(p->mAngle16b0) + 0x80000000u) & mask;
    p->mSpeed1ae4 = 0.0f;
    p->mSpeed1ae8 = 0.0f;
    if (auto* phys = botw::abi::call<void*>(0x037966a8u, p)) {
        botw::GuestLocal<be<s32>> mode;
        *mode = 3;
        botw::abi::call<void>(0x0344a898u, phys, mode.ptr());
    }
    if (botw::abi::call<u32>(0x02d963acu, p) == 0) {
        botw::abi::call<void>(0x02d97c40u, p, 0u, 0u);
    }
}

bool PlayerHangWallCatch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff38u, 0x10490fd8u, 0x101d0328u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d0318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d0308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d02f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d02e8u>>(type);
}

BOTW_EXPORT(0x02c95900, &PlayerHangWallCatch::enter_);
BOTW_EXPORT(0x02c963e4, &PlayerHangWallCatch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c96524, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c9589c,
            &constructActionWithPad<PlayerHangWallCatch, 0x101d036cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct LadderMovePlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mModel{};
    BOTW_PAD(0x398, 0x8dc - 0x398);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    BOTW_PAD(0x8e4, 0x90c - 0x8e4);
    be<u8> mLadderDir{};
    BOTW_PAD(0x90d, 0x12c8 - 0x90d);
    be<f32> mSrcX{};
    be<f32> mSrcY{};
    be<f32> mSrcZ{};
    be<f32> mDstX{};
    be<f32> mDstY{};
    be<f32> mDstZ{};
};
BOTW_CHECK_OFFSET(LadderMovePlayerView, mModel, 0x394);
BOTW_CHECK_OFFSET(LadderMovePlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(LadderMovePlayerView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(LadderMovePlayerView, mLadderDir, 0x90c);
BOTW_CHECK_OFFSET(LadderMovePlayerView, mSrcX, 0x12c8);
BOTW_CHECK_OFFSET(LadderMovePlayerView, mDstX, 0x12d4);

bool isModelASNameEqual(void* model, u32 expected_addr) {
    botw::GuestLocal<sead::SafeString> expected(sead::SafeString::fromGuestAddr(expected_addr));
    auto* cur = botw::abi::call<sead::SafeString*>(0x0370e458u, model, 0u, 0u);
    detail::vcallAt<void>(cur, 0x04, 0x1c);
    detail::vcallAt<void>(cur, 0x04, 0x1c);
    const char* lhs = cur->cstr();
    detail::vcallAt<void>(expected.ptr(), 0x04, 0x1c);
    const char* rhs = expected->cstr();
    if (lhs == rhs)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 a = static_cast<u8>(lhs[i]);
        const u8 b = static_cast<u8>(rhs[i]);
        if (a != b)
            return false;
        if (a == nul)
            return true;
    }
    return false;
}

} // namespace

bool PlayerLadderMove::isFinished() {
    auto* player = reinterpret_cast<LadderMovePlayerView*>(detail::ptrOf(mActor));
    if (isModelASNameEqual(detail::ptrOf(player->mModel), 0x101d2880u))
        return true;

    player = reinterpret_cast<LadderMovePlayerView*>(detail::ptrOf(mActor));
    if (isModelASNameEqual(detail::ptrOf(player->mModel), 0x101d288cu)) {
        player = reinterpret_cast<LadderMovePlayerView*>(detail::ptrOf(mActor));
        return botw::abi::call<u32>(0x0370e3bcu, detail::ptrOf(player->mModel), 0u, 0u) != 0;
    }
    return false;
}

void PlayerLadderMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<LadderMovePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x00200200u;
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x10u;
    player->mDstX = static_cast<f32>(static_cast<f64>(static_cast<f32>(player->mSrcX)));
    player->mDstY = static_cast<f32>(static_cast<f64>(static_cast<f32>(player->mSrcY)));
    player->mDstZ = static_cast<f32>(static_cast<f64>(static_cast<f32>(player->mSrcZ)));
    const f32 step = detail::readGlobal<f32>(0x101e5fa0u);
    const f32 blend = detail::readGlobal<f32>(0x101d2898u);
    if (static_cast<u8>(player->mLadderDir) == 0) {
        player->mSrcY = static_cast<f32>(player->mSrcY) + step;
        mIsMovingDown = 0;
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d289cu),
                              1u, blend);
    } else {
        player->mSrcY = static_cast<f32>(player->mSrcY) - step;
        mIsMovingDown = 1;
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d28a8u),
                              1u, blend);
    }
}

void PlayerLadderMove::loadParams_() { getStaticParam(&mDownMoveSpeed_s, "DownMoveSpeed"); }

bool PlayerLadderMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff88u, 0x10491028u, 0x101d2870u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2860u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2850u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d2840u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2830u>>(type);
}

bool PlayerLadderMove::isChangeable() const { return true; }

void PlayerLadderMove::leave_() {}

BOTW_EXPORT(0x02ca5e64, &PlayerLadderMove::isFinished);
BOTW_EXPORT(0x02ca601c, &PlayerLadderMove::enter_);
BOTW_EXPORT(0x02ca65e0, &PlayerLadderMove::loadParams_);

BOTW_EXPORT(0x02ca68d8, &PlayerLadderMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca6a18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02ca6a6c, &PlayerLadderMove::isChangeable);
BOTW_EXPORT(0x02ca6a74, &PlayerLadderMove::leave_);

} // namespace uking::action

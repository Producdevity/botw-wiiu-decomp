// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSquatMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct SquatMovePlayerView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mSub388{};
    BOTW_PAD(0x38c, 0x08);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x8dc - 0x398);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x1700 - 0x8e8);
    be<u32> mField1700{};
    be<u32> mDamageParam{};
};
BOTW_CHECK_OFFSET(SquatMovePlayerView, mSub388, 0x388);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mField1700, 0x1700);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mDamageParam, 0x1704);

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

void PlayerSquatMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x08000000u | 0x10000000u | 0x4u;
    player->mFlags8e4 =
        static_cast<u32>(player->mFlags8e4) | 0x00040000u | 0x10u | 0x00400000u | 0x4000u;
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x4u | 0x200u;
    if (void* obj = botw::abi::call<void*>(0x037966a8u, player); obj != nullptr) {
        botw::abi::call<void>(0x0344a830u, obj, static_cast<u32>(player->mDamageParam));
    }
    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 1u);
}

void PlayerSquatMove::leave_() {
    if (void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); body != nullptr) {
        auto* player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0344a830u, body, static_cast<u32>(player->mField1700));
    }

    auto* player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 0u);

    player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> target(
        reinterpret_cast<const char*>(detail::globalPtr(0x101d8ea0u)));
    const auto* cur = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
    if (safeStringsEqual(cur, target.ptr()))
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
}

bool PlayerSquatMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490034u, 0x104910d0u, 0x101d8e00u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8df0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8de0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8dd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8dc0u>>(type);
}

BOTW_EXPORT(0x02cd7d08, &PlayerSquatMove::enter_);
BOTW_EXPORT(0x02cd8de8, &PlayerSquatMove::leave_);
BOTW_EXPORT(0x02cd9214, &PlayerSquatMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd9354, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd7ca4, &constructActionWithPad<PlayerSquatMove, 0x101d8eb8u, 0x02c6430cu, 0x4u>);

} // namespace uking::action

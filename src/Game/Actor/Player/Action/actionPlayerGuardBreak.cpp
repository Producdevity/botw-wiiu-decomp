// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGuardBreak.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct GuardBreakPlayerView {
    BOTW_PAD(0x00, 0x83c);
    be<u32> mFlags83c{};
    BOTW_PAD(0x840, 0x8dc - 0x840);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x1694 - 0x8e8);
    be<u32> mJumpFlags{};
};
BOTW_CHECK_OFFSET(GuardBreakPlayerView, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(GuardBreakPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(GuardBreakPlayerView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(GuardBreakPlayerView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(GuardBreakPlayerView, mJumpFlags, 0x1694);

} // namespace

void PlayerGuardBreak::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<GuardBreakPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x80u;
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x04000000u;
    if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) == 0) {
        player = reinterpret_cast<GuardBreakPlayerView*>(detail::ptrOf(mActor));
        player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 2u;
    }
    player = reinterpret_cast<GuardBreakPlayerView*>(detail::ptrOf(mActor));
    if (((static_cast<u32>(player->mFlags83c) >> 3) & 1u) == 0) {
        if (botw::abi::call<u32>(0x02d955e8u, player) != 0)
            botw::abi::call<void>(0x02d98a3cu, detail::ptrOf(mActor));
        botw::abi::call<void>(0x02d955ccu, detail::ptrOf(mActor));
    }
    player = reinterpret_cast<GuardBreakPlayerView*>(detail::ptrOf(mActor));
    botw::GuestLocal<be<u32>> jump_flags;
    botw::abi::call<void>(0x02d5a5d8u, player, jump_flags.ptr());
    const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
    player->mJumpFlags = (static_cast<u32>(*jump_flags) + 0x80000000u) & mask;
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101cfbf4u), 1u,
                          detail::readGlobal<f32>(0x101cfbf0u));
}

bool PlayerGuardBreak::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff28u, 0x10490fc8u, 0x101cfbe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cfbd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cfbc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cfbb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cfba0u>>(type);
}

void PlayerGuardBreak::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
        detail::vcallAt<void>(this, 0xc, 0x104);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_2 & 0xfffffffdu)));
    botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
    detail::vcallAt<void>(this, 0xc, 0x104);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

bool PlayerGuardBreak::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c9375c, &PlayerGuardBreak::enter_);
BOTW_EXPORT(0x02c93840, &PlayerGuardBreak::calc_);
BOTW_EXPORT(0x02c93d04, &PlayerGuardBreak::isChangeable);
BOTW_EXPORT(0x02c93b70, &PlayerGuardBreak::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c93cb0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c936f8, &constructActionWithPad<PlayerGuardBreak, 0x101cfc14u, 0x02c6430cu, 0x4u>);

} // namespace uking::action

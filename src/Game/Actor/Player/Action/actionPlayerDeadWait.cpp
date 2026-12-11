// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDeadWait.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct DeadWaitPlayerView {
    BOTW_PAD(0x00, 0x8dc);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
};
BOTW_CHECK_OFFSET(DeadWaitPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(DeadWaitPlayerView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(DeadWaitPlayerView, mFlags8e4, 0x8e4);

} // namespace

void PlayerDeadWait::enter_(ksys::act::ai::InlineParamPack* params) {
    const u32 c1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5d4);
    auto* player = reinterpret_cast<DeadWaitPlayerView*>(detail::ptrOf(mActor));
    const u32 c2 = (static_cast<u32>(player->mFlags8e4) >> 1) & 1u;
    const u32 c3 = detail::vcallAt<u32>(player, 0xe8, 0x5e4);
    botw::abi::call<void>(0x02c64378u, this, params);
    player = reinterpret_cast<DeadWaitPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x80000000u;
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x100u;
    if (c1 != 0)
        player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x80u;
    if (c2 != 0)
        player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 2u;
    if (c3 != 0)
        player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x400u;
}

bool PlayerDeadWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048feb8u, 0x10490f54u, 0x101cc2bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cc2acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cc29cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cc28cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cc27cu>>(type);
}

void PlayerDeadWait::calc_() { botw::abi::tail_call<void>(0x02ddfcbcu, detail::ptrOf(mActor)); }

bool PlayerDeadWait::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c7b474, &PlayerDeadWait::enter_);
BOTW_EXPORT(0x02c7b54c, &PlayerDeadWait::calc_);
BOTW_EXPORT(0x02c7c134, &PlayerDeadWait::isChangeable);
BOTW_EXPORT(0x02c7bfa0, &PlayerDeadWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c7c0e0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c7b410, &constructActionWithPad<PlayerDeadWait, 0x101cc4ccu, 0x02c6430cu, 0x4u>);

} // namespace uking::action

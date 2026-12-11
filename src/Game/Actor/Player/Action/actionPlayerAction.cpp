// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct PlayerActionSub4fcView {
    be<u32> mFlags{};
};

struct PlayerActionActorView {
    BOTW_PAD(0x00, 0xfc);
    be<u32> mFieldFc{};
    BOTW_PAD(0x100, 0x4fc - 0x100);
    gptr<PlayerActionSub4fcView> mSub4fc{};
    BOTW_PAD(0x500, 0x8d8 - 0x500);
    be<u32> mField8d8{};
    be<u32> mFlags8dc[4]{};
};
BOTW_CHECK_OFFSET(PlayerActionActorView, mFieldFc, 0xfc);
BOTW_CHECK_OFFSET(PlayerActionActorView, mSub4fc, 0x4fc);
BOTW_CHECK_OFFSET(PlayerActionActorView, mField8d8, 0x8d8);
BOTW_CHECK_OFFSET(PlayerActionActorView, mFlags8dc, 0x8dc);

} // namespace

void PlayerAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mChangeableFlag = 0;
    auto* player = reinterpret_cast<PlayerActionActorView*>(detail::ptrOf(mActor));
    u32 flag = 0;
    if (static_cast<u32>(player->mFieldFc) != 0) {
        flag = detail::vcallAt<u32>(player, 0xe8, 0x63c);
    } else if (auto* sub = detail::ptrOf(player->mSub4fc);
               sub != nullptr && (static_cast<u32>(sub->mFlags) & 0x00020000u) != 0) {
        flag = detail::vcallAt<u32>(player, 0xe8, 0x63c);
    }
    player = reinterpret_cast<PlayerActionActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x04004fd8u, player->mFlags8dc, 0u, 16u);
    player = reinterpret_cast<PlayerActionActorView*>(detail::ptrOf(mActor));
    player->mField8d8 = 0;
    if (flag != 0)
        player->mFlags8dc[0] = static_cast<u32>(player->mFlags8dc[0]) | 4u;
    botw::abi::call<void>(0x02d5a5a4u, detail::ptrOf(mActor));
}

void PlayerAction::leave_() {}

BOTW_EXPORT(0x02c64378, &PlayerAction::enter_);
BOTW_EXPORT(0x02c99798, &PlayerAction::leave_);

} // namespace uking::action

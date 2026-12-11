// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHellStartWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct HellStateMgrView {
    BOTW_PAD(0x00, 0x175d0);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(HellStateMgrView, mFlags, 0x175d0);

struct HellStartWaitPlayerView {
    BOTW_PAD(0x00, 0x844);
    be<u32> mFlags844{};
    BOTW_PAD(0x848, 0x8dc - 0x848);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x908 - 0x8e0);
    be<s32> mHellState{};
};
BOTW_CHECK_OFFSET(HellStartWaitPlayerView, mFlags844, 0x844);
BOTW_CHECK_OFFSET(HellStartWaitPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(HellStartWaitPlayerView, mHellState, 0x908);

} // namespace

void PlayerHellStartWait::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* player = reinterpret_cast<HellStartWaitPlayerView*>(detail::ptrOf(mActor));
    if ((static_cast<u32>(player->mFlags8dc) & 0x400u) != 0) {
        player->mHellState = 1;
    } else {
        void* sub = detail::vcallAt<void*>(player, 0xe8, 0x3fc);
        s32 type = detail::vcallAt<s32>(sub, 0x1c, 0x44);
        if (type == 33 || detail::readGlobal<u8>(0x10463ecdu) != 0) {
            player->mHellState = 2;
        } else if (static_cast<s32>(player->mHellState) != 3) {
            player->mHellState = 0;
        }
    }
    botw::abi::call<void>(0x02c64378u, this, params);
    if (static_cast<s32>(player->mHellState) == 1) {
        player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x400u;
    }
    player->mFlags844 = static_cast<u32>(player->mFlags844) | 0x00400000u;
}

void PlayerHellStartWait::leave_() {
    auto* mgr = detail::readGlobalPtr<HellStateMgrView>(0x1046d3acu);
    mgr->mFlags = static_cast<u32>(mgr->mFlags) & ~1u;
}

bool PlayerHellStartWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff44u, 0x10490fe4u, 0x101d0904u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d08f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d08e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d08d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d08c4u>>(type);
}

BOTW_EXPORT(0x02c985ec, &PlayerHellStartWait::enter_);
BOTW_EXPORT(0x02c98750, &PlayerHellStartWait::leave_);
BOTW_EXPORT(0x02c991b8, &PlayerHellStartWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c992f8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderJumpLand.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct LadderJumpPlayerView {
    BOTW_PAD(0x00, 0x12c8);
    be<f32> mSrcX{};
    be<f32> mSrcY{};
    be<f32> mSrcZ{};
    be<f32> mDstX{};
    be<f32> mDstY{};
    be<f32> mDstZ{};
};
BOTW_CHECK_OFFSET(LadderJumpPlayerView, mSrcX, 0x12c8);
BOTW_CHECK_OFFSET(LadderJumpPlayerView, mDstX, 0x12d4);

} // namespace

void PlayerLadderJumpLand::leave_() {
    auto* player = reinterpret_cast<LadderJumpPlayerView*>(detail::ptrOf(mActor));
    player->mDstX = static_cast<f32>(static_cast<f64>(static_cast<f32>(player->mSrcX)));
    player->mDstY = static_cast<f32>(static_cast<f64>(static_cast<f32>(player->mSrcY)));
    player->mDstZ = static_cast<f32>(static_cast<f64>(static_cast<f32>(player->mSrcZ)));
    void* obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (obj != nullptr) {
        botw::GuestLocal<be<u32>> flag_a;
        *flag_a = 8u;
        botw::abi::call<void>(0x0344baccu, obj, flag_a.ptr());
        botw::GuestLocal<be<u32>> flag_b;
        *flag_b = 2u;
        botw::abi::call<void>(0x0344baccu, obj, flag_b.ptr());
    }
}

bool PlayerLadderJumpLand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff84u, 0x10491024u, 0x101d269cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d268cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d267cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d266cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d265cu>>(type);
}

void PlayerLadderJumpLand::loadParams_() { getDynamicParam(&mMoveDir_d, "MoveDir"); }

BOTW_EXPORT(0x02ca55dc, &PlayerLadderJumpLand::leave_);
BOTW_EXPORT(0x02ca5658, &PlayerLadderJumpLand::loadParams_);
BOTW_EXPORT(0x02ca5c58, &PlayerLadderJumpLand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca5d98, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca4d3c,
            &constructActionWithPad<PlayerLadderJumpLand, 0x101d2728u, 0x02c6430cu, 0x4u>);

} // namespace uking::action

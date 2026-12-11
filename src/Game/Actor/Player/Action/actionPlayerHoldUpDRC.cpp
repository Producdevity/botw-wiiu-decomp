// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHoldUpDRC.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct HoldUpDRCPlayerView {
    BOTW_PAD(0x00, 0x8dc);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x08);
    be<u32> mFlags8e8{};
    BOTW_PAD(0x8ec, 0x12b8 - 0x8ec);
    be<f32> mTimer{};
};
BOTW_CHECK_OFFSET(HoldUpDRCPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(HoldUpDRCPlayerView, mFlags8e8, 0x8e8);
BOTW_CHECK_OFFSET(HoldUpDRCPlayerView, mTimer, 0x12b8);

} // namespace

void PlayerHoldUpDRC::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<HoldUpDRCPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 1u;
    player->mFlags8e8 = static_cast<u32>(player->mFlags8e8) | 2u;
    const u32 cond = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
    detail::vcallAt<void>(&mASName_d, 0x04, 0x1c);
    const f32 blend = detail::readGlobal<f32>(0x101d0df0u);
    if (cond != 0)
        botw::abi::call<void>(0x02d4b14cu, detail::ptrOf(mActor), mASName_d.cstr(), 0u, blend);
    else
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), mASName_d.cstr(), 1u, blend);
    player = reinterpret_cast<HoldUpDRCPlayerView*>(detail::ptrOf(mActor));
    player->mTimer = detail::readGlobal<f32>(0x101d0df4u);
}

void PlayerHoldUpDRC::loadParams_() {
    getDynamicParam(&mIsContinued_d, "IsContinued");
    getDynamicParam(&mASName_d, "ASName");
}

void PlayerHoldUpDRC::leave_() {}

bool PlayerHoldUpDRC::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff4cu, 0x10490fecu, 0x101d0de0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d0dd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d0dc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d0db0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d0da0u>>(type);
}

bool PlayerHoldUpDRC::isChangeable() const { return false; }

BOTW_EXPORT(0x02c9997c, &PlayerHoldUpDRC::enter_);
BOTW_EXPORT(0x02c9a898, &PlayerHoldUpDRC::loadParams_);

BOTW_EXPORT(0x02c9a894, &PlayerHoldUpDRC::leave_);
BOTW_EXPORT(0x02c9b16c, &PlayerHoldUpDRC::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c9b2ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c9b300, &PlayerHoldUpDRC::isChangeable);

} // namespace uking::action

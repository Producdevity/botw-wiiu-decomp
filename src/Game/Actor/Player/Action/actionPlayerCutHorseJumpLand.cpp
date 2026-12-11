// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutHorseJumpLand.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct CutHorseLandPlayerView {
    BOTW_PAD(0x00, 0x854);
    be<u32> mFlags854{};
    BOTW_PAD(0x858, 0x8dc - 0x858);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x1ae4 - 0x8e0);
    be<f32> mSpeedA{};
    be<f32> mSpeedB{};
};
BOTW_CHECK_OFFSET(CutHorseLandPlayerView, mFlags854, 0x854);
BOTW_CHECK_OFFSET(CutHorseLandPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(CutHorseLandPlayerView, mSpeedA, 0x1ae4);
BOTW_CHECK_OFFSET(CutHorseLandPlayerView, mSpeedB, 0x1ae8);

} // namespace

void PlayerCutHorseJumpLand::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<CutHorseLandPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 1u;
    const auto* val = detail::vcallAt<const be<s32>*>(detail::ptrOf(mActor), 0xe8, 0x2bc);
    const f32 blend = detail::readGlobal<f32>(0x101ca80cu);
    if (val != nullptr && static_cast<s32>(*val) <= 0) {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101ca814u),
                              1u, blend);
    } else {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101ca820u),
                              1u, blend);
    }
    const f32 spd = detail::readGlobal<f32>(0x101ca810u);
    player = reinterpret_cast<CutHorseLandPlayerView*>(detail::ptrOf(mActor));
    player->mSpeedA = spd;
    player->mSpeedB = spd;
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    player = reinterpret_cast<CutHorseLandPlayerView*>(detail::ptrOf(mActor));
    player->mFlags854 = static_cast<u32>(player->mFlags854) | 1u;
}

bool PlayerCutHorseJumpLand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe98u, 0x10490f0cu, 0x101ca7fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ca7ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ca7dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ca7ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ca7bcu>>(type);
}

BOTW_EXPORT(0x02c6f754, &PlayerCutHorseJumpLand::enter_);
BOTW_EXPORT(0x02c6fc4c, &PlayerCutHorseJumpLand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c6fd8c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c6f6f0,
            &constructActionWithPad<PlayerCutHorseJumpLand, 0x101ca848u, 0x02c6430cu, 0x4u>);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHorseGetOff.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct HorseGetOffPlayerView {
    BOTW_PAD(0x00, 0x840);
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x8dc - 0x844);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x12a9 - 0x8e0);
    be<u8> mStateFlagB{};
    BOTW_PAD(0x12aa, 0x12fc - 0x12aa);
    be<f32> mTimerA{};
    be<f32> mTimerB{};
    be<f32> mTimerC{};
};
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mStateFlagB, 0x12a9);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mTimerA, 0x12fc);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mTimerB, 0x1300);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mTimerC, 0x1304);

} // namespace

void PlayerHorseGetOff::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x00200002u;
    player->mFlags840 = static_cast<u32>(player->mFlags840) | 2u;
    botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
    const f32 blend = detail::readGlobal<f32>(0x101d0fbcu);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d0fc4u), 1u,
                          blend);
    if (void* obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); obj != nullptr) {
        botw::GuestLocal<be<u32>> flag;
        *flag = 3u;
        botw::abi::call<void>(0x0344a898u, obj, flag.ptr());
    }
    mGetOffState = 0u;
    player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
    player->mStateFlagB = 1;
    const f32 val = detail::readGlobal<f32>(0x101d0fc0u);
    player->mTimerC = blend;
    player->mTimerB = val;
    player->mTimerA = val;
}

void PlayerHorseGetOff::loadParams_() { getStaticParam(&mSideFallSpeed_s, "SideFallSpeed"); }

bool PlayerHorseGetOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff50u, 0x10490ff0u, 0x101d0facu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d0f9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d0f7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d0f6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d0f5cu>>(type);
}

bool PlayerHorseGetOff::isChangeable() const { return false; }

BOTW_EXPORT(0x02c9b378, &PlayerHorseGetOff::enter_);
BOTW_EXPORT(0x02c9c45c, &PlayerHorseGetOff::loadParams_);

BOTW_EXPORT(0x02c9c7e4, &PlayerHorseGetOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c9c924, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c9c978, &PlayerHorseGetOff::isChangeable);

} // namespace uking::action

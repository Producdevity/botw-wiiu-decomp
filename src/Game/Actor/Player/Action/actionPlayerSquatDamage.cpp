// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSquatDamage.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct SquatDamagePlayerView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mSub388{};
    BOTW_PAD(0x38c, 0x8dc - 0x38c);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x1700 - 0x8e0);
    be<u32> mDamageParam{};
    be<u32> mDamageParam2{};
    BOTW_PAD(0x1708, 0x1ae4 - 0x1708);
    be<f32> mSpeedA{};
    be<f32> mSpeedB{};
};
BOTW_CHECK_OFFSET(SquatDamagePlayerView, mSub388, 0x388);
BOTW_CHECK_OFFSET(SquatDamagePlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(SquatDamagePlayerView, mDamageParam, 0x1700);
BOTW_CHECK_OFFSET(SquatDamagePlayerView, mDamageParam2, 0x1704);
BOTW_CHECK_OFFSET(SquatDamagePlayerView, mSpeedA, 0x1ae4);
BOTW_CHECK_OFFSET(SquatDamagePlayerView, mSpeedB, 0x1ae8);

} // namespace

void PlayerSquatDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<SquatDamagePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x80000004u;
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d8c9cu), 1u,
                          detail::readGlobal<f32>(0x101d8c94u));
    player = reinterpret_cast<SquatDamagePlayerView*>(detail::ptrOf(mActor));
    const f32 spd = detail::readGlobal<f32>(0x101d8c98u);
    player->mSpeedA = spd;
    player->mSpeedB = spd;
    if (void* obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); obj != nullptr) {
        player = reinterpret_cast<SquatDamagePlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0344a830u, obj, static_cast<u32>(player->mDamageParam2));
    }
    player = reinterpret_cast<SquatDamagePlayerView*>(detail::ptrOf(mActor));
    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 1u);
}

void PlayerSquatDamage::leave_() {
    void* obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (obj != nullptr) {
        auto* player = reinterpret_cast<SquatDamagePlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0344a830u, obj, static_cast<u32>(player->mDamageParam));
    }
    auto* player = reinterpret_cast<SquatDamagePlayerView*>(detail::ptrOf(mActor));
    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 0u);
}

bool PlayerSquatDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490030u, 0x104910ccu, 0x101d8c84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8c74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8c64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8c54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8c44u>>(type);
}

void PlayerSquatDamage::calc_() {
    botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
    detail::vcallAt<void>(this, 0xc, 0x104);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

bool PlayerSquatDamage::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cd76b8, &PlayerSquatDamage::enter_);
BOTW_EXPORT(0x02cd7780, &PlayerSquatDamage::calc_);
BOTW_EXPORT(0x02cd77cc, &PlayerSquatDamage::leave_);
BOTW_EXPORT(0x02cd7c9c, &PlayerSquatDamage::isChangeable);
BOTW_EXPORT(0x02cd7b08, &PlayerSquatDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd7c48, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd7654, &constructActionWithPad<PlayerSquatDamage, 0x101d8cb8u, 0x02c6430cu, 0x4u>);

} // namespace uking::action

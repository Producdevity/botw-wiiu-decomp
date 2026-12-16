// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHorseJump.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct HorseJumpPlayerView {
    BOTW_PAD(0x00, 0x840);
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x8dc - 0x844);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x900 - 0x8e8);
    be<u8> mFlag900{};
    BOTW_PAD(0x901, 0x1298 - 0x901);
    gptr<void> mSub1298{};
    BOTW_PAD(0x129c, 0x12fc - 0x129c);
    be<f32> mTimer12fc{};
    be<f32> mTimer1300{};
    be<f32> mTimer1304{};
    BOTW_PAD(0x1308, 0x1694 - 0x1308);
    be<u32> mMoveDir{};
    BOTW_PAD(0x1698, 0x18ec - 0x1698);
    be<f32> mTimer18ec{};
    be<f32> mTimer18f0{};
    be<f32> mTimer18f4{};
};
BOTW_CHECK_OFFSET(HorseJumpPlayerView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(HorseJumpPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(HorseJumpPlayerView, mFlag900, 0x900);
BOTW_CHECK_OFFSET(HorseJumpPlayerView, mSub1298, 0x1298);
BOTW_CHECK_OFFSET(HorseJumpPlayerView, mTimer12fc, 0x12fc);
BOTW_CHECK_OFFSET(HorseJumpPlayerView, mMoveDir, 0x1694);
BOTW_CHECK_OFFSET(HorseJumpPlayerView, mTimer18ec, 0x18ec);

} // namespace

void PlayerHorseJump::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<HorseJumpPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x18000000u;
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x4u;
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x00080000u;
    player->mFlags840 = static_cast<u32>(player->mFlags840) | 0x2u;

    player = reinterpret_cast<HorseJumpPlayerView*>(detail::ptrOf(mActor));
    bool use_aim = false;
    if (botw::abi::call<u32>(0x02de4280u, detail::ptrOf(player->mSub1298), 13u) != 0u &&
        detail::vcallAt<u32>(player, 0xe8, 0x654) == 0u &&
        (static_cast<u32>(player->mFlags840) & 0x2000u) == 0u &&
        detail::vcallAt<u32>(player, 0xe8, 0x594) == 0u && static_cast<u8>(player->mFlag900) != 0) {
        use_aim = true;
    }

    botw::GuestLocal<be<u32>> dir{};
    if (use_aim)
        botw::abi::call<void>(0x02d4c820u, detail::ptrOf(mActor), dir.ptr());
    else
        botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), dir.ptr());

    player = reinterpret_cast<HorseJumpPlayerView*>(detail::ptrOf(mActor));
    player->mMoveDir = static_cast<u32>(*dir);

    const f32 blend = detail::readGlobal<f32>(0x101d12f8u);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d1304u), 1u,
                          blend);
    botw::abi::call<void>(0x02c9d010u, this);

    const f32 t1 = detail::readGlobal<f32>(0x101d12fcu);
    const f32 t2 = detail::readGlobal<f32>(0x101d1300u);
    player = reinterpret_cast<HorseJumpPlayerView*>(detail::ptrOf(mActor));
    player->mTimer1304 = blend;
    player->mTimer1300 = t1;
    player->mTimer12fc = t1;
    player->mTimer18ec = t2;
    player->mTimer18f0 = t2;
    player->mTimer18f4 = blend;
}

void PlayerHorseJump::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mJumpSpeedF2_s, "JumpSpeedF2");
    getStaticParam(&mJumpSpeedF3_s, "JumpSpeedF3");
    getStaticParam(&mJumpSpeedF4_s, "JumpSpeedF4");
    getStaticParam(&mJumpMaxSpeedF_s, "JumpMaxSpeedF");
    getStaticParam(&mAimDistOffset_s, "AimDistOffset");
    getDynamicParam(&mJumpGear_d, "JumpGear");
    getDynamicParam(&mIsLargeHorse_d, "IsLargeHorse");
}

bool PlayerHorseJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff58u, 0x10490ff8u, 0x101d12e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d12d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d12c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d12b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d12a0u>>(type);
}

bool PlayerHorseJump::isChangeable() const { return true; }

bool PlayerHorseJump::isFinished() const {
    u32 res_1 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
    if (res_1 != 0) {
        return true;
    }
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mActor), 0x1b80);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mActor), 0x123c);
    if (!(fval_3 < (fval_2 - 0.5f))) {
        return false;
    }
    return true;
}

void PlayerHorseJump::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x840);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x840, static_cast<u32>((val_1 & 0xfffffffdu)));
}

BOTW_EXPORT(0x02c9cf9c, &PlayerHorseJump::isFinished);
BOTW_EXPORT(0x02c9d364, &PlayerHorseJump::enter_);
BOTW_EXPORT(0x02c9d90c, &PlayerHorseJump::leave_);
BOTW_EXPORT(0x02c9d920, &PlayerHorseJump::loadParams_);

BOTW_EXPORT(0x02c9e2c8, &PlayerHorseJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c9e408, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c9e45c, &PlayerHorseJump::isChangeable);

} // namespace uking::action

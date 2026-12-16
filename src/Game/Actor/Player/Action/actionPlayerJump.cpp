// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerJump.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct JumpPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x840 - 0x398);
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x8dc - 0x844);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    be<u32> mFlags8e8{};
    BOTW_PAD(0x8ec, 0x12a8 - 0x8ec);
    be<u8> mFlag12a8{};
    be<u8> mFlag12a9{};
    be<u8> mFlag12aa{};
    be<u8> mFlag12ab{};
    BOTW_PAD(0x12ac, 0x1694 - 0x12ac);
    be<u32> mMoveDir{};
    BOTW_PAD(0x1698, 0x08);
    be<u32> mAngle16a0{};
    BOTW_PAD(0x16a4, 0x16dc - 0x16a4);
    be<s32> mField16dc{};
    BOTW_PAD(0x16e0, 0x18ec - 0x16e0);
    be<f32> mTimer18ec{};
    be<f32> mTimer18f0{};
    be<f32> mTimer18f4{};
    BOTW_PAD(0x18f8, 0x19d0 - 0x18f8);
    be<f32> mField19d0{};
    BOTW_PAD(0x19d4, 0x1ac4 - 0x19d4);
    be<f32> mField1ac4{};
};
BOTW_CHECK_OFFSET(JumpPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(JumpPlayerView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(JumpPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(JumpPlayerView, mFlag12a8, 0x12a8);
BOTW_CHECK_OFFSET(JumpPlayerView, mMoveDir, 0x1694);
BOTW_CHECK_OFFSET(JumpPlayerView, mAngle16a0, 0x16a0);
BOTW_CHECK_OFFSET(JumpPlayerView, mField16dc, 0x16dc);
BOTW_CHECK_OFFSET(JumpPlayerView, mTimer18ec, 0x18ec);
BOTW_CHECK_OFFSET(JumpPlayerView, mField19d0, 0x19d0);
BOTW_CHECK_OFFSET(JumpPlayerView, mField1ac4, 0x1ac4);

bool safeStringsEqual(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    const char* a = detail::ptrOf(lhs->mStringTop);
    detail::vcallAt<void>(rhs, 0x04, 0x1c);
    const char* b = detail::ptrOf(rhs->mStringTop);
    if (a == b)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

} // namespace

void PlayerJump::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* player = reinterpret_cast<JumpPlayerView*>(detail::ptrOf(mActor));
    player->mFlag12a9 = static_cast<u8>((static_cast<u32>(player->mFlags8e0) >> 17) & 1u);
    botw::abi::call<void>(0x02c64378u, this, params);

    player = reinterpret_cast<JumpPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x18000000u;
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x4u;
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x00380000u;
    if (static_cast<u8>(player->mFlag12a9) != 0)
        player->mFlags8e8 = static_cast<u32>(player->mFlags8e8) | 0x8u;
    player->mFlags840 = static_cast<u32>(player->mFlags840) | 0x00040000u;

    if (botw::abi::call<u32>(0x02da1f18u, detail::ptrOf(mActor)) != 0u) {
        player = reinterpret_cast<JumpPlayerView*>(detail::ptrOf(mActor));
        player->mFlags840 = static_cast<u32>(player->mFlags840) | 0x01000000u;
    }

    player = reinterpret_cast<JumpPlayerView*>(detail::ptrOf(mActor));
    bool use_stick_angle = false;
    {
        botw::GuestLocal<sead::SafeString> target1(
            reinterpret_cast<const char*>(detail::globalPtr(0x101d1e04u)));
        const auto* cur_as1 = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
        if (safeStringsEqual(cur_as1, target1.ptr())) {
            use_stick_angle = true;
        } else {
            player = reinterpret_cast<JumpPlayerView*>(detail::ptrOf(mActor));
            botw::GuestLocal<sead::SafeString> target2(
                reinterpret_cast<const char*>(detail::globalPtr(0x101d1e14u)));
            const auto* cur_as2 = botw::abi::call<const sead::SafeString*>(
                0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
            if (safeStringsEqual(cur_as2, target2.ptr()))
                use_stick_angle = true;
        }
    }

    player = reinterpret_cast<JumpPlayerView*>(detail::ptrOf(mActor));
    if (!use_stick_angle) {
        if (static_cast<f32>(player->mField1ac4) > detail::readGlobal<f32>(0x101d1df8u)) {
            botw::abi::call<void>(0x02d66930u, player, &player->mAngle16a0);
            player = reinterpret_cast<JumpPlayerView*>(detail::ptrOf(mActor));
            player->mMoveDir = static_cast<u32>(player->mAngle16a0);
        } else {
            botw::GuestLocal<be<u32>> dir{};
            botw::abi::call<void>(0x02d5a5d8u, player, dir.ptr());
            player->mMoveDir = static_cast<u32>(*dir);
        }
    }

    botw::abi::call<void>(0x02ca1890u, this);
    const f32 blend = detail::readGlobal<f32>(0x101d1de8u);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d1e0cu), 1u,
                          blend);
    botw::abi::call<void>(0x02ca1a20u, this);
    botw::abi::call<void>(0x02da33b0u, detail::ptrOf(mActor));

    player = reinterpret_cast<JumpPlayerView*>(detail::ptrOf(mActor));
    player->mFlag12a8 = 0;
    player->mFlag12aa = 1;
    player->mFlag12ab =
        (static_cast<f32>(player->mField19d0) > detail::readGlobal<f32>(0x101d1dfcu)) ? 1u : 0u;
    if (static_cast<s32>(player->mField16dc) == 68)
        player->mFlags840 = static_cast<u32>(player->mFlags840) | 0x00080000u;

    const f32 t = detail::readGlobal<f32>(0x101d1e00u);
    player->mTimer18f4 = blend;
    player->mTimer18ec = t;
    player->mTimer18f0 = t;
}

void PlayerJump::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpHeightAddByAngle_s, "JumpHeightAddByAngle");
    getStaticParam(&mJumpHeightAddBySpeed_s, "JumpHeightAddBySpeed");
    getStaticParam(&mJumpHeightMaxDecRateByWater_s, "JumpHeightMaxDecRateByWater");
    getStaticParam(&mIgnoreWaterHeight_s, "IgnoreWaterHeight");
    getStaticParam(&mEnergyJump_s, "EnergyJump");
    getStaticParam(&mEnergyDashJump_s, "EnergyDashJump");
    getStaticParam(&mEnergyUseDiam1_s, "EnergyUseDiam1");
    getStaticParam(&mEnergyUseDiam2_s, "EnergyUseDiam2");
    getStaticParam(&mEnergyUseDiam3_s, "EnergyUseDiam3");
}

bool PlayerJump::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff6cu, 0x1049100cu, 0x101d1da8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d1d98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d1d88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d1d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d1d68u>>(type);
}

bool PlayerJump::isChangeable() const { return true; }

bool PlayerJump::isFinished() const {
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

void PlayerJump::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x840);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x840, static_cast<u32>((val_1 & 0xfff7ffffu)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x840);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x840, static_cast<u32>((val_2 & 0xfeffffffu)));
}

BOTW_EXPORT(0x02ca181c, &PlayerJump::isFinished);
BOTW_EXPORT(0x02ca1cc8, &PlayerJump::enter_);
BOTW_EXPORT(0x02ca2408, &PlayerJump::leave_);
BOTW_EXPORT(0x02ca242c, &PlayerJump::loadParams_);

BOTW_EXPORT(0x02ca2858, &PlayerJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca2998, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02ca29ec, &PlayerJump::isChangeable);

} // namespace uking::action

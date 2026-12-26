// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGuardSlip.h"

#include "Game/Actor/Action/actionCommon.h"

#include <cmath>

namespace uking::action {

namespace {

struct GuardSlipPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x83c - 0x398);
    be<u32> mFlags83c{};
    BOTW_PAD(0x840, 0x8dc - 0x840);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x04);
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x12b8 - 0x8e8);
    be<f32> mDecSpeed{};
    BOTW_PAD(0x12bc, 0x1694 - 0x12bc);
    be<u32> mSlipDir{};
    BOTW_PAD(0x1698, 0x1ae4 - 0x1698);
    be<f32> mSpeed1ae4{};
    be<f32> mSpeed1ae8{};
    BOTW_PAD(0x1aec, 0x04);
    be<f32> mSpeed1af0{};
};
BOTW_CHECK_OFFSET(GuardSlipPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(GuardSlipPlayerView, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(GuardSlipPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(GuardSlipPlayerView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(GuardSlipPlayerView, mDecSpeed, 0x12b8);
BOTW_CHECK_OFFSET(GuardSlipPlayerView, mSlipDir, 0x1694);
BOTW_CHECK_OFFSET(GuardSlipPlayerView, mSpeed1ae4, 0x1ae4);
BOTW_CHECK_OFFSET(GuardSlipPlayerView, mSpeed1af0, 0x1af0);

} // namespace

bool PlayerGuardSlip::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff34u, 0x10490fd4u, 0x101d0080u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d0070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d0060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d0050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d0040u>>(type);
}

void PlayerGuardSlip::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<GuardSlipPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x08000000u;
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x04000000u;

    if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) == 0u) {
        player = reinterpret_cast<GuardSlipPlayerView*>(detail::ptrOf(mActor));
        player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x2u;
    }

    player = reinterpret_cast<GuardSlipPlayerView*>(detail::ptrOf(mActor));
    if ((static_cast<u32>(player->mFlags83c) & 0x8u) == 0u &&
        botw::abi::call<u32>(0x02d955e8u, detail::ptrOf(mActor)) != 0u) {
        botw::abi::call<void>(0x02d98a3cu, detail::ptrOf(mActor));
    }

    f32 slip_speed = detail::readGlobal<f32>(0x101d0090u);
    player = reinterpret_cast<GuardSlipPlayerView*>(detail::ptrOf(mActor));
    player->mDecSpeed = slip_speed;

    if (void* dmg = botw::abi::call<void*>(0x02b62bc8u, detail::ptrOf(mActor)); dmg != nullptr) {
        const s32 power = detail::vcallAt<s32>(dmg, 0x1c, 0x2c);
        const u32 kind = detail::vcallAt<u32>(dmg, 0x1c, 0x3c);
        f32 base_spd = 0.0f;
        f32 add_spd = 0.0f;
        f32 max_spd = 0.0f;
        f32 dec_spd = 0.0f;
        switch (kind) {
        case 0u:
            base_spd = static_cast<f32>(*detail::ptrOf(mBaseInitSpeedNSword_s));
            add_spd = static_cast<f32>(*detail::ptrOf(mAddSpeedNSword_s));
            max_spd = static_cast<f32>(*detail::ptrOf(mMaxSpeedNSword_s));
            dec_spd = static_cast<f32>(*detail::ptrOf(mDecSpeedNSword_s));
            break;
        case 1u:
            base_spd = static_cast<f32>(*detail::ptrOf(mBaseInitSpeedLSword_s));
            add_spd = static_cast<f32>(*detail::ptrOf(mAddSpeedLSword_s));
            max_spd = static_cast<f32>(*detail::ptrOf(mMaxSpeedLSword_s));
            dec_spd = static_cast<f32>(*detail::ptrOf(mDecSpeedLSword_s));
            break;
        case 2u:
            base_spd = static_cast<f32>(*detail::ptrOf(mBaseInitSpeedSpear_s));
            add_spd = static_cast<f32>(*detail::ptrOf(mAddSpeedSpear_s));
            max_spd = static_cast<f32>(*detail::ptrOf(mMaxSpeedSpear_s));
            dec_spd = static_cast<f32>(*detail::ptrOf(mDecSpeedSpear_s));
            break;
        default:
            base_spd = static_cast<f32>(*detail::ptrOf(mBaseInitSpeedOther_s));
            add_spd = static_cast<f32>(*detail::ptrOf(mAddSpeedOther_s));
            max_spd = static_cast<f32>(*detail::ptrOf(mMaxSpeedOther_s));
            dec_spd = static_cast<f32>(*detail::ptrOf(mDecSpeedOther_s));
            break;
        }
        slip_speed = std::fma(static_cast<f32>(power), add_spd, base_spd);
        if (slip_speed > max_spd)
            slip_speed = max_spd;
        player = reinterpret_cast<GuardSlipPlayerView*>(detail::ptrOf(mActor));
        player->mDecSpeed = dec_spd;
    }

    player = reinterpret_cast<GuardSlipPlayerView*>(detail::ptrOf(mActor));
    player->mSpeed1af0 = slip_speed;
    player->mSpeed1ae4 = slip_speed;
    player->mSpeed1ae8 = slip_speed;

    botw::GuestLocal<be<u32>> dir{};
    botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), dir.ptr());
    player = reinterpret_cast<GuardSlipPlayerView*>(detail::ptrOf(mActor));
    player->mSlipDir =
        (static_cast<u32>(*dir) + 0x80000000u) & detail::readGlobal<u32>(0x1031c9f4u);

    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d00a4u), 1u,
                          detail::readGlobal<f32>(0x101d00a0u));
}

void PlayerGuardSlip::loadParams_() {
    getStaticParam(&mBaseInitSpeedNSword_s, "BaseInitSpeedNSword");
    getStaticParam(&mBaseInitSpeedLSword_s, "BaseInitSpeedLSword");
    getStaticParam(&mBaseInitSpeedSpear_s, "BaseInitSpeedSpear");
    getStaticParam(&mBaseInitSpeedOther_s, "BaseInitSpeedOther");
    getStaticParam(&mAddSpeedNSword_s, "AddSpeedNSword");
    getStaticParam(&mAddSpeedLSword_s, "AddSpeedLSword");
    getStaticParam(&mAddSpeedSpear_s, "AddSpeedSpear");
    getStaticParam(&mAddSpeedOther_s, "AddSpeedOther");
    getStaticParam(&mMaxSpeedNSword_s, "MaxSpeedNSword");
    getStaticParam(&mMaxSpeedLSword_s, "MaxSpeedLSword");
    getStaticParam(&mMaxSpeedSpear_s, "MaxSpeedSpear");
    getStaticParam(&mMaxSpeedOther_s, "MaxSpeedOther");
    getStaticParam(&mDecSpeedNSword_s, "DecSpeedNSword");
    getStaticParam(&mDecSpeedLSword_s, "DecSpeedLSword");
    getStaticParam(&mDecSpeedSpear_s, "DecSpeedSpear");
    getStaticParam(&mDecSpeedOther_s, "DecSpeedOther");
}

bool PlayerGuardSlip::isChangeable() const { return static_cast<u8>(mChangeable) != 0; }

BOTW_EXPORT(0x02c94c0c, &PlayerGuardSlip::enter_);
BOTW_EXPORT(0x02c95890, &PlayerGuardSlip::isChangeable);
BOTW_EXPORT(0x02c95204, &PlayerGuardSlip::loadParams_);
BOTW_EXPORT(0x02c956fc, &PlayerGuardSlip::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c9583c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

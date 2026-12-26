// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerMiddleDamage.h"

#include "Game/Actor/Action/actionCommon.h"

#include <cmath>

namespace uking::action {

namespace {

struct MiddleDamageMatrix34 {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(MiddleDamageMatrix34, 0x30);

struct MiddleDamagePlayerView {
    BOTW_PAD(0x00, 0x854);
    be<u32> mFlags854{};
    BOTW_PAD(0x858, 0x8dc - 0x858);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    BOTW_PAD(0x8e4, 0x12b8 - 0x8e4);
    be<f32> mDecSpeed{};
    BOTW_PAD(0x12bc, 0x1568 - 0x12bc);
    u8 mField1568[0x0c]{};
    BOTW_PAD(0x1574, 0x1ae4 - 0x1574);
    be<f32> mSpeed1ae4{};
    be<f32> mSpeed1ae8{};
    BOTW_PAD(0x1aec, 0x04);
    be<f32> mSpeed1af0{};
};
BOTW_CHECK_OFFSET(MiddleDamagePlayerView, mFlags854, 0x854);
BOTW_CHECK_OFFSET(MiddleDamagePlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(MiddleDamagePlayerView, mDecSpeed, 0x12b8);
BOTW_CHECK_OFFSET(MiddleDamagePlayerView, mField1568, 0x1568);
BOTW_CHECK_OFFSET(MiddleDamagePlayerView, mSpeed1ae4, 0x1ae4);
BOTW_CHECK_OFFSET(MiddleDamagePlayerView, mSpeed1af0, 0x1af0);

} // namespace

void PlayerMiddleDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* player = reinterpret_cast<MiddleDamagePlayerView*>(detail::ptrOf(mActor));
    if ((static_cast<u32>(player->mFlags8dc) & 0x00080000u) != 0u) {
        botw::GuestLocal<MiddleDamageMatrix34> mtx{};
        if (void* body = botw::abi::call<void*>(0x037966a8u, player); body != nullptr)
            botw::abi::call<void>(0x0344e6a0u, body, mtx.ptr());
        player = reinterpret_cast<MiddleDamagePlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x03c6fe5cu, mtx.ptr(), player->mField1568);
    }

    botw::abi::call<void>(0x02c64378u, this, params);
    player = reinterpret_cast<MiddleDamagePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x80000000u;
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x82u;
    player->mFlags854 = static_cast<u32>(player->mFlags854) | 0x2000u;

    if (botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor)) == 0u) {
        player = reinterpret_cast<MiddleDamagePlayerView*>(detail::ptrOf(mActor));
        player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x100u;
    }

    f32 slip_speed = detail::readGlobal<f32>(0x101d4744u);
    player = reinterpret_cast<MiddleDamagePlayerView*>(detail::ptrOf(mActor));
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
        player = reinterpret_cast<MiddleDamagePlayerView*>(detail::ptrOf(mActor));
        player->mDecSpeed = dec_spd;
    }

    player = reinterpret_cast<MiddleDamagePlayerView*>(detail::ptrOf(mActor));
    player->mSpeed1af0 = slip_speed;
    player->mSpeed1ae4 = slip_speed;
    player->mSpeed1ae8 = slip_speed;

    botw::abi::call<void>(0x02d8f680u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d4754u), 1u,
                          detail::readGlobal<f32>(0x101d4750u));
    botw::GuestLocal<be<u32>> zero(0u);
    botw::abi::call<void>(0x02daa580u, detail::readGlobalPtr(0x10463fe8u), zero.ptr(), 1u);
}

bool PlayerMiddleDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffb8u, 0x10491058u, 0x101d4548u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d4538u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d4528u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d4518u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d4508u>>(type);
}

void PlayerMiddleDamage::loadParams_() {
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

bool PlayerMiddleDamage::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cb1ee0, &PlayerMiddleDamage::enter_);
BOTW_EXPORT(0x02cb3090, &PlayerMiddleDamage::isChangeable);
BOTW_EXPORT(0x02cb2280, &PlayerMiddleDamage::loadParams_);
BOTW_EXPORT(0x02cb2efc, &PlayerMiddleDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cb303c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

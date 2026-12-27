// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutHorseJump.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Player/playerHelpers.h"

namespace uking::action {

namespace {

struct CutHorseFallAttackArg {
    be<s32> mField00{};
    be<u32> mField04{};
    be<u32> mPosX{};
    be<u32> mPosY{};
    be<u32> mPosZ{};
    be<u32> mVelX{};
    be<u32> mVelY{};
    be<u32> mVelZ{};
    u8 mLink20[0x0c]{};
    be<u32> mScale2c{};
    be<f32> mRadius{};
    be<s32> mField34{};
    u8 mField38{};
    u8 mPad39[0x03]{};
    be<u32> mField3c{};
};
BOTW_CHECK_SIZE(CutHorseFallAttackArg, 0x40);

void initSafeStringPair(sead::SafeString* out, u32 str_addr, u32 vtbl_addr) {
    detail::writeField<u32>(out, 0x0, detail::readGlobal<u32>(str_addr));
    detail::writeField<u32>(out, 0x4, detail::readGlobal<u32>(vtbl_addr));
}

} // namespace

void PlayerCutHorseJump::calc_() {
    void* player = detail::ptrOf(mActor);
    if (detail::readField<u8>(player, 0xfc4) != 0u) {
        if (botw::abi::call<u32>(0x02d82148u, player) == 0u)
            detail::writeField<u8>(detail::ptrOf(mActor), 0xfc4, 0u);
        player = detail::ptrOf(mActor);
    }

    if (detail::readField<u32>(player, 0x1694) != detail::readField<u32>(player, 0x12ec)) {
        botw::GuestLocal<be<u32>> target_dir{};
        *target_dir = detail::readGlobal<u32>(0x101ca568u);
        botw::abi::call<void>(0x037945e8u, detail::fieldPtr(player, 0x1ae4), target_dir.ptr(),
                              detail::readGlobal<f32>(0x101ca56cu));
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));

    player = detail::ptrOf(mActor);
    if (detail::readField<u8>(player, 0x16eb) == 0u) {
        const u8 res = botw::abi::call<u8>(0x02da3414u, player);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x16eb, res);
        player = detail::ptrOf(mActor);
    }

    const f32 c_zero = detail::readGlobal<f32>(0x101ca570u);
    if (detail::readField<f32>(player, 0x12fc) > c_zero) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(player, 0x12fc));
    } else if (botw::abi::call<u32>(0x02d82148u, player) == 0u) {
        mChangeableFlag = 1u;
    }

    const f32 c_one = detail::readGlobal<f32>(0x101ca574u);
    const u32 c_one_bits = detail::readGlobal<u32>(0x101ca574u);
    player = detail::ptrOf(mActor);

    if (detail::readField<u8>(player, 0x12a8) != 0u) {
        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(player, 0x394), 0u, 0u) != 0u) {
            setFinished();
            return;
        }
        botw::GuestLocal<sead::SafeString> key_2{};
        initSafeStringPair(key_2.ptr(), 0x101ca4c0u, 0x101ca4c4u);
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 2u, 0u,
                                 0u, 0u, key_2.ptr(), 1u) != 0u) {
            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x8dc,
                                    detail::readField<u32>(player, 0x8dc) | 0x08000000u);
            mChangeableFlag = 1u;
        }
    } else if (botw::abi::call<u32>(0x02d82148u, player) != 0u) {
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) & ~2u);
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 1u);

        const auto* life_ptr = detail::vcallAt<const be<s32>*>(detail::ptrOf(mActor), 0xe8, 0x2bc);
        const f32 blend = detail::readGlobal<f32>(0x101ca550u);
        if (life_ptr == nullptr || static_cast<s32>(*life_ptr) > 0) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101ca58cu), 1u, blend);
        } else {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101ca580u), 1u, blend);
        }

        const u32 spd_zero_bits = detail::readGlobal<u32>(0x101ca578u);
        const f32 spd_zero = detail::readGlobal<f32>(0x101ca578u);
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x1ae4, spd_zero_bits);
        detail::writeField<u32>(player, 0x1ae8, spd_zero_bits);
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x854, detail::readField<u32>(player, 0x854) | 1u);
        player = detail::ptrOf(mActor);
        detail::writeField<u8>(player, 0x12a8, 1u);
        mChangeableFlag = 0u;

        player = detail::ptrOf(mActor);
        const f32 fall_height =
            detail::readField<f32>(player, 0x1af8) - detail::readField<f32>(player, 0x123c);
        if (fall_height > static_cast<f32>(*mFallSpAttackHeight_s)) {
            botw::GuestLocal<sead::Vector3f> pos{};
            const f32 check_dist = static_cast<f32>(*mFallSpAttackCheckUnderDist_s);
            if (botw::abi::call<u32>(0x02da4c3cu, player, pos.ptr(), check_dist) != 0u) {
                botw::GuestLocal<CutHorseFallAttackArg> attack_arg{};
                attack_arg->mField04 = 0u;
                detail::writeField<u32>(&*attack_arg, 0x08, spd_zero_bits);
                detail::writeField<u32>(&*attack_arg, 0x0c, spd_zero_bits);
                detail::writeField<u32>(&*attack_arg, 0x10, spd_zero_bits);
                detail::writeField<u32>(&*attack_arg, 0x14, spd_zero_bits);
                detail::writeField<u32>(&*attack_arg, 0x18, spd_zero_bits);
                detail::writeField<u32>(&*attack_arg, 0x1c, spd_zero_bits);
                botw::abi::call<void>(0x0378dca0u, attack_arg->mLink20);
                attack_arg->mField38 = 0u;
                detail::writeField<u32>(&*attack_arg, 0x08, detail::readField<u32>(pos.ptr(), 0x0));
                detail::writeField<u32>(&*attack_arg, 0x0c, detail::readField<u32>(pos.ptr(), 0x4));
                detail::writeField<u32>(&*attack_arg, 0x10, detail::readField<u32>(pos.ptr(), 0x8));
                attack_arg->mField3c = 0u;
                attack_arg->mField00 = 8;
                attack_arg->mScale2c = c_one_bits;
                attack_arg->mField34 = -1;
                detail::writeField<f32>(&*attack_arg, 0x30, spd_zero);

                const f32 base_height =
                    detail::readField<f32>(detail::ptrOf(mFallSpAttackHeight_s), 0x0);
                const f32 min_radius =
                    detail::readField<f32>(detail::ptrOf(mFallSpAttackRadiusMin_s), 0x0);
                const f32 radius_add =
                    detail::readField<f32>(detail::ptrOf(mFallSpAttackRadiusAdd_s), 0x0);
                const f32 max_radius =
                    detail::readField<f32>(detail::ptrOf(mFallSpAttackRadiusMax_s), 0x0);
                f32 radius = std::fmaf(fall_height - base_height, radius_add, min_radius);
                if (radius > max_radius) {
                    radius = max_radius;
                } else if (radius < min_radius) {
                    radius = min_radius;
                }

                player = detail::ptrOf(mActor);
                if (detail::readField<s32>(player, 0x914) == 1) {
                    radius +=
                        detail::readField<f32>(detail::ptrOf(mFallSpAttackRadiusAddLSword_s), 0x0);
                }
                const f32 large_radius =
                    detail::readField<f32>(detail::ptrOf(mFallSpLargeAttackRadius_s), 0x0);
                if (radius >= large_radius) {
                    attack_arg->mField04 = 2u;
                    const f32 p_min = detail::readField<f32>(detail::ptrOf(mRumblePowerMin_s), 0x0);
                    const f32 p_max = detail::readField<f32>(detail::ptrOf(mRumblePowerMax_s), 0x0);
                    const f32 power =
                        std::fmaf((radius - large_radius) / (max_radius - large_radius),
                                  p_max - p_min, p_min);
                    const f32 rumble_scale = detail::readGlobal<f32>(0x101ca57cu);
                    const u32 rumble_type =
                        detail::readField<u32>(detail::ptrOf(mRumbleType_s), 0x0);
                    botw::abi::call<void>(0x02b7a5bcu, rumble_type, pos.ptr(), 2u, 0u,
                                          detail::globalPtr(0x10549de8u), 1u, power, rumble_scale);
                }
                attack_arg->mRadius = radius;
                player = detail::ptrOf(mActor);
                const u32 slot = botw::abi::call<u32>(0x02da588cu, player);
                botw::abi::call<void>(0x0294caa0u, player, slot, attack_arg.ptr());
                botw::abi::call<void>(0x0378da14u, attack_arg->mLink20);
            }
        }
    }

    botw::GuestLocal<sead::SafeString> empty_str(sead::SafeString::fromGuestAddr(0x10263a00u));
    botw::GuestLocal<sead::SafeString> key_3_a{};
    initSafeStringPair(key_3_a.ptr(), 0x101ca4c0u, 0x101ca4c4u);
    if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 3u,
                             empty_str.ptr(), 0u, 0u, key_3_a.ptr(), 1u) != 0u) {
        botw::abi::call<void>(0x02da3470u, detail::ptrOf(mActor), empty_str.ptr());
        player = detail::ptrOf(mActor);
        const u32 slot = botw::abi::call<u32>(0x02da588cu, player);
        botw::GuestLocal<u8> flags_buf(0x10u);
        const f32 atk_rate = detail::readField<f32>(detail::ptrOf(mAttackRate_s), 0x0);
        botw::abi::call<void>(0x0294d2d4u, player, slot, 0x00020002u, empty_str.ptr(),
                              flags_buf.ptr(), 1u, atk_rate, c_one);
    } else {
        botw::GuestLocal<sead::SafeString> key_3_b{};
        initSafeStringPair(key_3_b.ptr(), 0x101ca4c8u, 0x101ca4ccu);
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 3u, 0u,
                                 0u, 0u, key_3_b.ptr(), 1u) != 0u) {
            player = detail::ptrOf(mActor);
            const u32 slot = botw::abi::call<u32>(0x02da588cu, player);
            botw::GuestLocal<player::WeaponAttackArg> arg{};
            arg->mField08 = c_one;
            arg->mField0c = c_one;
            botw::abi::call<void>(0x0294cbccu, player, slot, arg.ptr());
        }
    }

    if (botw::abi::call<u32>(0x02d72a38u, detail::ptrOf(mActor), 0u, 0u) != 0u)
        setFinished();
}

void PlayerCutHorseJump::loadParams_() {
    getStaticParam(&mAttackRate_s, "AttackRate");
    getStaticParam(&mFallSpAttackHeight_s, "FallSpAttackHeight");
    getStaticParam(&mFallSpAttackRadiusMin_s, "FallSpAttackRadiusMin");
    getStaticParam(&mFallSpAttackRadiusMax_s, "FallSpAttackRadiusMax");
    getStaticParam(&mFallSpAttackRadiusAdd_s, "FallSpAttackRadiusAdd");
    getStaticParam(&mFallSpAttackRadiusAddLSword_s, "FallSpAttackRadiusAddLSword");
    getStaticParam(&mFallSpAttackCheckUnderDist_s, "FallSpAttackCheckUnderDist");
    getStaticParam(&mFallSpLargeAttackRadius_s, "FallSpLargeAttackRadius");
    getStaticParam(&mRumbleType_s, "RumbleType");
    getStaticParam(&mRumblePowerMin_s, "RumblePowerMin");
    getStaticParam(&mRumblePowerMax_s, "RumblePowerMax");
    getStaticParam(&mParashawlInvalidTime_s, "ParashawlInvalidTime");
}

bool PlayerCutHorseJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe94u, 0x10490f08u, 0x101ca540u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ca530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ca4f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ca4e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ca4d0u>>(type);
}

bool PlayerCutHorseJump::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c6ea20, &PlayerCutHorseJump::calc_);
BOTW_EXPORT(0x02c6f6e8, &PlayerCutHorseJump::isChangeable);
BOTW_EXPORT(0x02c6f0dc, &PlayerCutHorseJump::loadParams_);

BOTW_EXPORT(0x02c6f554, &PlayerCutHorseJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c6f694, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

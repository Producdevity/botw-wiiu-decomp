// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutTurnLSword.h"

#include <bit>
#include <cmath>
#include <limits>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

constexpr u32 kOSGetCoreIdAddr = 0x04005070u;

struct CutTurnActorRefLocal {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(CutTurnActorRefLocal, 0x0c);

struct CutTurnEventPairLocal {
    be<u32> mFirst{};
    be<u32> mSecond{};
};
BOTW_CHECK_SIZE(CutTurnEventPairLocal, 0x08);

struct CutTurnVec3BitsLocal {
    be<u32> x{};
    be<u32> y{};
    be<u32> z{};
};
BOTW_CHECK_SIZE(CutTurnVec3BitsLocal, 0x0c);

struct CutTurnAttackInfoLocal {
    be<u32> mKind{};
    be<u32> mSubKind{};
    CutTurnVec3BitsLocal mPos{};
    CutTurnVec3BitsLocal mZeroVec{};
    u8 mHandle[0x0c]{};
    be<f32> mScale{};
    be<f32> mRadius{};
    be<u32> mTargetId{};
    u8 mFlag38{};
    u8 mPad39[3]{};
    be<u32> mReserved3c{};
};
BOTW_CHECK_SIZE(CutTurnAttackInfoLocal, 0x40);
BOTW_CHECK_OFFSET(CutTurnAttackInfoLocal, mHandle, 0x20);
BOTW_CHECK_OFFSET(CutTurnAttackInfoLocal, mRadius, 0x30);

struct CutTurnTrailParamLocal {
    be<u32> mField00{};
    be<f32> mField04{};
    be<f32> mField08{};
    be<f32> mField0c{};
    be<u32> mField10{};
    u8 mField14{};
    u8 mPad15[3]{};
    be<u32> mField18{};
    be<u32> mField1c{};
    be<f32> mField20{};
    be<u32> mField24{};
    u8 mField28{};
    u8 mPad29[3]{};
};
BOTW_CHECK_SIZE(CutTurnTrailParamLocal, 0x2c);

struct CutTurnActorTypeNode {
    static const sead::RuntimeTypeInfo::Interface* get() {
        return sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101cb510u>::get();
    }
};

f32 cutTurnInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    return static_cast<f32>(-std::fma(static_cast<f64>(static_cast<f32>(est * est)),
                                      static_cast<f64>(x), -static_cast<f64>(three))) *
           (static_cast<f32>(est) * half);
}

s32 cutTurnToS32(f32 x) {
    if (x >= 2147483648.0f)
        return std::numeric_limits<s32>::max();
    if (!(x > -2147483648.0f))
        return std::numeric_limits<s32>::min();
    return static_cast<s32>(x);
}

u32 cutTurnToU32(f32 x, f32 bias) {
    if (x < bias)
        return static_cast<u32>(cutTurnToS32(x));
    return static_cast<u32>(cutTurnToS32(x - bias)) + 0x80000000u;
}

f32 readCoreTableFloat() {
    void* mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(kOSGetCoreIdAddr);
    const u32 idx = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const u32 slot = (idx < 3u) ? idx : 0u;
    void* entry = detail::readPtr(mgr, 0xc0 + static_cast<s32>(slot * 4u));
    return detail::readField<f32>(entry, 0);
}

} // namespace

void PlayerCutTurnLSword::loadParams_() {
    getStaticParam(&mEnergyMove_s, "EnergyMove");
    getStaticParam(&mEnergyLastAttack_s, "EnergyLastAttack");
    getStaticParam(&mMaxSpeedF_s, "MaxSpeedF");
    getStaticParam(&mAccSpeed_s, "AccSpeed");
    getStaticParam(&mDecSpeed_s, "DecSpeed");
    getStaticParam(&mSpAttackRadiusMin_s, "SpAttackRadiusMin");
    getStaticParam(&mSpAttackRadiusMax_s, "SpAttackRadiusMax");
    getStaticParam(&mSpAttackRadiusAdd_s, "SpAttackRadiusAdd");
    getStaticParam(&mSpAttackCheckUnderDist_s, "SpAttackCheckUnderDist");
    getStaticParam(&mSpLargeAttackRadius_s, "SpLargeAttackRadius");
    getStaticParam(&mRumbleType_s, "RumbleType");
    getStaticParam(&mRumblePowerMin_s, "RumblePowerMin");
    getStaticParam(&mRumblePowerMax_s, "RumblePowerMax");
    getStaticParam(&mEnergyChargeStart_s, "EnergyChargeStart");
}

bool PlayerCutTurnLSword::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048feacu, 0x10490f28u, 0x101cb530u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cb520u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cb500u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cb4f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cb4e0u>>(type);
}

void PlayerCutTurnLSword::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_1 | 0x40u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_2 | 0x8000u)));
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_3 | 0x2000000u)));
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_4 | 0x80u)));
    u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_5 | 0x1000u)));
    u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_6 | 0x80000000u)));
    u32 res_7 = botw::abi::call<u32>(0x02d8f970u, detail::ptrOf(mActor));
    u32 val_8 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    if (res_7 == 0) {
        botw::abi::call<void>(0x03713120u, val_8, 0x42u, 0x21u, 0x1u, 0x0u);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, static_cast<u8>(0u));
        u16 val_9 = detail::readField<u16>(detail::ptrOf(mActor), 0x1e7c);
        if ((val_9 & 4u) == 0u) {
            botw::abi::call<void>(0x02da33b0u, detail::ptrOf(mActor));
            f32 fval_10 = detail::readField<f32>(detail::ptrOf(mMaxSpeedF_s), 0x0);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1af0, fval_10);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
            detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, 0.0f);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, 0.0f);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, 1.0f);
            f32 fres_11 = botw::abi::call<f32>(0x02d68074u, detail::ptrOf(mActor));
            detail::writeField<f32>(detail::ptrOf(mActor), 0xa10, fres_11);
            return;
        }
        detail::vcallAt<void>(detail::fieldPtr(detail::ptrOf(mActor), 0x1e7c), 0xc, 0x6c, 2u);
        botw::abi::call<void>(0x02da33b0u, detail::ptrOf(mActor));
        f32 fval_12 = detail::readField<f32>(detail::ptrOf(mMaxSpeedF_s), 0x0);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1af0, fval_12);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, 1.0f);
        f32 fres_13 = botw::abi::call<f32>(0x02d68074u, detail::ptrOf(mActor));
        detail::writeField<f32>(detail::ptrOf(mActor), 0xa10, fres_13);
        return;
    } else {
        botw::abi::call<void>(0x03713120u, val_8, 0x42u, 0x21u, 0x0u, 0x0u);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, static_cast<u8>(1u));
        u16 val_14 = detail::readField<u16>(detail::ptrOf(mActor), 0x1e7c);
        if ((val_14 & 4u) == 0u) {
            botw::abi::call<void>(0x02da33b0u, detail::ptrOf(mActor));
            f32 fval_15 = detail::readField<f32>(detail::ptrOf(mMaxSpeedF_s), 0x0);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1af0, fval_15);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
            detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, 0.0f);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, 0.0f);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, 1.0f);
            f32 fres_16 = botw::abi::call<f32>(0x02d68074u, detail::ptrOf(mActor));
            detail::writeField<f32>(detail::ptrOf(mActor), 0xa10, fres_16);
            return;
        }
        detail::vcallAt<void>(detail::fieldPtr(detail::ptrOf(mActor), 0x1e7c), 0xc, 0x6c, 2u);
        botw::abi::call<void>(0x02da33b0u, detail::ptrOf(mActor));
        f32 fval_17 = detail::readField<f32>(detail::ptrOf(mMaxSpeedF_s), 0x0);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1af0, fval_17);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, 1.0f);
        f32 fres_18 = botw::abi::call<f32>(0x02d68074u, detail::ptrOf(mActor));
        detail::writeField<f32>(detail::ptrOf(mActor), 0xa10, fres_18);
        return;
    }
}

void PlayerCutTurnLSword::calc_() {
    const u32 zero_bits = detail::readGlobal<u32>(0x101cb540u);
    const f32 zero = std::bit_cast<f32>(zero_bits);
    const f32 one = detail::readGlobal<f32>(0x101cb544u);
    const u32 blend_time_bits = detail::readGlobal<u32>(0x101cb54cu);
    const f32 blend_time = std::bit_cast<f32>(blend_time_bits);

    void* actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0x12a8) != 0u) {
        botw::abi::call<void>(0x02d4db2cu, actor, detail::fieldPtr(actor, 0x1694), 0xffffffffu,
                              0xffffffffu, blend_time);
        const void* vel = botw::abi::call<const void*>(
            0x0370eda4u, detail::readPtr(detail::ptrOf(mActor), 0x394));
        const f32 vx = detail::readField<f32>(vel, 0x0);
        const f32 vz = detail::readField<f32>(vel, 0x8);
        const f32 sq_len = std::fmaf(vx, vx, vz * vz);
        const f32 inv_len = (sq_len > zero)
                                ? cutTurnInvSqrt(sq_len, detail::readGlobal<f32>(0x101cb550u),
                                                 detail::readGlobal<f32>(0x101cb554u))
                                : zero;
        actor = detail::ptrOf(mActor);
        const f32 speed = (inv_len * sq_len) * detail::readField<f32>(actor, 0x12b8);
        detail::writeField<f32>(actor, 0x1ae4, speed);
        detail::writeField<f32>(actor, 0x1ae8, speed);

        botw::GuestLocal<CutTurnEventPairLocal> event_pair;
        event_pair->mFirst = detail::readGlobal<u32>(0x101cb4d0u);
        event_pair->mSecond = detail::readGlobal<u32>(0x101cb4d4u);
        const u32 hit =
            botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u,
                                 0u, 0u, event_pair.ptr(), 1u);
        if (hit != 0u) {
            botw::GuestLocal<CutTurnVec3BitsLocal> hit_pos;
            const f32 under_dist =
                detail::readField<f32>(detail::ptrOf(mSpAttackCheckUnderDist_s), 0);
            if (botw::abi::call<u32>(0x02da4c3cu, detail::ptrOf(mActor), hit_pos.ptr(),
                                     under_dist) != 0u) {
                botw::GuestLocal<CutTurnAttackInfoLocal> info;
                info->mKind = 0xffffffffu;
                info->mSubKind = 0u;
                info->mPos.x = zero_bits;
                info->mPos.y = zero_bits;
                info->mPos.z = zero_bits;
                info->mZeroVec.x = zero_bits;
                info->mZeroVec.y = zero_bits;
                info->mZeroVec.z = zero_bits;
                botw::abi::call<void>(0x0378dca0u, info->mHandle);
                info->mTargetId = 0xffffffffu;
                info->mPos.x = static_cast<u32>(hit_pos->x);
                info->mPos.y = static_cast<u32>(hit_pos->y);
                info->mPos.z = static_cast<u32>(hit_pos->z);
                info->mFlag38 = 0u;
                info->mReserved3c = 0u;
                info->mScale = one;
                info->mRadius = one;
                info->mKind = 8u;

                const f32 rad_min = detail::readField<f32>(detail::ptrOf(mSpAttackRadiusMin_s), 0);
                const f32 rad_add = detail::readField<f32>(detail::ptrOf(mSpAttackRadiusAdd_s), 0);
                const f32 rad_max = detail::readField<f32>(detail::ptrOf(mSpAttackRadiusMax_s), 0);
                const f32 large_rad =
                    detail::readField<f32>(detail::ptrOf(mSpLargeAttackRadius_s), 0);
                const f32 charge = detail::readField<f32>(detail::ptrOf(mActor), 0x12fc);

                f32 radius = std::fmaf(rad_add, charge, rad_min);
                if (radius > rad_max)
                    radius = rad_max;
                else if (radius < rad_min)
                    radius = rad_min;

                if (!(radius < large_rad)) {
                    info->mSubKind = 2u;
                    const f32 t = (radius - large_rad) / (rad_max - large_rad);
                    const f32 rumble_min =
                        detail::readField<f32>(detail::ptrOf(mRumblePowerMin_s), 0);
                    const f32 rumble_max =
                        detail::readField<f32>(detail::ptrOf(mRumblePowerMax_s), 0);
                    const f32 power = std::fmaf(t, rumble_max - rumble_min, rumble_min);
                    const u32 rumble_type = detail::readField<u32>(detail::ptrOf(mRumbleType_s), 0);
                    const f32 rumble_scale = detail::readGlobal<f32>(0x101cb558u);
                    botw::abi::call<void>(0x02b7a5bcu, rumble_type, hit_pos.ptr(), 2u, 0u,
                                          botw::global_ptr_at<u8, 0x10549de8u>(), 1u, power,
                                          rumble_scale);
                }

                info->mRadius = radius;
                actor = detail::ptrOf(mActor);
                const u32 action_id = botw::abi::call<u32>(0x02da588cu, actor);
                botw::abi::call<void>(0x0294caa0u, actor, action_id, info.ptr());
                botw::abi::call<void>(0x0378da14u, info->mHandle);
            }

            if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xa6c) != 0u &&
                botw::abi::call<u32>(0x02c75cd8u, this) != 0u) {
                botw::abi::call<void>(0x02d741a8u, detail::ptrOf(mActor));
            }
        }
        detail::vcallAt<void>(this, 0x0c, 0x104);
    } else {
        const f32 acc = detail::readField<f32>(detail::ptrOf(mAccSpeed_s), 0);
        const f32 dec = detail::readField<f32>(detail::ptrOf(mDecSpeed_s), 0);
        botw::abi::call<void>(0x02d69ed8u, actor, acc, dec);

        actor = detail::ptrOf(mActor);
        if (detail::readField<f32>(actor, 0x1ac4) > detail::readGlobal<f32>(0x101cb55cu)) {
            const f32 half = detail::readGlobal<f32>(0x101cb550u);
            const f32 damp_rate = detail::readGlobal<f32>(0x101e4390u) * half;
            const u32 raw_a = detail::readGlobal<u32>(0x101e4388u);
            const u32 raw_b = detail::readGlobal<u32>(0x101e438cu);
            const f64 bias_d = detail::readGlobal<f64>(0x101cb560u);
            const f32 base_a =
                static_cast<f32>(std::bit_cast<f64>((static_cast<u64>(0x43300000u) << 32) |
                                                    static_cast<u64>(raw_a ^ 0x80000000u)) -
                                 bias_d);
            const f32 base_b =
                static_cast<f32>(std::bit_cast<f64>((static_cast<u64>(0x43300000u) << 32) |
                                                    static_cast<u64>(raw_b ^ 0x80000000u)) -
                                 bias_d);

            const u32 core_first = botw::abi::call<u32>(kOSGetCoreIdAddr);
            (void)detail::readGlobal<u32>(0x1054aba0u + core_first * 4u);
            const u32 core_second = botw::abi::call<u32>(kOSGetCoreIdAddr);
            (void)detail::readGlobal<u32>(0x1054aba0u + core_second * 4u);

            const f32 clamped_a = (base_a >= 0.0f) ? base_a : zero;
            const f32 clamped_b = (base_b >= 0.0f) ? base_b : zero;
            const f32 remain = one - damp_rate;
            const f32 pow_result = botw::abi::call<f32>(0x0421067cu, remain, readCoreTableFloat());
            const f32 blend_factor = one - pow_result;

            const f32 u32_bias = detail::readGlobal<f32>(0x101cb568u);
            const f32 scaled_a = clamped_a * readCoreTableFloat();
            const u32 turn_a = cutTurnToU32(scaled_a, u32_bias);
            const f32 scaled_b = clamped_b * readCoreTableFloat();
            const u32 turn_b = cutTurnToU32(scaled_b, u32_bias);

            botw::abi::call<void>(0x037cd708u, detail::fieldPtr(actor, 0x1694),
                                  detail::readField<u32>(actor, 0x16a0), blend_factor, turn_a,
                                  turn_b);
            actor = detail::ptrOf(mActor);
        }

        void* anim_ctrl = botw::abi::call<void*>(0x0370edecu, detail::readPtr(actor, 0x394));
        botw::abi::call<void>(0x02d68564u, detail::ptrOf(mActor),
                              detail::readField<f32>(anim_ctrl, 0x04));

        actor = detail::ptrOf(mActor);
        const f32 move_scale = botw::abi::call<f32>(0x02d7372cu, actor);
        const f32 energy_move =
            detail::readField<f32>(detail::ptrOf(mEnergyMove_s), 0) * move_scale;
        botw::abi::call<void>(0x02d90a54u, actor, 0u, energy_move);

        bool finish_charge = false;
        if (botw::abi::call<u32>(0x02de4280u, detail::readPtr(detail::ptrOf(mActor), 0x1298), 3u) ==
                0u ||
            botw::abi::call<u32>(0x02d8f970u, detail::ptrOf(mActor)) != 0u) {
            finish_charge = true;
        } else if (detail::readField<u8>(detail::ptrOf(mActor), 0xfc4) != 0u) {
            finish_charge = true;
        }

        if (finish_charge) {
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 1u);
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) & ~0x1000u);
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x848, detail::readField<u32>(actor, 0x848) | 0x20u);
            actor = detail::ptrOf(mActor);
            const u32 side_flag = static_cast<u32>(detail::readField<u8>(actor, 0x12a9)) ^ 1u;
            botw::abi::call<void>(0x03713120u, detail::readPtr(actor, 0x394), 0x42u, 0x21u,
                                  side_flag, 0u);
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101cb56cu), 1u, blend_time);
            actor = detail::ptrOf(mActor);
            const f32 last_scale = botw::abi::call<f32>(0x02d7372cu, actor);
            const f32 energy_last =
                detail::readField<f32>(detail::ptrOf(mEnergyLastAttack_s), 0) * last_scale;
            botw::abi::call<void>(0x02d908b4u, actor, energy_last);
            actor = detail::ptrOf(mActor);
            const f32 speed_ratio = detail::readField<f32>(actor, 0x1ae4) /
                                    detail::readField<f32>(detail::ptrOf(mMaxSpeedF_s), 0);
            detail::writeField<f32>(actor, 0x12b8, speed_ratio);
            actor = detail::ptrOf(mActor);
            if (detail::readField<f32>(actor, 0x12b8) > one)
                detail::writeField<f32>(actor, 0x12b8, one);
        }

        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(detail::ptrOf(mActor), 0x12fc));

        if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xa6c) != 0u &&
            botw::abi::call<u32>(0x02c75cd8u, this) != 0u) {
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x850, detail::readField<u32>(actor, 0x850) | 0x40u);
            actor = detail::ptrOf(mActor);
            botw::GuestLocal<CutTurnActorRefLocal> target_ref;
            target_ref->mFlag0 = 0u;
            target_ref->mVal4 = 0u;
            target_ref->mFlag8 = 0u;

            void* link = detail::fieldPtr(actor, 0x2370);
            if (detail::readField<s32>(link, 0x04) == -1) {
                botw::abi::call<void>(0x031f9dc0u, target_ref.ptr(), nullptr);
                botw::abi::call<void>(0x031f9d70u, target_ref.ptr(), 2u);
            } else {
                void* base = detail::readPtr(link, 0x00);
                void* mgr = botw::abi::call<void*>(0x0378d87cu, base);
                void* linked =
                    botw::abi::call<void*>(0x0378d8dcu, base, detail::readField<s32>(link, 0x04),
                                           detail::readField<u8>(link, 0x08));
                u32 bound = 0u;
                if (linked != nullptr) {
                    const auto* actor_type = CutTurnActorTypeNode::get();
                    if (detail::vcallAt<u32>(linked, 0xe8, 0x0c, actor_type) == 0u)
                        linked = nullptr;
                    bound = botw::abi::call<u32>(0x031f9dc0u, target_ref.ptr(), linked);
                }
                if (mgr != nullptr)
                    botw::abi::call<void>(0x030bb69cu, mgr);
                if (bound != 0u && static_cast<u32>(target_ref->mVal4) != 0u &&
                    botw::abi::call<u32>(0x030e0f04u, target_ref.ptr()) != 0u) {
                    botw::abi::call<void>(0x030e0e24u, target_ref.ptr(),
                                          detail::fieldPtr(detail::ptrOf(mActor), 0x1f8), 0u, 0u,
                                          0u, 0u, 0u, 0xffffffffu);
                }
                botw::abi::call<void>(0x031f9d70u, target_ref.ptr(), 2u);
            }
        }
    }

    botw::GuestLocal<sead::SafeString> empty_key(sead::SafeString::fromGuestAddr(0x10263a00u));
    botw::GuestLocal<CutTurnEventPairLocal> check_a;
    check_a->mFirst = detail::readGlobal<u32>(0x101cb4d0u);
    check_a->mSecond = detail::readGlobal<u32>(0x101cb4d4u);
    bool trigger_event =
        botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 3u,
                             empty_key.ptr(), 0u, 0u, check_a.ptr(), 1u) != 0u;
    if (!trigger_event) {
        botw::GuestLocal<CutTurnEventPairLocal> check_b;
        check_b->mFirst = detail::readGlobal<u32>(0x101cb4c8u);
        check_b->mSecond = detail::readGlobal<u32>(0x101cb4ccu);
        trigger_event =
            botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x51u,
                                 empty_key.ptr(), 0u, 0u, check_b.ptr(), 1u) != 0u;
    }

    if (trigger_event) {
        botw::abi::call<void>(0x02da3470u, detail::ptrOf(mActor), empty_key.ptr());
        actor = detail::ptrOf(mActor);
        if (((detail::readField<u32>(actor, 0x840) >> 23) & 1u) == 0u) {
            botw::GuestLocal<u8> event_flag(static_cast<u8>(8u));
            if (detail::readField<u8>(actor, 0x12a8) != 0u)
                *event_flag = 24u;
            const u32 action_id = botw::abi::call<u32>(0x02da588cu, actor);
            const f32 rate = botw::abi::call<f32>(0x02d73724u, detail::ptrOf(mActor));
            botw::abi::call<void>(0x0294d2d4u, actor, action_id, 0u, empty_key.ptr(),
                                  event_flag.ptr(), 1u, rate, one);
        } else {
            const u32 action_id = botw::abi::call<u32>(0x02da588cu, actor);
            const f32 rate = botw::abi::call<f32>(0x02d73724u, detail::ptrOf(mActor));
            botw::abi::call<void>(0x0294d2d4u, actor, action_id, 0u, empty_key.ptr(), nullptr, 1u,
                                  rate, one);
        }
    } else {
        botw::GuestLocal<CutTurnEventPairLocal> check_c;
        check_c->mFirst = detail::readGlobal<u32>(0x101cb4d8u);
        check_c->mSecond = detail::readGlobal<u32>(0x101cb4dcu);
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 3u,
                                 nullptr, 0u, 0u, check_c.ptr(), 1u) != 0u) {
            actor = detail::ptrOf(mActor);
            const u32 action_id = botw::abi::call<u32>(0x02da588cu, actor);
            botw::GuestLocal<CutTurnTrailParamLocal> trail;
            trail->mField00 = 0u;
            trail->mField04 = one;
            trail->mField08 = one;
            trail->mField0c = one;
            trail->mField10 = 0xffffffffu;
            trail->mField14 = 0u;
            trail->mField18 = 1u;
            trail->mField1c = 1u;
            trail->mField20 = one;
            trail->mField24 = 1u;
            trail->mField28 = 0u;
            botw::abi::call<void>(0x0294cbccu, actor, action_id, trail.ptr());
        }
    }

    if (botw::abi::call<u32>(0x02c19940u, detail::ptrOf(mActor)) != 0u) {
        actor = detail::ptrOf(mActor);
        void* sub_a = detail::readPtr(detail::readPtr(actor, 0x39c), 0x78);
        const u32 idx_a = (detail::readField<u32>(sub_a, 0x240) > 21u) ? 21u : 0u;
        void* entry_a =
            detail::readPtr(detail::readPtr(sub_a, 0x244), static_cast<s32>(idx_a * 4u));
        void* sub_b = detail::readPtr(detail::readPtr(actor, 0x39c), 0x78);
        const u32 idx_b = (detail::readField<u32>(sub_b, 0x240) > 21u) ? 21u : 0u;
        void* entry_b =
            detail::readPtr(detail::readPtr(sub_b, 0x244), static_cast<s32>(idx_b * 4u));
        const f32 hit_scale =
            detail::readField<f32>(entry_a, 0x63c) * detail::readField<f32>(entry_b, 0x64c);
        detail::writeField<f32>(actor, 0x17e4, hit_scale);
        detail::writeField<f32>(actor, 0x17e8, hit_scale);
        detail::writeField<u32>(actor, 0x17ec, blend_time_bits);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8e8, detail::readField<u32>(actor, 0x8e8) | 4u);
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02d72a38u, detail::ptrOf(mActor), 0u, 0u) != 0u)
        detail::setFinished(this);
}

bool PlayerCutTurnLSword::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c75b64, &PlayerCutTurnLSword::enter_);
BOTW_EXPORT(0x02c75d40, &PlayerCutTurnLSword::calc_);
BOTW_EXPORT(0x02c76fc8, &PlayerCutTurnLSword::isChangeable);
BOTW_EXPORT(0x02c7697c, &PlayerCutTurnLSword::loadParams_);

BOTW_EXPORT(0x02c76e34, &PlayerCutTurnLSword::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c76f74, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

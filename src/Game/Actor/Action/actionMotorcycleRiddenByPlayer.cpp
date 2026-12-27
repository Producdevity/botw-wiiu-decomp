// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMotorcycleRiddenByPlayer.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

namespace {

void notifyRideEnd(void* actor) {
    void* sub = detail::vcallAt<void*>(actor, 0xe8, 0x42c);
    if (sub != nullptr) {
        botw::GuestLocal<be<u32>> zero(0u);
        detail::vcallAt<void>(sub, 0x24, 0x3c, zero.ptr());
    }
}

void setGlobalBit0() {
    void* holder = detail::readGlobalPtr(0x1046f428u);
    void* sub = detail::readPtr(holder, 0x1e4);
    void* target = detail::readPtr(sub, 0x0c);
#if BOTW_GUEST_LAYOUT
    auto* flag_word = detail::fieldPtr<u32>(target, 0xf68);
    constexpr u32 kBeBit0 = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    __atomic_fetch_or(flag_word, kBeBit0, __ATOMIC_SEQ_CST);
#else
    detail::writeField<u32>(target, 0xf68, detail::readField<u32>(target, 0xf68) | 1u);
#endif
}

} // namespace

bool MotorcycleRiddenByPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487070u, 0x10487074u, 0x1000f930u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000f8d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000f8c0u>>(type);
}

void MotorcycleRiddenByPlayer::loadParams_() {
    getStaticParam(&mCrashVelocityThreshold_s, "CrashVelocityThreshold");
    getStaticParam(&mRideOnDelayFrames_s, "RideOnDelayFrames");
    getStaticParam(&mFallThresholdForThrowOff_s, "FallThresholdForThrowOff");
    getStaticParam(&mCrashVelocityDeltaThreshold_s, "CrashVelocityDeltaThreshold");
    getStaticParam(&mChargeVelocityThreshold_s, "ChargeVelocityThreshold");
    getStaticParam(&mDriftCutGrassRange_s, "DriftCutGrassRange");
    getStaticParam(&mDriftCutGrassIntensity_s, "DriftCutGrassIntensity");
    getStaticParam(&mCutLowTreeVelocityThreshold_s, "CutLowTreeVelocityThreshold");
    getStaticParam(&mCutLowTreeVelocitySize_s, "CutLowTreeVelocitySize");
    getStaticParam(&mTerrorVelocityThreshold1_s, "TerrorVelocityThreshold1");
    getStaticParam(&mTerrorVelocityThreshold2_s, "TerrorVelocityThreshold2");
    getStaticParam(&mTerrorVelocityThreshold3_s, "TerrorVelocityThreshold3");
    getStaticParam(&mTerrorVelocityThreshold4_s, "TerrorVelocityThreshold4");
    getStaticParam(&mTerrorRadius_s, "TerrorRadius");
    getStaticParam(&mTerrorOffsetDistanceSec_s, "TerrorOffsetDistanceSec");
    getStaticParam(&mForbidSpinturnAngleRange_s, "ForbidSpinturnAngleRange");
    getStaticParam(&mPermitManualWheelieAngleRange_s, "PermitManualWheelieAngleRange");
    getStaticParam(&mAttackChargeBoneOffset_s, "AttackChargeBoneOffset");
}

bool MotorcycleRiddenByPlayer::hasUpdateForPreDeleteCb() { return true; }

bool MotorcycleRiddenByPlayer::init_(sead::Heap* heap) {
    botw::abi::call<void>(0x03177824u, detail::fieldPtr(this, 0x68), heap);
    return true;
}

void MotorcycleRiddenByPlayer::calc_() {
    constexpr actor::RuntimeType kBikeType{0x10486d90u, 0x10486d94u, 0x1000f920u};
    constexpr actor::RuntimeType kPlayerType{0x10486320u, 0x10486324u, 0x1000f940u};

    void* actor = detail::ptrOf(mActor);
    void* bike = actor::dynamicCast<void, kBikeType>(actor);
    void* env = detail::readGlobalPtr(0x104637c0u);
    void* rider = actor::dynamicCast<void, kPlayerType>(botw::abi::call<void*>(0x0378af4cu, actor));

    if (bike == nullptr) {
        setFailed();
        return;
    }

    const f32 step_dt = detail::readGlobal<f32>(0x1000f9f0u);
    const u32 step_dt_bits = detail::readGlobal<u32>(0x1000f9f0u);
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x58), step_dt);

    const u32 ride_ready = !(detail::readField<f32>(this, 0x58) <
                             detail::readField<f32>(detail::ptrOf(mRideOnDelayFrames_s), 0))
                               ? 1u
                               : 0u;
    const f32 cur_vel = detail::readField<f32>(bike, 0xa54);
    const f32 charge_thresh = detail::readField<f32>(detail::ptrOf(mChargeVelocityThreshold_s), 0);
    const u8 charge_flag = detail::readField<u8>(this, 0xfc);

    bool check_ground = true;
    if (cur_vel > charge_thresh) {
        if (charge_flag == 0u) {
            botw::GuestLocal<be<u32>> st(1u);
            botw::abi::call<void>(0x02084134u, this, st.ptr());
        }
        if (detail::readField<u8>(detail::readPtr(bike, 0x9dc), 0x129) != 0u)
            check_ground = false;
    } else if (charge_flag == 1u) {
        botw::abi::call<void>(0x020840c0u, this);
    }

    if (check_ground && detail::readField<u8>(detail::readPtr(bike, 0x9dc), 0x129) == 0u &&
        detail::readField<u8>(detail::readPtr(bike, 0x9e0), 0x129) == 0u) {
        const f32 prev_air = detail::readField<f32>(this, 0x5c);
        const f32 pos_y = detail::readField<f32>(detail::ptrOf(mActor), 0x214);
        const f32 air_time = (prev_air - pos_y >= 0.0f) ? prev_air : pos_y;
        detail::writeField<f32>(this, 0x5c, air_time);
        const f32 zero = detail::readGlobal<f32>(0x1000f9a8u);
        if (!(air_time < zero)) {
            const f32 cur_y = detail::readField<f32>(detail::ptrOf(mActor), 0x214);
            if (air_time - cur_y >
                detail::readField<f32>(detail::ptrOf(mFallThresholdForThrowOff_s), 0)) {
                setFailed();
                notifyRideEnd(detail::ptrOf(mActor));
                botw::abi::call<void>(0x0209bbb4u, bike, 0u);
            }
        }
    } else {
        const f32 air_reset = detail::readGlobal<f32>(0x1000f9acu);
        const f32 zero = detail::readGlobal<f32>(0x1000f9a8u);
        detail::writeField<f32>(this, 0x5c, air_reset);
        if (!(air_reset < zero)) {
            const f32 cur_y = detail::readField<f32>(detail::ptrOf(mActor), 0x214);
            if (air_reset - cur_y >
                detail::readField<f32>(detail::ptrOf(mFallThresholdForThrowOff_s), 0)) {
                setFailed();
                notifyRideEnd(detail::ptrOf(mActor));
                botw::abi::call<void>(0x0209bbb4u, bike, 0u);
            }
        }
    }

    const f32 zero = detail::readGlobal<f32>(0x1000f9a8u);
    const u32 zero_bits = detail::readGlobal<u32>(0x1000f9a8u);
    bool can_crash = false;
    if (detail::readField<u32>(bike, 0xfc) == 0u) {
        void* flags_ptr = detail::readPtr(bike, 0x4fc);
        if ((flags_ptr == nullptr || ((detail::readField<u32>(flags_ptr, 0) >> 17) & 1u) == 0u) &&
            (detail::readField<u32>(bike, 0xb7c) & 0x01000000u) != 0u) {
            can_crash = true;
        }
    }

    f32 peak_vel = zero;
    if (can_crash) {
        peak_vel = detail::readField<f32>(this, 0x64);
        if (peak_vel < cur_vel) {
            peak_vel = cur_vel;
            detail::writeField<f32>(this, 0x64, cur_vel);
        }
    } else {
        detail::writeField<u32>(this, 0x64, zero_bits);
    }

    const bool hit_crash_thresh =
        (peak_vel - cur_vel >
         detail::readField<f32>(detail::ptrOf(mCrashVelocityDeltaThreshold_s), 0)) &&
        (peak_vel > detail::readField<f32>(detail::ptrOf(mCrashVelocityThreshold_s), 0));
    const bool crashed = can_crash && hit_crash_thresh;
    if (crashed) {
        setFailed();
        botw::GuestLocal<be<u32>> st(2u);
        botw::abi::call<void>(0x02084134u, this, st.ptr());
        botw::abi::call<void>(0x0209bbb4u, bike, 1u);
        botw::abi::call<void>(0x0383e968u, bike, detail::globalPtr(0x1000f9f4u), 2u, 0u);
    }

    detail::writeField<f32>(this, 0x60, cur_vel);
    u32 bike_flags = detail::readField<u32>(bike, 0xb7c);
    if ((bike_flags & 0x100u) != 0u) {
        botw::GuestLocal<be<u32>> st(2u);
        botw::abi::call<void>(0x02084134u, this, st.ptr());
        notifyRideEnd(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0209bbb4u, bike, 1u);
        bike_flags = detail::readField<u32>(bike, 0xb7c);
    }
    if ((bike_flags & 0x200u) != 0u) {
        notifyRideEnd(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0209bbb4u, bike, 0u);
    }

    if (env != nullptr && !(detail::readField<f32>(env, 0x20) > zero) &&
        botw::abi::call<u32>(0x02e1ae6cu, 0u) != 0u && rider != nullptr &&
        botw::abi::call<u32>(0x02de42bcu, detail::readPtr(rider, 0x1298), 0x19u) != 0u) {
        setFailed();
        notifyRideEnd(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0209bbb4u, bike, 0u);
    }

    bool notify_env = false;
    const bool rider_in_mode =
        rider != nullptr && botw::abi::call<u32>(0x0330c764u, detail::readPtr(rider, 0x394)) != 0u;
    const u16 state_bits = detail::readField<u16>(this, 0xfe);
    if ((state_bits & 1u) == 0u && !rider_in_mode) {
        if (env != nullptr && !(detail::readField<f32>(env, 0x20) > zero)) {
            if ((state_bits & 2u) == 0u) {
                notify_env = true;
                detail::writeField<u16>(this, 0xfe, static_cast<u16>(state_bits | 2u));
            }
        } else {
            detail::writeField<u16>(this, 0xfe, static_cast<u16>(state_bits & ~2u));
        }
    }

    if (rider != nullptr) {
        const u32 r_5ac = detail::vcallAt<u32>(rider, 0xe8, 0x5ac);
        const u32 r_87c = detail::vcallAt<u32>(rider, 0xe8, 0x87c);
        const u32 enabled = (r_87c == 1u && r_5ac != 0u) ? 1u : 0u;
        botw::abi::call<void>(0x0209ab6cu, detail::fieldPtr(bike, 0x98c), enabled);
    }

    const u32 bike_be14 = botw::abi::call<u32>(0x0209be14u, bike);
    const f32 bike_bfcc = botw::abi::call<f32>(0x0209bfccu, bike);
    const u32 bike_b0c = detail::readField<u32>(bike, 0xb0c);
    const u32 bfcc_ne_zero = !(bike_bfcc == zero) ? 1u : 0u;
    const u32 b0c_eq_4 = (bike_b0c == 4u) ? 1u : 0u;
    const f32 bike_c12c = botw::abi::call<f32>(0x0209c12cu, bike);
    const u32 c12c_ne_zero = !(bike_c12c == zero) ? 1u : 0u;

    u32 allow_steer = 1u;
    u32 allow_accel = 1u;
    if (rider != nullptr) {
        u32 cond_a = 1u;
        if (botw::abi::call<u32>(0x02de4280u, detail::readPtr(rider, 0x1298), 0x12u) == 0u &&
            botw::abi::call<u32>(0x02d359c0u, rider) == 0u &&
            botw::abi::call<u32>(0x02de4280u, detail::readPtr(rider, 0x1298), 2u) == 0u) {
            cond_a = 0u;
        }
        u32 cond_b = 1u;
        if (botw::abi::call<u32>(0x02de4280u, detail::readPtr(rider, 0x1298), 3u) == 0u &&
            botw::abi::call<u32>(0x02d4341cu, rider) == 0u) {
            cond_b = 0u;
        }
        allow_steer = botw::abi::call<u32>(0x02084314u, this, bike, rider, cond_a, bike_be14);
        allow_accel = botw::abi::call<u32>(0x020844f4u, this, bike, rider, cond_b, cond_a,
                                           bfcc_ne_zero, b0c_eq_4, c12c_ne_zero);
        u16 sb = detail::readField<u16>(this, 0xfe);
        sb = cond_a != 0u ? static_cast<u16>(sb | 4u) : static_cast<u16>(sb & ~4u);
        sb = cond_b != 0u ? static_cast<u16>(sb | 8u) : static_cast<u16>(sb & ~8u);
        detail::writeField<u16>(this, 0xfe, sb);
        if ((detail::readField<u32>(rider, 0x844) & 0x100u) != 0u) {
            allow_steer = 0u;
            if (detail::vcallAt<u32>(rider, 0xe8, 0x93c) == 0u)
                allow_accel = 0u;
        }
        if (detail::vcallAt<u32>(rider, 0xe8, 0x5bc) != 0u)
            allow_accel = 0u;
    }

    u32 allow_drift = allow_accel;
    bool drove = false;
    if (rider != nullptr) {
        void* rsub = detail::readPtr(rider, 0x1298);
        botw::GuestLocal<std::array<be<u32>, 2>> stick{};
        (*stick)[0] = detail::readField<u32>(rsub, 0x11c);
        (*stick)[1] = detail::readField<u32>(rsub, 0x120);
        if (botw::abi::call<u32>(0x02084770u, this, bike, stick.ptr()) == 0u)
            allow_steer = 0u;
        if (bfcc_ne_zero == 0u &&
            botw::abi::call<u32>(0x020847f0u, this, bike, stick.ptr()) != 0u) {
            allow_drift = 0u;
        }

        if (detail::vcallAt<u32>(rider, 0xe8, 0x654) == 0u &&
            ((detail::readField<u32>(rider, 0x8dc) >> 21) & 1u) == 0u && ride_ready != 0u) {
            drove = true;
            void* rsub2 = detail::readPtr(rider, 0x1298);
            const f32 sx = detail::readField<f32>(rsub2, 0x11c);
            const f32 sy = detail::readField<f32>(rsub2, 0x120);
            const f32 accel_arg = botw::abi::call<u32>(0x02d356dcu, rider) != 0u ? step_dt : zero;
            botw::abi::call<void>(0x0209bb5cu, bike, accel_arg);

            const f32 abs_vel = std::fabs(detail::readField<f32>(bike, 0xa54));
            const f32 rev_thresh = detail::readGlobal<f32>(0x1049c384u);
            u32 brake_bits = zero_bits;
            if (abs_vel < rev_thresh && botw::abi::call<u32>(0x02d3577cu, rider) != 0u) {
                brake_bits = zero_bits;
            } else if (botw::abi::call<u32>(0x02d35828u, rider) != 0u) {
                brake_bits = step_dt_bits;
            }
            detail::writeField<u32>(bike, 0xa3c, brake_bits);
            botw::abi::call<void>(0x0209bb00u, bike, sx);
            botw::abi::call<void>(0x0209bbacu, bike, sy);

            u32 bflags = detail::readField<u32>(bike, 0xb7c);
            bflags = allow_steer != 0u ? (bflags | 0x1000u) : (bflags & ~0x1000u);
            bflags = allow_drift != 0u ? (bflags | 0x0004u) : (bflags & ~0x0004u);
            bflags = allow_accel != 0u ? (bflags | 0x0002u) : (bflags & ~0x0002u);
            bflags = allow_accel != 0u ? (bflags | 0x4000u) : (bflags & ~0x4000u);
            detail::writeField<u32>(bike, 0xb7c, bflags);

            if (botw::abi::call<u32>(0x02d358d4u, rider) != 0u)
                botw::abi::call<void>(0x0209bd54u, bike);
        }
    }

    if (!drove) {
        botw::abi::call<void>(0x0209bb5cu, bike, zero);
        detail::writeField<u32>(bike, 0xa3c, zero_bits);
        botw::abi::call<void>(0x0209bb00u, bike, zero);
        botw::abi::call<void>(0x0209bbacu, bike, zero);
        detail::writeField<u32>(bike, 0xb7c, detail::readField<u32>(bike, 0xb7c) | 0x5006u);
    }

    botw::abi::call<void>(0x03713120u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x42u, 0x1au,
                          ride_ready, 0u);
    setGlobalBit0();

    botw::abi::call<void>(0x02084870u, this);
    botw::abi::call<void>(0x02084a5cu, this, bike);
    botw::abi::call<void>(0x02084cdcu, this, detail::fieldPtr(bike, 0xa58), cur_vel);

    void* mgr = detail::readGlobalPtr(0x10463fe8u);
    if (mgr != nullptr) {
        if (crashed) {
            botw::GuestLocal<be<u32>> ev(1u);
            botw::abi::call<void>(0x02daa580u, mgr, ev.ptr(), 1u);
        } else if (notify_env) {
            botw::GuestLocal<be<u32>> ev(0u);
            botw::abi::call<void>(0x02daa580u, mgr, ev.ptr(), 1u);
        }
    }
    detail::writeField<u16>(this, 0xfe, static_cast<u16>(detail::readField<u16>(this, 0xfe) & ~1u));
}

BOTW_EXPORT(0x02083e2c, &MotorcycleRiddenByPlayer::init_);
BOTW_EXPORT(0x02084f30, &MotorcycleRiddenByPlayer::calc_);
BOTW_EXPORT(0x02086248, &MotorcycleRiddenByPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02085c14, &MotorcycleRiddenByPlayer::loadParams_);

BOTW_EXPORT(0x0208634c, &MotorcycleRiddenByPlayer::hasUpdateForPreDeleteCb);

} // namespace uking::action

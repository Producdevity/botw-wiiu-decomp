// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerShieldRideMove.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"
#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::action {

namespace {

struct ShieldRideParamView {
    BOTW_PAD(0x00, 0x0c);
    be<s32> mCount{};
    BOTW_PAD(0x10, 0x04);
    gptr<gptr<void>> mItems{};
};
BOTW_CHECK_OFFSET(ShieldRideParamView, mCount, 0x0c);
BOTW_CHECK_OFFSET(ShieldRideParamView, mItems, 0x14);

struct ShieldRideEffectView {
    BOTW_PAD(0x00, 0x6c);
    gptr<void> mEmitter{};
};
BOTW_CHECK_OFFSET(ShieldRideEffectView, mEmitter, 0x6c);

struct ShieldRideAnimArg {
    be<s32> mArg00{};
    be<s32> mArg04{};
    be<f32> mArg08{};
    be<f32> mArg0c{};
    be<s32> mArg10{};
    be<u8> mArg14{};
    BOTW_PAD(0x15, 3);
    be<s32> mArg18{};
    be<s32> mArg1c{};
    be<s32> mArg20{};
    be<s32> mArg24{};
    be<u8> mArg28{};
    BOTW_PAD(0x29, 3);
};
BOTW_CHECK_SIZE(ShieldRideAnimArg, 0x2c);

struct ShieldRideActorView {
    BOTW_PAD(0x00, 0x3a0);
    gptr<void> mParam3a0{};
    BOTW_PAD(0x3a4, 0x49c);
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x780);
    be<u8> mFlagFc4{};
    BOTW_PAD(0xfc5, 0x1387);
    u8 mSub234c[0x04]{};
};
BOTW_CHECK_OFFSET(ShieldRideActorView, mParam3a0, 0x3a0);
BOTW_CHECK_OFFSET(ShieldRideActorView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(ShieldRideActorView, mFlagFc4, 0xfc4);
BOTW_CHECK_OFFSET(ShieldRideActorView, mSub234c, 0x234c);

struct ShieldRideVec3Bits {
    be<u32> x{};
    be<u32> y{};
    be<u32> z{};
};
BOTW_CHECK_SIZE(ShieldRideVec3Bits, 0x0c);

struct ShieldRideVec3 {
    be<f32> x{};
    be<f32> y{};
    be<f32> z{};
};
BOTW_CHECK_SIZE(ShieldRideVec3, 0x0c);

struct ShieldRideMtx34 {
    std::array<be<f32>, 12> m{};
};
BOTW_CHECK_SIZE(ShieldRideMtx34, 0x30);

bool isSafeStringEqualGuest(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    lhs->callAssureTermination();
    lhs->callAssureTermination();
    const char* const lhs_buf = lhs->cstr();
    rhs->callAssureTermination();
    const char* const rhs_buf = rhs->cstr();
    if (lhs_buf == rhs_buf)
        return true;

    const u8 nul = botw::global_at<u8, 0x10263a00u>();
    for (s32 idx = 0; idx <= sead::SafeString::kMaxLength; ++idx) {
        const u8 ch_lhs = static_cast<u8>(lhs_buf[idx]);
        const u8 ch_rhs = static_cast<u8>(rhs_buf[idx]);
        if (ch_lhs != ch_rhs)
            return false;
        if (ch_lhs == nul)
            return true;
    }
    return false;
}

bool isAsNameEqual(void* actor, u32 slot, u32 sub_flag, u32 guest_str_addr) {
    auto* const as_str = botw::abi::call<sead::SafeString*>(
        0x0370e458u, detail::readPtr(actor, 0x394), slot, sub_flag);
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(guest_str_addr));
    return isSafeStringEqualGuest(as_str, key.ptr());
}

void copyRideSubStringWithAddr(void* actor, u32 copy_fn_addr) {
    auto* const src_str = botw::abi::call<sead::SafeString*>(0x02d331b4u, actor, 0u);
    src_str->callAssureTermination();
    const char* const dst_buf = detail::readPtr<const char>(actor, 0x948);
    const char* const src_buf = src_str->cstr();
    if (dst_buf == src_buf)
        return;

    src_str->callAssureTermination();
    const char* const src = src_str->cstr();
    const u8 nul = botw::global_at<u8, 0x10263a00u>();
    s32 len = 0;
    if (static_cast<u8>(src[0]) != nul) {
        while (static_cast<u8>(src[len]) != nul) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        }
    }
    const s32 buf_size = detail::readField<s32>(actor, 0x950);
    if (len >= buf_size)
        len = buf_size - 1;
    void* const dst = detail::readPtr<void>(actor, 0x948);
    botw::abi::call<void>(copy_fn_addr, dst, src, static_cast<u32>(len), 0u);
    detail::writeField<u8>(dst, len, nul);
}

void copyRideSubString(void* actor) { copyRideSubStringWithAddr(actor, 0x04004fd0u); }

void sleepEquippedShield(void* actor) {
    void* const proc =
        botw::abi::call<void*>(0x0378de50u, detail::fieldPtr<u8>(actor, 0x234c), 0u, 0u);
    if (auto* const shield = dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x101d7630u>(
            reinterpret_cast<ksys::act::Actor*>(proc))) {
        botw::abi::call<void>(0x0378a24cu, shield, 0u);
    }
}

f32 invSqrtWithConsts(f32 val, f32 half, f32 three) {
    if (std::isinf(val))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(val));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * static_cast<f64>(half));
    return -std::fmaf(est_sq, val, -three) * half_est;
}

u32 computeShieldRideAtanIdx(f32 vx, f32 vz, f32 zero) {
    if (vz == zero && vx == zero)
        return 0u;
    if (vz < zero) {
        if (vx < zero) {
            if (vz < vx)
                return 0xc0000000u - botw::abi::call<u32>(0x030ab9a0u, vz / vx);
            return botw::abi::call<u32>(0x030ab9a0u, vx / vz) + 0x80000000u;
        }
        if (-vz < vx)
            return botw::abi::call<u32>(0x030ab9a0u, -(vz / vx)) + 0x40000000u;
        return 0x80000000u - botw::abi::call<u32>(0x030ab9a0u, -(vx / vz));
    }
    if (vx < zero) {
        if (vz < -vx)
            return botw::abi::call<u32>(0x030ab9a0u, -(vz / vx)) + 0xc0000000u;
        return 0u - botw::abi::call<u32>(0x030ab9a0u, -(vx / vz));
    }
    if (vz < vx)
        return 0x40000000u - botw::abi::call<u32>(0x030ab9a0u, vz / vx);
    return botw::abi::call<u32>(0x030ab9a0u, vx / vz);
}

void writeRawF32Bits(void* base, s32 offset, f32 val) {
    detail::writeField<u32>(base, offset, std::bit_cast<u32>(val));
}

void applyShieldBreakImpulseAndFail(PlayerShieldRideMove* self, void* actor, void* emitter,
                                    f32 half) {
    botw::GuestLocal<ShieldRideVec3Bits> vel_bits(
        botw::global_at<ShieldRideVec3Bits, 0x10549dd0u>());
    void* const ride_ctrl = botw::abi::call<void*>(0x037966a8u, actor);
    f32 scale = static_cast<f32>(botw::global_at<be<f32>, 0x101d76f4u>());
    if (ride_ctrl != nullptr) {
        botw::abi::call<void>(0x0344a890u, ride_ctrl, vel_bits.ptr());
        scale = botw::abi::call<f32>(0x0344b76cu, ride_ctrl);
    }

    botw::GuestLocal<ShieldRideMtx34> mtx;
    botw::abi::call<void>(0x03488a30u, detail::readPtr(emitter, 0x04), mtx.ptr());

    const f32 ax = static_cast<f32>(mtx->m[1]);
    const f32 ay = static_cast<f32>(mtx->m[5]);
    const f32 az = static_cast<f32>(mtx->m[9]);
    const f32 cx = static_cast<f32>(mtx->m[2]);
    const f32 cy = static_cast<f32>(mtx->m[6]);
    const f32 cz = static_cast<f32>(mtx->m[10]);
    const f32 bx = static_cast<f32>(mtx->m[3]);
    const f32 by = static_cast<f32>(mtx->m[7]);
    const f32 bz = static_cast<f32>(mtx->m[11]);

    const f32 factor = static_cast<f32>(botw::global_at<be<f32>, 0x101d76f8u>());
    botw::GuestLocal<ShieldRideVec3> impulse;
    impulse->x = ((ax + cx) * scale) * factor;
    impulse->y = ((ay + cy) * scale) * factor;
    impulse->z = ((az + cz) * scale) * factor;

    botw::GuestLocal<ShieldRideVec3> point;
    point->x = (bx - cx * half) + ax;
    point->y = (by - cy * half) + ay;
    point->z = (bz - cz * half) + az;

    void* const eff = detail::vcallAt<void*>(actor, 0xe8, 0x83c);
    botw::abi::call<void>(0x0335d254u, eff, impulse.ptr(), point.ptr());
    detail::setFailed(self);
}

f32 convertSignedToF32WithBias(s32 val) {
    const f64 bias = static_cast<f64>(botw::global_at<be<f64>, 0x101d7700u>());
    const u64 bits = 0x4330000000000000ull | static_cast<u64>(static_cast<u32>(val) ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - bias);
}

void resetRidePoseAndRotation(void* actor, void* ride_ctrl, f32 blend) {
    botw::GuestLocal<ShieldRideMtx34> mtx;
    botw::abi::call<void>(0x0344e6a0u, ride_ctrl, mtx.ptr());
    botw::abi::call<void>(0x03c6fe5cu, mtx.ptr(), detail::fieldPtr<u8>(actor, 0x1568));
    botw::abi::call<void>(0x02d6b514u, actor);

    botw::GuestLocal<sead::SafeString> key(botw::global_at<sead::SafeString, 0x101d75e8u>());
    if ((botw::abi::call<u32>(0x03712d8cu, detail::readPtr(actor, 0x394), 0u, 1u, key.ptr()) &
         0xffu) == 1u) {
        botw::abi::call<void>(0x02d4b63cu, actor, static_cast<f64>(blend));
        const f32 ang = botw::abi::call<f32>(
            0x04210e90u, static_cast<f64>(detail::readField<f32>(actor, 0x1ca8)),
            static_cast<f64>(detail::readField<f32>(actor, 0x1cb0)));
        const f32 scaled = ang * static_cast<f32>(botw::global_at<be<f32>, 0x101d7708u>());
        const u64 conv = botw::abi::call<u64>(0x0421184cu, static_cast<f64>(scaled));
        botw::GuestLocal<be<u32>> ang_bits(static_cast<u32>(conv));
        botw::abi::call<void>(0x02d66930u, actor, ang_bits.ptr());
    }
}

void* getRideParamItem(void* actor) {
    void* const key = botw::abi::call<void*>(0x02c1960cu);
    auto* const param =
        botw::abi::call<ShieldRideParamView*>(0x034bcbbcu, detail::readPtr(actor, 0x3a0), key);
    if (param == nullptr)
        return nullptr;
    return (static_cast<s32>(param->mCount) != 0) ? detail::ptrOf(*detail::ptrOf(param->mItems))
                                                  : nullptr;
}

} // namespace

void PlayerShieldRideMove::enter_(ksys::act::ai::InlineParamPack* params) {
    void* actor = detail::ptrOf(mActor);
    const u32 ride_flag = (detail::readField<u32>(actor, 0x8e0) >> 23) & 1u;
    const u32 has_shield = detail::vcallAt<u32>(actor, 0xe8, 0x614);

    reinterpret_cast<PlayerAction*>(this)->enter_(params);

    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x00800000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x00000002u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x00020000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x08000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x10000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x00000004u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x02000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x80000000u);

    actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::SafeString> key_d8(sead::SafeString::fromGuestAddr(0x101d76d8u));
    auto* const str_0 =
        botw::abi::call<sead::SafeString*>(0x0370e458u, detail::readPtr(actor, 0x394), 1u, 1u);
    if (str_0->isEqual(*key_d8)) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x00008000u);
    }

    actor = detail::ptrOf(mActor);
    detail::writeField<u8>(actor, 0x12a8, 0u);
    const f32 c_7680 = static_cast<f32>(botw::global_at<be<f32>, 0x101d7680u>());
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 0u);
    const f32 c_76a0 = static_cast<f32>(botw::global_at<be<f32>, 0x101d76a0u>());
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12aa, 0u);

    if (ride_flag != 0u) {
        bool do_normal_ride = true;
        if (has_shield != 0u) {
            botw::GuestLocal<sead::SafeString> key_d8_2(
                sead::SafeString::fromGuestAddr(0x101d76d8u));
            auto* const str_1 = botw::abi::call<sead::SafeString*>(
                0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 1u, 1u);
            if (!str_1->isEqual(*key_d8_2)) {
                do_normal_ride = false;
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      botw::global_ptr_at<const char, 0x101d76acu>(), 1u,
                                      static_cast<f64>(c_7680));
                actor = detail::ptrOf(mActor);
                detail::writeField<u32>(actor, 0x8dc,
                                        detail::readField<u32>(actor, 0x8dc) | 0x00008000u);
                botw::abi::call<void>(0x02d98a3cu, detail::ptrOf(mActor));
            }
        }
        if (do_normal_ride) {
            botw::abi::call<void>(0x02ccc7c8u, this);
            botw::abi::call<void>(0x02d98a3cu, detail::ptrOf(mActor));
        }

        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x83c, detail::readField<u32>(actor, 0x83c) & ~0x8u);
        auto* const eff =
            detail::vcallAt<ShieldRideEffectView*>(detail::ptrOf(mActor), 0xe8, 0x83c);
        void* const emitter = detail::ptrOf(eff->mEmitter);
        botw::abi::call<void>(0x03362ce4u, emitter, detail::ptrOf(mActor));

        actor = detail::ptrOf(mActor);
        const u32 idx_val = botw::abi::call<u32>(0x02d95b74u, actor);
        const u32 mgr_314 = detail::vcallAt<u32>(actor, 0xe8, 0x314);
        void* const shield_obj = botw::abi::call<void*>(0x033bccd8u, mgr_314, idx_val);
        if (botw::global_at<be<s32>, 0x10486440u>() == 0) {
            botw::global_at<be<s32>, 0x10486440u>() = 1;
            botw::global_at<be<u32>, 0x104864a4u>() = 0x101d7650u;
        }
        f32 rate = c_76a0;
        if (shield_obj != nullptr &&
            detail::vcallAt<u32>(shield_obj, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x104864a4u>()) !=
                0u) {
            rate = botw::abi::call<f32>(0x024a760cu, shield_obj);
        }
        botw::abi::call<void>(0x03362574u, emitter, static_cast<f64>(rate));
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 1u);
        botw::abi::call<void>(0x02d4b72cu, detail::ptrOf(mActor), static_cast<f64>(c_7680));
        copyRideSubString(detail::ptrOf(mActor));
    } else {
        botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor), 0u, 0u);
        botw::GuestLocal<sead::SafeString> key_5e8(
            botw::global_at<sead::SafeString, 0x101d75e8u>());
        const u32 res_7d8c = botw::abi::call<u32>(
            0x03712d8cu, detail::readPtr(detail::ptrOf(mActor), 0x394), 1u, 1u, key_5e8.ptr());
        if ((res_7d8c & 0xffu) == 1u)
            botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);

        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) & ~0x8000u);

        actor = detail::ptrOf(mActor);
        if ((detail::readField<u32>(actor, 0x840) & 0x00040000u) == 0u) {
            botw::abi::call<void>(0x02d4ad40u, actor,
                                  botw::global_ptr_at<const char, 0x101d76c8u>(), 1u,
                                  static_cast<f64>(c_7680));
            botw::abi::call<void>(0x02d4b72cu, detail::ptrOf(mActor), static_cast<f64>(c_7680));
            copyRideSubString(detail::ptrOf(mActor));
        } else {
            detail::writeField<u32>(actor, 0x840,
                                    detail::readField<u32>(actor, 0x840) & ~0x00040000u);
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  botw::global_ptr_at<const char, 0x101d76bcu>(), 1u,
                                  static_cast<f64>(c_7680));
            if (void* const sub_66a8 = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
                botw::abi::call<void>(0x0344a3e8u, sub_66a8, 1u);
                botw::abi::call<void>(0x0344e840u, sub_66a8,
                                      static_cast<f64>(*detail::ptrOf(mJumpHeight_s)));
            }

            actor = detail::ptrOf(mActor);
            f32 ratio = detail::readField<f32>(actor, 0x1ae4) /
                        static_cast<f32>(*detail::ptrOf(mMaxJumpSpeed_s));
            if (ratio > c_76a0)
                ratio = c_76a0;
            const f32 c_76a4 = static_cast<f32>(botw::global_at<be<f32>, 0x101d76a4u>());
            if (detail::readField<f32>(actor, 0x18b0) > c_76a4) {
                const f32 spd = static_cast<f32>(*detail::ptrOf(mContJumpSpeedF_s)) * ratio;
                detail::writeField<f32>(actor, 0x1ae8, spd);
                detail::writeField<f32>(actor, 0x1ae4, spd);
            } else {
                const f32 spd = static_cast<f32>(*detail::ptrOf(mJumpSpeedF_s)) * ratio;
                detail::writeField<f32>(actor, 0x1ae4, spd);
                detail::writeField<f32>(actor, 0x1ae8, spd);
            }
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            botw::abi::call<void>(0x02d4b72cu, detail::ptrOf(mActor), static_cast<f64>(c_7680));
            copyRideSubString(detail::ptrOf(mActor));
        }
    }

    botw::abi::call<void>(0x030734d8u, 3u);
    const u32 c_76a8_bits = static_cast<u32>(botw::global_at<be<u32>, 0x101d76a8u>());
    actor = detail::ptrOf(mActor);
    detail::writeField<f32>(actor, 0x1304, c_7680);
    detail::writeField<u32>(actor, 0x1300, c_76a8_bits);
    detail::writeField<u32>(actor, 0x12fc, c_76a8_bits);

    actor = detail::ptrOf(mActor);
    const u32 interval_bits = detail::readField<u32>(detail::ptrOf(mContJumpInterval_s), 0x0);
    detail::writeField<f32>(actor, 0x18b8, c_7680);
    detail::writeField<u32>(actor, 0x18b4, interval_bits);
    detail::writeField<u32>(actor, 0x18b0, interval_bits);

    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x614) != 0u) {
        auto* const proc = botw::abi::call<ksys::act::Actor*>(
            0x0378de50u, detail::fieldPtr<u8>(detail::ptrOf(mActor), 0x234c), 0u, 0u);
        if (auto* const shield =
                dynamicCastActor<ksys::act::BaseProc, 0x10485cd8u, 0x10485cdcu, 0x101d7630u>(
                    proc)) {
            shield->wakeUp(0u);
        }
    }
}

void PlayerShieldRideMove::leave_() {
    auto* p1 = reinterpret_cast<ShieldRideActorView*>(detail::ptrOf(mActor));
    p1->mFlagFc4 = 0;
    auto* p2 = reinterpret_cast<ShieldRideActorView*>(detail::ptrOf(mActor));
    auto* key = botw::abi::call<void*>(0x02c1960cu);
    if (auto* param =
            botw::abi::call<ShieldRideParamView*>(0x034bcbbcu, detail::ptrOf(p2->mParam3a0), key)) {
        void* item = (static_cast<s32>(param->mCount) != 0)
                         ? detail::ptrOf(*detail::ptrOf(param->mItems))
                         : nullptr;
        if (item) {
            botw::abi::call<void>(0x02c19bfcu, item);
        }
    }
    auto* p3 = reinterpret_cast<ShieldRideActorView*>(detail::ptrOf(mActor));
    p3->mFlags840 = static_cast<u32>(p3->mFlags840) & ~0x01000000u;
    auto* actor4 = detail::ptrOf(mActor);
    const u32 animIdx = botw::abi::call<u32>(0x02da588cu, actor4);
    botw::GuestLocal<ShieldRideAnimArg> arg;
    arg->mArg00 = 1;
    arg->mArg04 = 0;
    arg->mArg08 = 1.0f;
    arg->mArg0c = 1.0f;
    arg->mArg10 = -1;
    arg->mArg14 = 0;
    arg->mArg18 = 1;
    arg->mArg1c = 1;
    arg->mArg20 = 0;
    arg->mArg24 = 1;
    arg->mArg28 = 0;
    botw::abi::call<void>(0x0294cbccu, actor4, animIdx, arg.ptr());
    botw::abi::call<void>(0x02d976ecu, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), -1.0f);
    auto* eff = detail::vcallAt<ShieldRideEffectView*>(detail::ptrOf(mActor), 0xe8, 0x83c);
    botw::abi::call<void>(0x033628acu, detail::ptrOf(eff->mEmitter));
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x614) != 0) {
        auto* p5 = reinterpret_cast<ShieldRideActorView*>(detail::ptrOf(mActor));
        auto* proc = botw::abi::call<ksys::act::Actor*>(0x0378de50u, p5->mSub234c, 0u, 0u);
        if (auto* shield = dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x101d7630u>(proc)) {
            botw::abi::call<void>(0x0378a24cu, shield, 0u);
        }
    }
}

void PlayerShieldRideMove::calc_() {
    void* actor = detail::ptrOf(mActor);
    if (detail::vcallAt<u32>(actor, 0xe8, 0x614) != 0u) {
        botw::GuestLocal<sead::SafeString> evt_a(botw::global_at<sead::SafeString, 0x101d75f0u>());
        botw::GuestLocal<sead::SafeString> evt_b(botw::global_at<sead::SafeString, 0x101d75f0u>());
        botw::GuestLocal<sead::SafeString> key_5e8(
            botw::global_at<sead::SafeString, 0x101d75e8u>());
        void* const as_ctrl = detail::readPtr(actor, 0x394);
        const bool keep_shield =
            botw::abi::call<u32>(0x0370f324u, as_ctrl, 0x54u, 0u, 1u, 1u, evt_a.ptr(), 1u) == 0u &&
            botw::abi::call<u32>(0x0370f324u, as_ctrl, 0x54u, 0u, 0u, 0u, evt_b.ptr(), 1u) == 0u &&
            (botw::abi::call<u32>(0x03712d8cu, as_ctrl, 1u, 1u, key_5e8.ptr()) & 0xffu) == 1u;
        if (!keep_shield) {
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) & ~0x8000u);
            sleepEquippedShield(detail::ptrOf(mActor));
        }
    }

    void* const ride_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (ride_ctrl == nullptr)
        return;

    actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0x12aa) != 0u) {
        if (!isAsNameEqual(actor, 0u, 0u, 0x101d7738u)) {
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12aa, 0u);
            if (void* const item = getRideParamItem(detail::ptrOf(mActor)))
                botw::abi::call<void>(0x02c19bfcu, item);
        }
    }

    auto* const eff = detail::vcallAt<ShieldRideEffectView*>(detail::ptrOf(mActor), 0xe8, 0x83c);
    void* const emitter = detail::ptrOf(eff->mEmitter);
    const f32 c_zero = static_cast<f32>(botw::global_at<be<f32>, 0x101d76a8u>());
    const f32 c_half = static_cast<f32>(botw::global_at<be<f32>, 0x101d76e8u>());
    if ((detail::readField<u32>(emitter, 0x5c) & 1u) != 0u) {
        botw::GuestLocal<ShieldRideVec3> vel;
        botw::abi::call<void>(0x03488aecu, detail::readPtr(emitter, 0x04), vel.ptr());
        const f32 vx = static_cast<f32>(vel->x);
        const f32 vz = static_cast<f32>(vel->z);
        const f32 sq = std::fmaf(vx, vx, vz * vz);
        const f32 denom = static_cast<f32>(botw::global_at<be<f32>, 0x101d76f0u>());
        f32 speed = (c_zero * sq) / denom;
        if (sq > c_zero) {
            const f32 c_three = static_cast<f32>(botw::global_at<be<f32>, 0x101d76ecu>());
            const f32 inv = invSqrtWithConsts(sq, c_half, c_three);
            speed = (inv * sq) / denom;
        }
        actor = detail::ptrOf(mActor);
        writeRawF32Bits(actor, 0x1ae4, speed);
        writeRawF32Bits(actor, 0x1ae8, speed);
        const u32 heading = computeShieldRideAtanIdx(vx, vz, c_zero);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x1694, heading);
    }

    const f32 c_one = static_cast<f32>(botw::global_at<be<f32>, 0x101d76a0u>());
    if (isAsNameEqual(detail::ptrOf(mActor), 0u, 0u, 0x101d7748u) ||
        isAsNameEqual(detail::ptrOf(mActor), 0u, 0u, 0x101d7754u)) {
        botw::GuestLocal<sead::SafeString> evt_53(botw::global_at<sead::SafeString, 0x101d75f0u>());
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x53u,
                                 0u, 0u, 0u, evt_53.ptr(), 1u) != 0u) {
            botw::abi::call<void>(0x02d98a3cu, detail::ptrOf(mActor));
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x83c, detail::readField<u32>(actor, 0x83c) & ~0x8u);
        }
        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) != 0u ||
            botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
            void* const mgr_314 = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x314);
            if (detail::readField<u8>(mgr_314, 0x1c) != 0u) {
                botw::abi::call<void>(0x02d98a3cu, detail::ptrOf(mActor));
                actor = detail::ptrOf(mActor);
                detail::writeField<u32>(actor, 0x83c, detail::readField<u32>(actor, 0x83c) & ~0x8u);
            }
            botw::abi::call<void>(0x02ccc7c8u, this);
            botw::abi::call<void>(0x03362ce4u, emitter, detail::ptrOf(mActor));
            actor = detail::ptrOf(mActor);
            const u32 idx_val = botw::abi::call<u32>(0x02d95b74u, actor);
            void* const mgr_314_2 = detail::vcallAt<void*>(actor, 0xe8, 0x314);
            void* const shield_obj = botw::abi::call<void*>(0x033bccd8u, mgr_314_2, idx_val);
            if (botw::global_at<be<s32>, 0x10486440u>() == 0) {
                botw::global_at<be<s32>, 0x10486440u>() = 1;
                botw::global_at<be<u32>, 0x104864a4u>() = 0x101d7650u;
            }
            f32 rate = c_one;
            if (shield_obj != nullptr &&
                detail::vcallAt<u32>(shield_obj, 0xe8, 0x0c,
                                     botw::global_ptr_at<u8, 0x104864a4u>()) != 0u) {
                rate = botw::abi::call<f32>(0x024a760cu, shield_obj);
            }
            botw::abi::call<void>(0x03362574u, emitter, static_cast<f64>(rate));
        }
        return;
    }

    if (botw::abi::call<u32>(0x02007b0cu, detail::ptrOf(mActor)) != 0u &&
        ((detail::readField<u32>(emitter, 0x5c) >> 3) & 1u) == 0u &&
        !isAsNameEqual(detail::ptrOf(mActor), 0u, 0u, 0x101d7774u)) {
        if (botw::abi::call<u32>(0x02d955e8u, detail::ptrOf(mActor)) == 0u) {
            botw::GuestLocal<sead::SafeString> msg(sead::SafeString::fromGuestAddr(0x101d7714u));
            void* const cmd_mgr = detail::readPtr(detail::readGlobalPtr(0x10470628u), 0x50);
            botw::abi::call<void>(0x03585008u, cmd_mgr, msg.ptr(),
                                  detail::readPtr(detail::ptrOf(mActor), 0x398));
        }
        applyShieldBreakImpulseAndFail(this, detail::ptrOf(mActor), emitter, c_half);
        return;
    }

    if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) == 0u) {
        detail::writeField<u8>(this, 0x10, 1u);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x2u);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x20000u);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x80u);
    } else {
        detail::writeField<u8>(this, 0x10, 0u);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) & ~0x2u);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) & ~0x20000u);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) & ~0x80u);
        actor = detail::ptrOf(mActor);
        const f32 height_diff =
            detail::readField<f32>(actor, 0x1af8) - detail::readField<f32>(actor, 0x123c);
        if (height_diff > static_cast<f32>(*detail::ptrOf(mShieldBreakHeight_s))) {
            botw::abi::call<void>(0x02d976ecu, actor);
            applyShieldBreakImpulseAndFail(this, detail::ptrOf(mActor), emitter, c_half);
            return;
        }
    }

    if (!isAsNameEqual(detail::ptrOf(mActor), 0u, 0u, 0x101d7784u)) {
        botw::GuestLocal<be<u32>> cur_yaw;
        actor = detail::ptrOf(mActor);
        botw::abi::call<void>(0x02d5a5d8u, actor, cur_yaw.ptr());
        detail::writeField<u32>(actor, 0x1694, static_cast<u32>(*cur_yaw));
    }

    actor = detail::ptrOf(mActor);
    void* const ride_sub_838 = actor ? detail::fieldPtr<u8>(actor, 0x838) : nullptr;
    botw::abi::call<void>(0x03361d94u, emitter, ride_sub_838, detail::readPtr(actor, 0x394));
    if (((detail::readField<u32>(emitter, 0x5c) >> 9) & 1u) != 0u) {
        detail::setFinished(this);
        return;
    }

    botw::GuestLocal<sead::SafeString> key_5e8(botw::global_at<sead::SafeString, 0x101d75e8u>());
    if ((botw::abi::call<u32>(0x03712d8cu, detail::readPtr(detail::ptrOf(mActor), 0x394), 1u, 1u,
                              key_5e8.ptr()) &
         0xffu) == 1u) {
        botw::abi::call<void>(0x02d4b0d8u, detail::ptrOf(mActor), static_cast<f64>(c_one));
    }

    const f32 c_neg1 = static_cast<f32>(botw::global_at<be<f32>, 0x101d7680u>());
    const s32 state_104 = detail::readField<s32>(emitter, 0x104);
    actor = detail::ptrOf(mActor);
    if (state_104 == 1 && ((detail::readField<u32>(actor, 0x8e0) >> 23) & 1u) != 0u) {
        detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) & ~0x00800000u);
        void* const as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
        botw::GuestLocal<be<u32>> cur_ang;
        botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), cur_ang.ptr());
        const u32 mask = static_cast<u32>(botw::global_at<be<u32>, 0x1031c9f4u>());
        botw::GuestLocal<be<u32>> diff_ang(
            (detail::readField<u32>(detail::ptrOf(mActor), 0x1694) - static_cast<u32>(*cur_ang)) &
            mask);
        const s32 signed_ang = botw::abi::call<s32>(0x037cd5acu, diff_ang.ptr());
        const f32 ang_deg = convertSignedToF32WithBias(signed_ang) *
                            static_cast<f32>(botw::global_at<be<f32>, 0x1058039cu>());
        botw::abi::call<void>(0x03713060u, as_ctrl, 9u, 0u, static_cast<f64>(ang_deg));
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                              botw::global_ptr_at<const char, 0x101d7774u>(), 1u,
                              static_cast<f64>(c_neg1));
        actor = detail::ptrOf(mActor);
        writeRawF32Bits(actor, 0x1ae4, c_zero);
        writeRawF32Bits(actor, 0x1ae8, c_zero);
        botw::abi::call<void>(0x02d976ecu, detail::ptrOf(mActor));
        resetRidePoseAndRotation(detail::ptrOf(mActor), ride_ctrl, c_neg1);
        if ((botw::abi::call<u32>(0x03712d8cu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                  1u, key_5e8.ptr()) &
             0xffu) == 1u) {
            botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor), 0u, 0u);
        }
        botw::abi::call<void>(0x03362cfcu, emitter, botw::global_ptr_at<u8, 0x10549dd0u>());
        botw::abi::call<void>(0x0344ae90u, ride_ctrl, botw::global_ptr_at<u8, 0x10549dd0u>());
        botw::abi::call<void>(0x033628acu, emitter);
    }

    actor = detail::ptrOf(mActor);
    if ((detail::readField<u32>(emitter, 0x5c) & 1u) == 0u &&
        detail::readField<u8>(actor, 0xfc4) != 0u) {
        writeRawF32Bits(actor, 0x1ae4, c_zero);
        writeRawF32Bits(actor, 0x1ae8, c_zero);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        if (isAsNameEqual(detail::ptrOf(mActor), 0u, 0u, 0x101d7784u)) {
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x2u);
            botw::GuestLocal<sead::SafeString> evt_54(
                botw::global_at<sead::SafeString, 0x101d75f0u>());
            if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                     0x54u, 0u, 0u, 0u, evt_54.ptr(), 1u) != 0u) {
                botw::abi::call<void>(0x02d976ecu, detail::ptrOf(mActor));
            }
            if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                     0u) != 0u) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      botw::global_ptr_at<const char, 0x101d771cu>(), 1u,
                                      static_cast<f64>(c_neg1));
            }
            return;
        }
        if (isAsNameEqual(detail::ptrOf(mActor), 0u, 0u, 0x101d771cu)) {
            if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                     0u) != 0u) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      botw::global_ptr_at<const char, 0x101d7724u>(), 1u,
                                      static_cast<f64>(c_neg1));
                detail::writeField<u8>(detail::ptrOf(mActor), 0xfc4, 0u);
                detail::setFinished(this);
            }
            return;
        }
        if (isAsNameEqual(detail::ptrOf(mActor), 0u, 0u, 0x101d7774u)) {
            if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                     0u) == 0u) {
                return;
            }
        }
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfc4, 0u);
        detail::setFinished(this);
        return;
    }

    if (isAsNameEqual(detail::ptrOf(mActor), 0u, 0u, 0x101d7774u)) {
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) != 0u) {
            detail::setFinished(this);
        }
        return;
    }

    if (isAsNameEqual(detail::ptrOf(mActor), 0u, 0u, 0x101d7784u)) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x2u);
        botw::GuestLocal<sead::SafeString> evt_54(botw::global_at<sead::SafeString, 0x101d75f0u>());
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x54u,
                                 0u, 0u, 0u, evt_54.ptr(), 1u) != 0u) {
            botw::abi::call<void>(0x02d976ecu, detail::ptrOf(mActor));
        }
        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) != 0u) {
            detail::writeField<u8>(detail::ptrOf(mActor), 0xfc4, 0u);
            detail::setFinished(this);
        }
        return;
    }

    if (((detail::readField<u32>(emitter, 0x5c) >> 7) & 1u) != 0u) {
        detail::setFinished(this);
        return;
    }

    actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0x12a8) != 0u) {
        detail::writeField<u8>(actor, 0x12a9, 0u);
    } else {
        auto* const s_31b4 = botw::abi::call<sead::SafeString*>(0x02d331b4u, actor, 0u);
        auto* const s_91c = detail::fieldPtr<sead::SafeString>(actor, 0x91c);
        if (isSafeStringEqualGuest(s_91c, s_31b4) &&
            ((detail::readField<u32>(actor, 0x83c) >> 3) & 1u) == 0u) {
            if (botw::abi::call<u32>(0x02de42bcu, detail::readPtr(detail::ptrOf(mActor), 0x1298),
                                     0xeu) != 0u) {
                detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 1u);
            }
        } else {
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 0u);
        }
    }

    botw::GuestLocal<ShieldRideVec3Bits> vel_bits;
    const u32 zero_bits = std::bit_cast<u32>(c_zero);
    vel_bits->x = zero_bits;
    vel_bits->y = zero_bits;
    vel_bits->z = zero_bits;
    botw::abi::call<void>(0x03488aecu, detail::readPtr(emitter, 0x04), vel_bits.ptr());

    bool start_finish = detail::readField<u8>(detail::ptrOf(mActor), 0xfc4) != 0u;
    if (!start_finish) {
        botw::GuestLocal<sead::SafeString> evt_16(botw::global_at<sead::SafeString, 0x101d75f8u>());
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x16u,
                                 0u, 0u, 0u, evt_16.ptr(), 1u) == 0u) {
            if (detail::readField<u8>(detail::ptrOf(mActor), 0x12a9) != 0u) {
                start_finish = true;
            } else {
                const f32 speed = botw::abi::call<f32>(0x03c6fcf0u, vel_bits.ptr());
                if (speed < static_cast<f32>(*detail::ptrOf(mFinishSpeed_s)) &&
                    botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
                    start_finish = true;
                }
            }
        }
    }

    if (start_finish) {
        if (botw::abi::call<u32>(0x02da1f18u, detail::ptrOf(mActor)) != 0u) {
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x840,
                                    detail::readField<u32>(actor, 0x840) | 0x01000000u);
        }
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                              botw::global_ptr_at<const char, 0x101d7784u>(), 1u,
                              static_cast<f64>(c_neg1));
        botw::abi::call<void>(0x03362d6cu, emitter);
        resetRidePoseAndRotation(detail::ptrOf(mActor), ride_ctrl, c_neg1);
        botw::abi::call<void>(0x033628acu, emitter);
        return;
    }

    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 0u);
    if (isAsNameEqual(detail::ptrOf(mActor), 0u, 0u, 0x101d7738u)) {
        if (void* const item = getRideParamItem(detail::ptrOf(mActor))) {
            const f32 blend_a4 = static_cast<f32>(botw::global_at<be<f32>, 0x101d76a4u>());
            botw::abi::call<void>(0x03489a80u, item,
                                  detail::fieldPtr<u8>(detail::ptrOf(mActor), 0x1568),
                                  static_cast<f64>(blend_a4));
        }
        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) != 0u) {
            botw::abi::call<void>(0x02ccc7c8u, this);
        }
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) & ~0x01000000u);
    } else {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) & ~0x01000000u);
        actor = detail::ptrOf(mActor);
        if ((botw::abi::call<u32>(0x02d353e0u, actor) != 0u ||
             botw::abi::call<u32>(0x02d43414u, actor) != 0u) &&
            !isAsNameEqual(detail::ptrOf(mActor), 0u, 0u, 0x101d772cu)) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  botw::global_ptr_at<const char, 0x101d7738u>(), 1u,
                                  static_cast<f64>(c_neg1));
            botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor), 0u, 0u);
            botw::abi::call<void>(0x02d4b72cu, detail::ptrOf(mActor), static_cast<f64>(c_neg1));
            copyRideSubStringWithAddr(detail::ptrOf(mActor), 0x04004fd0u);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12aa, 1u);
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x8e0,
                                    detail::readField<u32>(actor, 0x8e0) | 0x01000000u);
            if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x614) != 0u)
                sleepEquippedShield(detail::ptrOf(mActor));
            if (void* const item = getRideParamItem(detail::ptrOf(mActor)))
                botw::abi::call<void>(0x02c199ecu, item, 0u);
        }
    }

    actor = detail::ptrOf(mActor);
    auto* const s_948 = detail::fieldPtr<sead::SafeString>(actor, 0x948);
    auto* const s_31b4 = botw::abi::call<sead::SafeString*>(0x02d331b4u, actor, 0u);
    if (isSafeStringEqualGuest(s_948, s_31b4) &&
        !isAsNameEqual(detail::ptrOf(mActor), 0u, 0u, 0x101d7738u)) {
        botw::abi::call<void>(0x02d97270u, detail::ptrOf(mActor), 0u);
    }

    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x59c) != 0u)
        botw::abi::call<void>(0x02d8ba7cu, detail::ptrOf(mActor), 0u);

    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5a4) == 0u) {
        detail::writeField<u32>(emitter, 0x5c, detail::readField<u32>(emitter, 0x5c) & ~0x40u);
        botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), static_cast<f64>(c_neg1));
    } else {
        detail::writeField<u32>(emitter, 0x5c, detail::readField<u32>(emitter, 0x5c) | 0x40u);
        botw::GuestLocal<be<u32>> ang_a;
        botw::GuestLocal<be<u32>> ang_b;
        botw::abi::call<void>(0x02e65d74u, ang_a.ptr());
        botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), ang_b.ptr());
        const u32 mask = static_cast<u32>(botw::global_at<be<u32>, 0x1031c9f4u>());
        botw::GuestLocal<be<u32>> diff_ang((static_cast<u32>(*ang_a) - static_cast<u32>(*ang_b)) &
                                           mask);
        const s32 signed_ang = botw::abi::call<s32>(0x037cd5acu, diff_ang.ptr());
        f32 norm = (convertSignedToF32WithBias(signed_ang) *
                    static_cast<f32>(botw::global_at<be<f32>, 0x1058039cu>())) /
                   static_cast<f32>(botw::global_at<be<f32>, 0x101d770cu>());
        if (norm < c_zero)
            norm += c_one;
        if (norm < c_zero)
            norm = c_zero;
        else if (norm > c_one)
            norm = c_one;
        botw::abi::call<void>(0x0370e50cu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 1u,
                              static_cast<f64>(norm));
        if (!isAsNameEqual(detail::ptrOf(mActor), 0u, 1u, 0x101d7764u)) {
            const f32 blend = (botw::abi::call<u32>(0x02d33cbcu, detail::ptrOf(mActor)) != 0u)
                                  ? static_cast<f32>(botw::global_at<be<f32>, 0x101d7710u>())
                                  : c_neg1;
            botw::abi::call<void>(0x02d4b4f8u, detail::ptrOf(mActor),
                                  botw::global_ptr_at<const char, 0x101d7764u>(), 0u,
                                  static_cast<f64>(blend));
        }
    }

    detail::writeField<u8>(this, 0x0b, static_cast<u8>(detail::readField<u8>(this, 0x0b) | 0x4u));
}

void PlayerShieldRideMove::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mContJumpSpeedF_s, "ContJumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mContJumpInterval_s, "ContJumpInterval");
    getStaticParam(&mShieldBreakHeight_s, "ShieldBreakHeight");
    getStaticParam(&mFinishSpeed_s, "FinishSpeed");
    getStaticParam(&mMaxJumpSpeed_s, "MaxJumpSpeed");
    getStaticParam(&mLandSEOnInAirFrame_s, "LandSEOnInAirFrame");
}

bool PlayerShieldRideMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fffcu, 0x1049109cu, 0x101d7670u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d7660u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d7620u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d7610u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d7600u>>(type);
}

bool PlayerShieldRideMove::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ccc830, &PlayerShieldRideMove::enter_);
BOTW_EXPORT(0x02cccfa8, &PlayerShieldRideMove::calc_);
BOTW_EXPORT(0x02ccf584, &PlayerShieldRideMove::leave_);
BOTW_EXPORT(0x02ccfcfc, &PlayerShieldRideMove::isChangeable);
BOTW_EXPORT(0x02ccf740, &PlayerShieldRideMove::loadParams_);

BOTW_EXPORT(0x02ccfb68, &PlayerShieldRideMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ccfca8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

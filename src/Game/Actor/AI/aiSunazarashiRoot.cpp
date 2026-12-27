// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSunazarashiRoot.h"

#include <array>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiPreyRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void SunazarashiRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::GuestCString hang_cs("Hang");
    botw::GuestLocal<sead::SafeString> hang_ss(hang_cs.cstr());
    if (*mEnableHangAlways_s)
        botw::abi::call<void>(0x0339bd18u, static_cast<ksys::act::Actor*>(mActor), hang_ss.ptr());
    else
        botw::abi::call<void>(0x0339bd38u, static_cast<ksys::act::Actor*>(mActor), hang_ss.ptr());

    if (void* p = botw::abi::call<void*>(0x037966a8u, static_cast<ksys::act::Actor*>(mActor)))
        fieldAt<be<u32>>(p, 0xE8u) = static_cast<u32>(fieldAt<be<u32>>(p, 0xE8u)) | 0x10u;

    ksys::act::Actor* actor = mActor;
    mSunazarashiReturnPos_a->x = fieldAt<be<f32>>(actor, 0x204u);
    mSunazarashiReturnPos_a->y = fieldAt<be<f32>>(actor, 0x214u);
    mSunazarashiReturnPos_a->z = fieldAt<be<f32>>(actor, 0x224u);

    fieldAt<be<f32>>(this, 0x1B4u) = 150.0f;
    fieldAt<be<f32>>(this, 0x1B8u) = 10.0f;
    fieldAt<be<f32>>(this, 0x1B0u) = 1.0f;
    fieldAt<be<f32>>(this, 0x1A8u) = 0.0f;
    fieldAt<be<f32>>(this, 0x1ACu) = 0.0f;

    botw::abi::call<void>(0x027fb254u, this, params);
}

void SunazarashiRoot::calc_() {
    const u8 flag190 = static_cast<u8>(botw::abi::call<u32>(0x029086ecu, this) & 0xffu);
    detail::writeField<u8>(this, 0x190, flag190);

    void* actor = detail::ptrOf(mActor);
    void* phys = botw::abi::call<void*>(0x037966a8u, actor);

    const f32 timer_reset = detail::readGlobal<f32>(0x1016109cu);
    const f32 zero_f = detail::readGlobal<f32>(0x1016108cu);
    const f32 step_f = detail::readGlobal<f32>(0x101610a8u);
    const u32 timer_reset_bits = detail::readGlobal<u32>(0x1016109cu);
    const u32 zero_bits = detail::readGlobal<u32>(0x1016108cu);

    if (phys != nullptr) {
        const void* mat_pair = botw::abi::call<const void*>(0x0344bf90u, phys);
        botw::GuestLocal<std::array<be<u32>, 3>> mat_mask{};
        detail::writeField<u32>(mat_mask.ptr(), 0x00, detail::readField<u32>(mat_pair, 0x00));
        detail::writeField<u32>(mat_mask.ptr(), 0x04, detail::readField<u32>(mat_pair, 0x04));
        detail::writeField<u32>(mat_mask.ptr(), 0x08, 0x102b3138u);

        if (botw::abi::call<u32>(0x02b11dccu, mat_mask.ptr()) != 0u) {
            botw::abi::call<void>(0x03713120u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x42u,
                                  10u, 1u, 0u);
            detail::writeField<u32>(this, 0x1b8, timer_reset_bits);
            botw::abi::call<void>(0x0333bcecu, mat_mask.ptr(), 2u);
        } else {
            botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x1b8), step_f);
            if (detail::readField<f32>(this, 0x1b8) < zero_f) {
                botw::abi::call<void>(0x03713120u, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                      0x42u, 10u, 0u, 0u);
            }
            botw::abi::call<void>(0x0333bcecu, mat_mask.ptr(), 2u);
        }
    }

    bool has_vel = false;
    botw::GuestLocal<sead::SafeString> state_move(sead::SafeString::fromGuestAddr(0x101610b8u));
    if (botw::abi::call<u32>(0x037b82e8u, this, state_move.ptr()) != 0u && phys != nullptr) {
        botw::GuestLocal<sead::Vector3f> vel;
        botw::abi::call<void>(0x0344a890u, phys, vel.ptr());
        const f32 vx = vel->x;
        const f32 vz = vel->z;
        if (vx != zero_f || vz != zero_f)
            has_vel = true;
    }

    u32 state_bit = 0u;
    if (has_vel) {
        botw::GuestLocal<sead::Vector3f> hit_pos;
        detail::writeField<u32>(hit_pos.ptr(), 0x00, zero_bits);
        detail::writeField<u32>(hit_pos.ptr(), 0x04, zero_bits);
        detail::writeField<u32>(hit_pos.ptr(), 0x08, zero_bits);

        void* actor_cur = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> actor_pos;
        detail::writeField<u32>(actor_pos.ptr(), 0x00, detail::readField<u32>(actor_cur, 0x204));
        detail::writeField<u32>(actor_pos.ptr(), 0x04, detail::readField<u32>(actor_cur, 0x214));
        detail::writeField<u32>(actor_pos.ptr(), 0x08, detail::readField<u32>(actor_cur, 0x224));

        const u32 found = botw::abi::call<u32>(0x029579ecu, actor_pos.ptr(), hit_pos.ptr());
        const u32 timer_init_bits = detail::readGlobal<u32>(0x10161094u);
        if (found != 0u) {
            const auto* ret_pos = detail::ptrOf(mSunazarashiReturnPos_a);
            const f32 dx = hit_pos->x - static_cast<f32>(ret_pos->x);
            const f32 dz = hit_pos->z - static_cast<f32>(ret_pos->z);
            const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
            const f32 min_dist = detail::readGlobal<f32>(0x101610b0u);
            f32 dist = 0.0f;
            if (dist_sq > zero_f) {
                const f32 half_c = detail::readGlobal<f32>(0x101610acu);
                const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(dist_sq)));
                const f32 inv = -std::fmaf(est * est, dist_sq, -min_dist) * (est * half_c);
                dist = inv * dist_sq;
            } else {
                dist = zero_f * dist_sq;
            }

            if (dist < min_dist) {
                detail::writeField<u32>(this, 0x1ac, zero_bits);
                detail::writeField<u32>(this, 0x1a8, zero_bits);
                detail::writeField<u32>(this, 0x1b0, timer_init_bits);
                state_bit = botw::abi::call<u32>(
                    0x0370f0d8u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x42u, 10u);
            } else {
                botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x1a8));
                if (botw::abi::call<u32>(0x0379253cu, detail::fieldPtr(this, 0x1a8), timer_reset) !=
                    0u) {
                    detail::writeField<u32>(this, 0x1a0,
                                            detail::readField<u32>(hit_pos.ptr(), 0x04));
                    detail::writeField<u32>(this, 0x1a4,
                                            detail::readField<u32>(hit_pos.ptr(), 0x08));
                    detail::writeField<u32>(this, 0x19c,
                                            detail::readField<u32>(hit_pos.ptr(), 0x00));
                    state_bit = botw::abi::call<u32>(
                        0x0370f0d8u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x42u, 10u);
                } else if (botw::abi::call<u32>(0x0379253cu, detail::fieldPtr(this, 0x1a8),
                                                detail::readGlobal<f32>(0x101610b4u)) != 0u) {
                    auto* dst_pos = detail::ptrOf(mSunazarashiReturnPos_a);
                    detail::writeField<u32>(dst_pos, 0x00, detail::readField<u32>(this, 0x19c));
                    detail::writeField<u32>(dst_pos, 0x04, detail::readField<u32>(this, 0x1a0));
                    detail::writeField<u32>(dst_pos, 0x08, detail::readField<u32>(this, 0x1a4));
                    detail::writeField<u32>(this, 0x1b0, timer_init_bits);
                    detail::writeField<u32>(this, 0x1a8, zero_bits);
                    detail::writeField<u32>(this, 0x1ac, zero_bits);
                    state_bit = botw::abi::call<u32>(
                        0x0370f0d8u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x42u, 10u);
                } else {
                    state_bit = botw::abi::call<u32>(
                        0x0370f0d8u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x42u, 10u);
                }
            }
        } else {
            detail::writeField<u32>(this, 0x1ac, zero_bits);
            detail::writeField<u32>(this, 0x1a8, zero_bits);
            detail::writeField<u32>(this, 0x1b0, timer_init_bits);
            state_bit = botw::abi::call<u32>(
                0x0370f0d8u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x42u, 10u);
        }
    } else {
        state_bit = botw::abi::call<u32>(0x0370f0d8u, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                         0x42u, 10u);
    }

    botw::GuestLocal<sead::SafeString> state_hang(sead::SafeString::fromGuestAddr(0x101610d0u));
    if (botw::abi::call<u32>(0x037b82e8u, this, state_hang.ptr()) != 0u) {
        bool enable_hang = false;
        if (detail::readBool(*detail::ptrOf(mEnableHangAlways_s)) && state_bit != 0u) {
            botw::GuestLocal<sead::SafeString> sub_hang(
                sead::SafeString::fromGuestAddr(0x101610c0u));
            if (botw::abi::call<u32>(0x037b83f0u, this, sub_hang.ptr()) != 0u)
                enable_hang = true;
        }
        botw::GuestLocal<sead::SafeString> grab_str(sead::SafeString::fromGuestAddr(0x101610c8u));
        if (enable_hang)
            botw::abi::call<void>(0x0339bd18u, detail::ptrOf(mActor), grab_str.ptr());
        else
            botw::abi::call<void>(0x0339bd38u, detail::ptrOf(mActor), grab_str.ptr());
        reinterpret_cast<PreyRoot*>(this)->PreyRoot::calc_();
        return;
    }

    botw::GuestLocal<sead::SafeString> state_wait(sead::SafeString::fromGuestAddr(0x101610e0u));
    if (botw::abi::call<u32>(0x037b82e8u, this, state_wait.ptr()) != 0u) {
        botw::GuestLocal<sead::SafeString> grab_str(sead::SafeString::fromGuestAddr(0x101610c8u));
        if (detail::readBool(*detail::ptrOf(mEnableHangAlways_s)) && state_bit != 0u) {
            botw::abi::call<void>(0x0339bd18u, detail::ptrOf(mActor), grab_str.ptr());
            detail::writeField<u32>(this, 0x1b4, detail::readGlobal<u32>(0x10161098u));
        } else {
            botw::abi::call<void>(0x0339bd38u, detail::ptrOf(mActor), grab_str.ptr());
            if (state_bit == 0u) {
                botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x1b4), step_f);
                reinterpret_cast<PreyRoot*>(this)->PreyRoot::calc_();
                return;
            }
            detail::writeField<u32>(this, 0x1b4, detail::readGlobal<u32>(0x10161098u));
        }
    }

    reinterpret_cast<PreyRoot*>(this)->PreyRoot::calc_();
}

void SunazarashiRoot::loadParams_() {
    botw::abi::call<void>(0x027fc594u, this); // uking::ai::PreyRoot::loadParams_
    getStaticParam(&mStunNoiseLevel_s, "StunNoiseLevel");
    getStaticParam(&mClashSpeed_s, "ClashSpeed");
    getStaticParam(&mClashAngle_s, "ClashAngle");
    getStaticParam(&mEnableHangAlways_s, "EnableHangAlways");
    getMapUnitParam(&mForbidSystemDeleteDistance_m, "ForbidSystemDeleteDistance");
    getAITreeVariable(&mSunazarashiReturnPos_a, "SunazarashiReturnPos");
}

void SunazarashiRoot::leave_() { botw::abi::call<void>(0x027fc514u, this); }

bool SunazarashiRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd28u, 0x1048dd24u, 0x1016107cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bb18u, 0x1048bb1cu, 0x1016101cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016100cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10160ffcu>>(type);
}

BOTW_EXPORT(0x029085b4, &SunazarashiRoot::enter_);
BOTW_EXPORT(0x0290884c, &SunazarashiRoot::calc_);
BOTW_EXPORT(0x02908d34, &SunazarashiRoot::loadParams_);

BOTW_EXPORT(0x02908d30, &SunazarashiRoot::leave_);
BOTW_EXPORT(0x02909e28, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02909e84, &SunazarashiRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

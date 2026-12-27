// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShootingStartFlying.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"
#include "math/seadVector.h"

namespace uking::action {

namespace {

struct RaycastBuf {
    u8 raw[0xa0]{};
};

using detail::getWorldDelta;
using detail::rsqrtFast;

[[maybe_unused]] void* getShootingStarSub() {
    void* mgr = detail::readGlobalPtr(0x1047be88u);
    if (mgr == nullptr)
        return nullptr;
    if (detail::readField<u32>(mgr, 0x45c) <= 2u)
        return nullptr;
    void* arr = detail::readPtr(mgr, 0x464);
    return detail::readPtr(arr, 8);
}

} // namespace

void ShootingStartFlying::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 k_zero = detail::readGlobal<f32>(0x1009de0cu);
    detail::writeField<f32>(this, 0x38, k_zero);
    detail::writeField<f32>(this, 0x3c, k_zero);
    detail::writeField<f32>(this, 0x40, k_zero);

    botw::GuestLocal<sead::Vector3f> dir{};
    botw::abi::call<void>(0x03192054u, dir.ptr());
    dir->y = k_zero;
    const f32 dx = static_cast<f32>(dir->x);
    const f32 dz = static_cast<f32>(dir->z);
    const f32 len_sq = std::fmaf(dx, dx, dz * dz);
    const f32 k_half = detail::readGlobal<f32>(0x1009de04u);
    if (len_sq > k_zero) {
        const f32 inv = rsqrtFast(len_sq);
        dir->x = dx * inv;
        dir->y = static_cast<f32>(dir->y) * inv;
        dir->z = dz * inv;
    }

    const f32 min_vel = static_cast<f32>(*detail::ptrOf(mInitialVelocityMin_s));
    const f32 max_vel = static_cast<f32>(*detail::ptrOf(mInitialVelocityMax_s));
    const f32 diff = max_vel - min_vel;
    void* rng = detail::readGlobalPtr(0x1046c948u);
    const u32 rand_u1 = botw::abi::call<u32>(0x030c499cu, rng);
    const f32 k_one = detail::readGlobal<f32>(0x1009de08u);
    const f32 k_scale = detail::readGlobal<f32>(0x1009de44u);
    const f32 rf1 = std::bit_cast<f32>((rand_u1 >> 9u) | 0x3f800000u) - k_one;
    const f32 speed = std::fmaf(rf1, diff, min_vel) * k_scale;

    botw::GuestLocal<sead::Vector3f> vel{};
    vel->x = static_cast<f32>(dir->x) * speed;
    vel->y = static_cast<f32>(dir->y) * speed;
    vel->z = static_cast<f32>(dir->z) * speed;

    botw::GuestLocal<detail::LocalStorage<0x30u>> mtx{};
    detail::copyWords(mtx.ptr(), detail::globalPtr(0x10549864u), 12u);

    const f32 half_range = static_cast<f32>(*detail::ptrOf(mInitialAngleRange_s)) * k_half;
    const f32 neg_half = -half_range;
    const f32 range_span = half_range - neg_half;
    const u32 rand_u2 = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
    const f32 rf2 = std::bit_cast<f32>((rand_u2 >> 9u) | 0x3f800000u) - k_one;
    const f32 angle = std::fmaf(rf2, range_span, neg_half);

    botw::abi::call<void>(0x02017804u, mtx.ptr(), detail::globalPtr(0x10549de8u), angle);
    botw::abi::call<void>(0x03c6fe08u, mtx.ptr(), vel.ptr(), vel.ptr());
    botw::abi::call<void>(0x03799990u, detail::ptrOf(mActor), vel.ptr(),
                          detail::globalPtr(0x10549dd0u));
}

void ShootingStartFlying::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u)
        return;
    if (detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u)
        return;

    if (botw::abi::call<u32>(0x023b2068u, this) != 0u)
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x38), 1.0f);
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x3c), 1.0f);

    botw::abi::call<void>(0x0348cfa4u, detail::readPtr(detail::ptrOf(mActor), 0xf4),
                          static_cast<f32>(*detail::ptrOf(mGravity_s)));

    if (void* sub = getShootingStarSub(); sub != nullptr) {
        if (botw::abi::call<u32>(0x0364f30cu, sub) != 0u) {
            void* actor = detail::ptrOf(mActor);
            const f32 ax = detail::readField<f32>(actor, 0x204);
            const f32 ay = detail::readField<f32>(actor, 0x214);
            const f32 az = detail::readField<f32>(actor, 0x224);
            const auto* target = botw::abi::call<const sead::Vector3f*>(0x0364f318u, sub);
            f32 dx = static_cast<f32>(target->x) - ax;
            f32 dy = static_cast<f32>(target->y) - ay;
            f32 dz = static_cast<f32>(target->z) - az;
            const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
            if (len_sq > 0.0f) {
                const f32 inv = rsqrtFast(len_sq);
                dx *= inv;
                dy *= inv;
                dz *= inv;
            }
            void* actor2 = detail::ptrOf(mActor);
            void* sub_f4 = detail::readPtr(actor2, 0xf4);
            const f32 ax2 = detail::readField<f32>(actor2, 0x204);
            const f32 ay2 = detail::readField<f32>(actor2, 0x214);
            const f32 az2 = detail::readField<f32>(actor2, 0x224);
            const f32 init_vel = static_cast<f32>(*detail::ptrOf(mInitialVelocityMax_s));
            botw::GuestLocal<sead::Vector3f> aim_pos{};
            aim_pos->x = ax2 + dx * init_vel;
            aim_pos->y = ay2 + dy * init_vel;
            aim_pos->z = az2 + dz * init_vel;
            botw::abi::call<void>(0x0348a4bcu, sub_f4, aim_pos.ptr(), 0u, 1.1920928955078125e-07f);
        }
    }

    botw::GuestLocal<sead::Vector3f> vel{};
    vel->x = -detail::readGlobal<f32>(0x10549de8u);
    vel->y = -detail::readGlobal<f32>(0x10549decu);
    vel->z = -detail::readGlobal<f32>(0x10549df0u);

    void* actor = detail::ptrOf(mActor);
    const f32 avx = detail::readField<f32>(actor, 0x25c);
    if (avx != 0.0f || detail::readField<f32>(actor, 0x260) != 0.0f ||
        detail::readField<f32>(actor, 0x264) != 0.0f) {
        vel->x = detail::readField<f32>(actor, 0x25c);
        vel->y = detail::readField<f32>(actor, 0x260);
        vel->z = detail::readField<f32>(actor, 0x264);
    } else {
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x40), 1.0f);
    }

    if (detail::readField<f32>(this, 0x40) > 60.0f)
        detail::setFailed(this);

    bool play_tail = true;
    if (!(static_cast<f32>(vel->y) > 0.0f)) {
        botw::GuestLocal<RaycastBuf> raycast{};
        botw::GuestLocal<be<s32>> layer{};
        *layer = 15;
        botw::abi::call<void>(0x034cc1f8u, raycast.ptr(), 0u, layer.ptr());
        static constexpr s32 kLayerIds[] = {8, 2, 10, 9, 16, 6};
        for (s32 id : kLayerIds) {
            *layer = id;
            botw::abi::call<void>(0x034c9b4cu, raycast.ptr(), layer.ptr());
        }

        void* cur_actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> pos{};
        pos->x = detail::readField<f32>(cur_actor, 0x204);
        pos->y = detail::readField<f32>(cur_actor, 0x214);
        pos->z = detail::readField<f32>(cur_actor, 0x224);

        const f32 dt = getWorldDelta();
        const f32 speed = botw::abi::call<f32>(0x03c6fcf0u, vel.ptr());
        const f32 ray_len = std::fmaf(speed, dt, 1.0f);
        botw::abi::call<void>(0x034c9e7cu, raycast.ptr(), pos.ptr(), vel.ptr(), ray_len);

        if (botw::abi::call<u32>(0x034cc2ccu, raycast.ptr(), 0u) != 0u) {
            botw::GuestLocal<sead::Vector3f> hit_pos{};
            botw::abi::call<void>(0x034c9f68u, raycast.ptr(), hit_pos.ptr());

            botw::GuestLocal<be<f32>> ground_y{};
            botw::GuestLocal<be<f32>> water_y{};
            *ground_y = -1.0f;
            *water_y = -1.0f;
            const bool has_ground =
                botw::abi::call<u32>(0x02b636b4u, ground_y.ptr(), hit_pos.ptr()) != 0u;
            const bool has_water =
                botw::abi::call<u32>(0x02b639bcu, water_y.ptr(), hit_pos.ptr()) != 0u;
            const f32 max_depth = static_cast<f32>(*detail::ptrOf(mMaxWaterDepth_s));
            f32 depth = -1.0f;
            if (has_water && has_ground)
                depth = static_cast<f32>(*water_y) - static_cast<f32>(*ground_y);

            if (depth > max_depth || botw::abi::call<u32>(0x023b2264u, this, hit_pos.ptr()) == 0u) {
                detail::setFailed(this);
            } else {
                detail::writeField<u8>(detail::ptrOf(mActor), 0x434, 1u);
                const f32 look_t = detail::readField<f32>(this, 0x38);
                const f32 total_t = detail::readField<f32>(this, 0x3c);
                const f32 look_pct = (look_t / total_t) * 100.0f;
                const f32 req_pct = static_cast<f32>(*detail::ptrOf(mLookSuccessRate_s));
                play_tail = false;
                if (look_pct > req_pct) {
                    if (void* notify_sub = getShootingStarSub(); notify_sub != nullptr) {
                        botw::GuestLocal<sead::Vector3f> notify_pos{};
                        notify_pos->x = hit_pos->x;
                        notify_pos->y = hit_pos->y;
                        notify_pos->z = hit_pos->z;
                        botw::abi::call<void>(0x0364f218u, notify_sub, notify_pos.ptr());
                    }
                    detail::setFinished(this);
                } else {
                    detail::setFailed(this);
                }
            }
        }
        botw::abi::call<void>(0x034cc278u, raycast.ptr(), 2u);
    }

    if (play_tail) {
        botw::abi::call<void>(0x0383ea00u, detail::ptrOf(mActor), detail::globalPtr(0x1009debcu),
                              2u, detail::fieldPtr(this, 0x28));
    }
}

bool ShootingStartFlying::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a5f0u, 0x1048a5ecu, 0x1009de30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009de20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009de10u>>(type);
}

bool ShootingStartFlying::init_(sead::Heap* heap) { return true; }

void ShootingStartFlying::leave_() {}

void ShootingStartFlying::loadParams_() {
    getStaticParam(&mInitialVelocityMax_s, "InitialVelocityMax");
    getStaticParam(&mInitialVelocityMin_s, "InitialVelocityMin");
    getStaticParam(&mInitialAngleRange_s, "InitialAngleRange");
    getStaticParam(&mLookSuccessRate_s, "LookSuccessRate");
    getStaticParam(&mMaxWaterDepth_s, "MaxWaterDepth");
    getStaticParam(&mGravity_s, "Gravity");
}

BOTW_EXPORT(0x023b1e54, &ShootingStartFlying::enter_);
BOTW_EXPORT(0x023b25e0, &ShootingStartFlying::calc_);
BOTW_EXPORT(0x023b2de0, &ShootingStartFlying::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b1df8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023b1e4c, &ShootingStartFlying::init_);
BOTW_EXPORT(0x023b2bf4, &ShootingStartFlying::leave_);
BOTW_EXPORT(0x023b2bf8, &ShootingStartFlying::loadParams_);

} // namespace uking::action

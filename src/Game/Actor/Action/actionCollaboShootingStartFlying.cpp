// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCollaboShootingStartFlying.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include <array>
#include <bit>
#include <cmath>
#include <cstring>

namespace uking::action {

namespace {

struct CollaboActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mRigidF4{};
};
BOTW_CHECK_OFFSET(CollaboActorView, mRigidF4, 0xf4);

} // namespace

void CollaboShootingStartFlying::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mVec3c.x = 0.0f;
    mVec3c.y = 0.0f;
    mVec3c.z = 0.0f;
    const f32 maxT = static_cast<f32>(*detail::ptrOf(mMaxTime_s));
    const f32 minT = static_cast<f32>(*detail::ptrOf(mMinTime_s));
    const f32 diff = maxT - minT;
    auto* rng = detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046c948u)));
    const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
    const f32 rf = std::bit_cast<f32>((r >> 9) | 0x3f800000u) - 1.0f;
    mDuration48 = std::fmaf(rf, diff, minT) * 30.0f;
    botw::abi::call<void>(0x0214790cu, this);
    auto* actor = reinterpret_cast<CollaboActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x0348cfa4u, detail::ptrOf(actor->mRigidF4), 0.0f);
}

bool CollaboShootingStartFlying::init_(sead::Heap* heap) { return true; }

void CollaboShootingStartFlying::leave_() {}

void CollaboShootingStartFlying::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    const u32 timer_ready = botw::abi::call<u32>(0x02147b88u, this);
    const f32 step = detail::readGlobal<f32>(0x1002cf74u);
    if (timer_ready != 0u) {
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x3c), step);
    }
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x40), step);

    std::array<u32, 3> dir_bits{
        std::bit_cast<u32>(-detail::readGlobal<f32>(0x10549de8u)),
        std::bit_cast<u32>(-detail::readGlobal<f32>(0x10549decu)),
        std::bit_cast<u32>(-detail::readGlobal<f32>(0x10549df0u)),
    };
    const f32 zero_f = detail::readGlobal<f32>(0x1002cf64u);
    void* actor = detail::ptrOf(mActor);
    if (detail::readField<f32>(actor, 0x25c) == zero_f &&
        detail::readField<f32>(actor, 0x260) == zero_f &&
        detail::readField<f32>(actor, 0x264) == zero_f) {
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x44), step);
        if (detail::readField<f32>(this, 0x44) > detail::readGlobal<f32>(0x1002cfe0u)) {
            detail::setFailed(this);
        }
    } else {
        dir_bits[0] = detail::readField<u32>(actor, 0x25c);
        dir_bits[1] = detail::readField<u32>(actor, 0x260);
        dir_bits[2] = detail::readField<u32>(actor, 0x264);
        if (detail::readField<f32>(this, 0x44) > detail::readGlobal<f32>(0x1002cfe0u)) {
            detail::setFailed(this);
        }
    }

    bool need_notify = true;
    const f32 dir_y = std::bit_cast<f32>(dir_bits[1]);
    if (!(dir_y > zero_f)) {
        botw::GuestLocal<std::array<u8, 0x9cu>> query{};
        botw::GuestLocal<std::array<be<u32>, 7>> layer_ids{};
        (*layer_ids)[0] = 0xfu;
        botw::abi::call<void>(0x034cc1f8u, query.ptr(), 0u, &(*layer_ids)[0]);
        (*layer_ids)[1] = 8u;
        botw::abi::call<void>(0x034c9b4cu, query.ptr(), &(*layer_ids)[1]);
        (*layer_ids)[2] = 2u;
        botw::abi::call<void>(0x034c9b4cu, query.ptr(), &(*layer_ids)[2]);
        (*layer_ids)[3] = 10u;
        botw::abi::call<void>(0x034c9b4cu, query.ptr(), &(*layer_ids)[3]);
        (*layer_ids)[4] = 9u;
        botw::abi::call<void>(0x034c9b4cu, query.ptr(), &(*layer_ids)[4]);
        (*layer_ids)[5] = 16u;
        botw::abi::call<void>(0x034c9b4cu, query.ptr(), &(*layer_ids)[5]);
        (*layer_ids)[6] = 6u;
        botw::abi::call<void>(0x034c9b4cu, query.ptr(), &(*layer_ids)[6]);

        botw::GuestLocal<sead::Vector3f> ray_dir{};
        detail::writeField<u32>(ray_dir.ptr(), 0x0, dir_bits[0]);
        detail::writeField<u32>(ray_dir.ptr(), 0x4, dir_bits[1]);
        detail::writeField<u32>(ray_dir.ptr(), 0x8, dir_bits[2]);
        const f32 dx = std::bit_cast<f32>(dir_bits[0]);
        const f32 dz = std::bit_cast<f32>(dir_bits[2]);
        const f32 sq_len = std::fmaf(dz, dz, std::fmaf(dx, dx, dir_y * dir_y));
        f32 ray_len = sq_len;
        if (sq_len > zero_f) {
            const f32 inv_len = detail::invSqrt(sq_len);
            ray_dir->x = dx * inv_len;
            ray_dir->y = dir_y * inv_len;
            ray_dir->z = dz * inv_len;
            ray_len = sq_len * inv_len;
        }

        void* world_mgr = detail::readGlobalPtr(0x1047c258u);
        void* cur_actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> ray_origin{};
        detail::writeField<u32>(ray_origin.ptr(), 0x0, detail::readField<u32>(cur_actor, 0x204));
        detail::writeField<u32>(ray_origin.ptr(), 0x4, detail::readField<u32>(cur_actor, 0x214));
        detail::writeField<u32>(ray_origin.ptr(), 0x8, detail::readField<u32>(cur_actor, 0x224));

        const u32 core_id = botw::abi::call<u32>(0x020077c4u);
        const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
        const s32 slot_off = 0xc0 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
        void* frame_ptr = detail::readPtr(world_mgr, slot_off);
        const f32 world_dt = detail::readField<f32>(frame_ptr, 0);
        const f32 cast_dist = std::fmaf(ray_len, world_dt, step);

        botw::abi::call<void>(0x034c9e7cu, query.ptr(), ray_origin.ptr(), ray_dir.ptr(), cast_dist);
        if (botw::abi::call<u32>(0x034cc2ccu, query.ptr(), 0u) != 0u) {
            botw::GuestLocal<sead::Vector3f> hit_pos{};
            botw::abi::call<void>(0x034c9f68u, query.ptr(), hit_pos.ptr());

            const u32 init_depth_bits = detail::readGlobal<u32>(0x1002cfe4u);
            botw::GuestLocal<be<f32>> ground_y{};
            botw::GuestLocal<be<f32>> water_y{};
            detail::writeField<u32>(ground_y.ptr(), 0, init_depth_bits);
            detail::writeField<u32>(water_y.ptr(), 0, init_depth_bits);
            const u32 has_ground = botw::abi::call<u32>(0x02b636b4u, ground_y.ptr(), hit_pos.ptr());
            const u32 has_water = botw::abi::call<u32>(0x02b639bcu, water_y.ptr(), hit_pos.ptr());
            f32 depth = std::bit_cast<f32>(init_depth_bits);
            if (has_water != 0u && has_ground != 0u) {
                depth = static_cast<f32>(*water_y) - static_cast<f32>(*ground_y);
            }

            void* target_obj = botw::abi::call<void*>(0x03638aacu, &mStarIdHash);
            if (target_obj == nullptr) {
                botw::abi::call<void>(0x034cc278u, query.ptr(), 2u);
                return;
            }

            const f32 dz_t =
                detail::readField<f32>(target_obj, 0x3c) - static_cast<f32>(hit_pos->z);
            const f32 dx_t =
                detail::readField<f32>(target_obj, 0x34) - static_cast<f32>(hit_pos->x);
            const f32 dist_sq = std::fmaf(dx_t, dx_t, dz_t * dz_t);
            if (depth > zero_f || botw::abi::call<u32>(0x02147d84u, this, hit_pos.ptr()) == 0u) {
                detail::setFailed(this);
            } else {
                const f32 rad_a = botw::abi::call<f32>(0x0363af8cu);
                const f32 rad_b = botw::abi::call<f32>(0x0363af8cu);
                if (dist_sq > rad_a * rad_b) {
                    detail::setFailed(this);
                } else {
                    detail::writeField<u8>(detail::ptrOf(mActor), 0x434, 1u);
                    const f32 cur_t = detail::readField<f32>(this, 0x3c);
                    const f32 max_t = detail::readField<f32>(this, 0x40);
                    const f32 ratio = (cur_t / max_t) * detail::readGlobal<f32>(0x1002cfe8u);
                    const f32 rate = static_cast<f32>(*detail::ptrOf(mLookSuccessRate_s));
                    need_notify = false;
                    if (!(ratio > rate)) {
                        detail::setFailed(this);
                    } else {
                        botw::abi::call<void>(0x03639754u, target_obj, 1u);
                        detail::setFinished(this);
                    }
                }
            }
        }
        botw::abi::call<void>(0x034cc278u, query.ptr(), 2u);
    }

    if (need_notify) {
        botw::abi::call<void>(0x0383ea00u, detail::ptrOf(mActor), detail::globalPtr(0x1002cfecu),
                              2u, detail::fieldPtr(this, 0x2c));
    }
    botw::abi::call<void>(0x0214790cu, this);
}

void CollaboShootingStartFlying::loadParams_() {
    getStaticParam(&mMaxTime_s, "InitialVelocityMax");
    getStaticParam(&mMinTime_s, "InitialVelocityMin");
    getStaticParam(&mLookSuccessRate_s, "LookSuccessRate");
    getAITreeVariable(&mCollaboShootingStarId_a, "CollaboShootingStarId");
    auto* star_id = detail::ptrOf(mCollaboShootingStarId_a);
    detail::vcallAt<void>(star_id, 0x04, 0x1c);
    botw::GuestLocal<sead::SafeString> tmp(star_id->cstr());
    botw::abi::call<void>(0x030b0cb8u, &mStarIdName, tmp.ptr());
    detail::vcallAt<void>(tmp.ptr(), 0x04, 0x1c);
    mStarIdHash = botw::abi::call<u32>(0x030c5d30u, tmp->cstr());
}

bool CollaboShootingStartFlying::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487cf4u, 0x10487cf0u, 0x1002cf54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002cf44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002cf34u>>(type);
}

BOTW_EXPORT(0x021478b0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02147904, &CollaboShootingStartFlying::init_);
BOTW_EXPORT(0x02147aa4, &CollaboShootingStartFlying::enter_);
BOTW_EXPORT(0x02148100, &CollaboShootingStartFlying::calc_);
BOTW_EXPORT(0x021485f4, &CollaboShootingStartFlying::leave_);
BOTW_EXPORT(0x021485f8, &CollaboShootingStartFlying::loadParams_);
BOTW_EXPORT(0x021487f8, &CollaboShootingStartFlying::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossDemoWarp.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct WarpMatrix33Raw {
    be<u32> m[9]{};
};
BOTW_CHECK_SIZE(WarpMatrix33Raw, 0x24);

struct WarpMatrix34Raw {
    be<u32> m[12]{};
};
BOTW_CHECK_SIZE(WarpMatrix34Raw, 0x30);

f32 getWarpDeltaTime() {
    void* world_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core = botw::abi::call<u32>(0x020077c4u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core * 4u);
    const s32 offset = 0xc0 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    void* dt_ptr = detail::readPtr(world_mgr, offset);
    return detail::readField<f32>(dt_ptr, 0);
}

void copyVec3Words(void* dst, const void* src) {
    detail::writeField<u32>(dst, 0x0, detail::readField<u32>(src, 0x0));
    detail::writeField<u32>(dst, 0x4, detail::readField<u32>(src, 0x4));
    detail::writeField<u32>(dst, 0x8, detail::readField<u32>(src, 0x8));
}

} // namespace

void LastBossDemoWarp::calc_() {
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr)
        return;

    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x20));
    const f32 timer = detail::readField<f32>(this, 0x20);
    const f32 min_time = detail::readGlobal<f32>(0x10077408u);
    if (!(timer > min_time)) {
        botw::abi::call<void>(0x0344bafcu, body);
        if (void* sub = detail::readPtr(detail::ptrOf(mActor), 0x3a0); sub != nullptr)
            botw::abi::call<void>(0x034c0e98u, sub);
        botw::abi::call<void>(0x0344b964u, body, detail::fieldPtr(this, 0x34));
        botw::abi::call<void>(0x0344ae90u, body, detail::globalPtr(0x10549dd0u));
        botw::abi::call<void>(0x0344afc8u, body, detail::globalPtr(0x10549dd0u));
        setFinished();
        return;
    }

    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> pos{};
    detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));

    botw::GuestLocal<sead::Vector3f> dst_pos{};
    detail::writeField<u32>(dst_pos.ptr(), 0x0, detail::readField<u32>(this, 0x40));
    detail::writeField<u32>(dst_pos.ptr(), 0x4, detail::readField<u32>(this, 0x50));
    detail::writeField<u32>(dst_pos.ptr(), 0x8, detail::readField<u32>(this, 0x60));

    const f32 warp_time = static_cast<f32>(*detail::ptrOf(mWarpTime_s));
    f32 ratio = detail::readGlobal<f32>(0x1007740cu) / warp_time;
    const f32 max_ratio = detail::readGlobal<f32>(0x10077410u);
    const f32 min_ratio = detail::readGlobal<f32>(0x10077414u);
    if (ratio < min_ratio)
        ratio = min_ratio;
    else if (ratio > max_ratio)
        ratio = max_ratio;

    f32 speed_factor = detail::readGlobal<f32>(0x10077418u);
    const f32 end_ratio_num = detail::readGlobal<f32>(0x1007741cu);
    const f32 accel_end_t = warp_time * detail::readGlobal<f32>(0x10077420u);
    const f32 decel_start_t = warp_time * detail::readGlobal<f32>(0x10077428u);

    botw::GuestLocal<sead::Vector3f> prev_pos{};
    f32 move_blend = 0.0f;
    if (!(timer > accel_end_t)) {
        speed_factor = detail::readField<f32>(this, 0x30);
        const f32 pow_val = botw::abi::call<f32>(0x0421067cu, detail::readGlobal<f32>(0x10077424u),
                                                 getWarpDeltaTime());
        const f32 cur_rate = detail::readField<f32>(this, 0x2c);
        const f32 updated_rate = std::fmaf(max_ratio - cur_rate, max_ratio - pow_val, cur_rate);
        detail::writeField<f32>(this, 0x2c, updated_rate);
        copyVec3Words(prev_pos.ptr(), pos.ptr());
        const f32 dt = getWarpDeltaTime();
        move_blend = max_ratio - botw::abi::call<f32>(0x0421067cu, max_ratio - updated_rate, dt);
    } else if (timer > decel_start_t) {
        const f32 target_rate = end_ratio_num / warp_time;
        const f32 pow_val = botw::abi::call<f32>(0x0421067cu, detail::readGlobal<f32>(0x1007742cu),
                                                 getWarpDeltaTime());
        const f32 cur_rate = detail::readField<f32>(this, 0x2c);
        const f32 updated_rate = std::fmaf(target_rate - cur_rate, max_ratio - pow_val, cur_rate);
        detail::writeField<f32>(this, 0x2c, updated_rate);
        copyVec3Words(prev_pos.ptr(), pos.ptr());
        const f32 dt = getWarpDeltaTime();
        move_blend = max_ratio - botw::abi::call<f32>(0x0421067cu, max_ratio - updated_rate, dt);
    } else {
        copyVec3Words(prev_pos.ptr(), pos.ptr());
        const f32 dt = getWarpDeltaTime();
        move_blend = max_ratio - botw::abi::call<f32>(0x0421067cu, max_ratio - ratio, dt);
    }

    const f32 max_step = speed_factor * getWarpDeltaTime();
    const f32 min_step = detail::readGlobal<f32>(0x10077430u) * getWarpDeltaTime();

    botw::GuestLocal<sead::Vector3f> delta{};
    delta->x = static_cast<f32>(dst_pos->x) - static_cast<f32>(pos->x);
    delta->y = static_cast<f32>(dst_pos->y) - static_cast<f32>(pos->y);
    delta->z = static_cast<f32>(dst_pos->z) - static_cast<f32>(pos->z);

    const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, delta.ptr());
    const f32 zero_eps = detail::readGlobal<f32>(0x100773e0u);
    if (dist > min_step) {
        const f32 step_dist = botw::abi::call<f32>(0x03c6fcf0u, delta.ptr()) * move_blend;
        if (step_dist > max_step) {
            const f32 len_sq =
                std::fmaf(static_cast<f32>(delta->z), static_cast<f32>(delta->z),
                          std::fmaf(static_cast<f32>(delta->x), static_cast<f32>(delta->x),
                                    static_cast<f32>(delta->y) * static_cast<f32>(delta->y)));
            if (len_sq > zero_eps) {
                const f32 scale = detail::scaledInvSqrt(len_sq, max_step);
                delta->x = static_cast<f32>(delta->x) * scale;
                delta->y = static_cast<f32>(delta->y) * scale;
                delta->z = static_cast<f32>(delta->z) * scale;
            }
        } else if (step_dist < min_step) {
            const f32 len_sq =
                std::fmaf(static_cast<f32>(delta->z), static_cast<f32>(delta->z),
                          std::fmaf(static_cast<f32>(delta->x), static_cast<f32>(delta->x),
                                    static_cast<f32>(delta->y) * static_cast<f32>(delta->y)));
            if (len_sq > zero_eps) {
                const f32 scale = detail::scaledInvSqrt(len_sq, min_step);
                delta->x = static_cast<f32>(delta->x) * scale;
                delta->y = static_cast<f32>(delta->y) * scale;
                delta->z = static_cast<f32>(delta->z) * scale;
            }
        } else {
            delta->x = static_cast<f32>(delta->x) * move_blend;
            delta->y = static_cast<f32>(delta->y) * move_blend;
            delta->z = static_cast<f32>(delta->z) * move_blend;
        }
        pos->x = static_cast<f32>(pos->x) + static_cast<f32>(delta->x);
        pos->y = static_cast<f32>(pos->y) + static_cast<f32>(delta->y);
        pos->z = static_cast<f32>(pos->z) + static_cast<f32>(delta->z);
    } else {
        copyVec3Words(pos.ptr(), dst_pos.ptr());
    }

    const f32 moved_dist = botw::abi::call<f32>(0x03c6fd44u, pos.ptr(), prev_pos.ptr());
    detail::writeField<f32>(this, 0x30, moved_dist);
    botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x64), detail::ptrOf(mActor));

    botw::GuestLocal<WarpMatrix33Raw> target_rot{};
    target_rot->m[0] = detail::readField<u32>(this, 0x34);
    target_rot->m[1] = detail::readField<u32>(this, 0x38);
    target_rot->m[2] = detail::readField<u32>(this, 0x3c);
    target_rot->m[3] = detail::readField<u32>(this, 0x44);
    target_rot->m[4] = detail::readField<u32>(this, 0x48);
    target_rot->m[5] = detail::readField<u32>(this, 0x4c);
    target_rot->m[6] = detail::readField<u32>(this, 0x54);
    target_rot->m[7] = detail::readField<u32>(this, 0x58);
    target_rot->m[8] = detail::readField<u32>(this, 0x5c);

    botw::abi::call<void>(0x02b7fcf4u, detail::fieldPtr(this, 0x64), target_rot.ptr(), min_ratio,
                          detail::readGlobal<f32>(0x10077438u), zero_eps);

    botw::GuestLocal<WarpMatrix34Raw> out_mtx{};
    out_mtx->m[0] = detail::readField<u32>(this, 0x64);
    out_mtx->m[1] = detail::readField<u32>(this, 0x68);
    out_mtx->m[2] = detail::readField<u32>(this, 0x6c);
    out_mtx->m[3] = detail::readField<u32>(pos.ptr(), 0x0);
    out_mtx->m[4] = detail::readField<u32>(this, 0x70);
    out_mtx->m[5] = detail::readField<u32>(this, 0x74);
    out_mtx->m[6] = detail::readField<u32>(this, 0x78);
    out_mtx->m[7] = detail::readField<u32>(pos.ptr(), 0x4);
    out_mtx->m[8] = detail::readField<u32>(this, 0x7c);
    out_mtx->m[9] = detail::readField<u32>(this, 0x80);
    out_mtx->m[10] = detail::readField<u32>(this, 0x84);
    out_mtx->m[11] = detail::readField<u32>(pos.ptr(), 0x8);
    botw::abi::call<void>(0x0344b07cu, body, out_mtx.ptr());
}

bool LastBossDemoWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898d0u, 0x104898ccu, 0x10077380u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10077370u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10077360u>>(type);
}

bool LastBossDemoWarp::init_(sead::Heap* heap) { return true; }

void LastBossDemoWarp::loadParams_() {
    getStaticParam(&mWarpTime_s, "WarpTime");
    getStaticParam(&mIsUpdateHomePos_s, "IsUpdateHomePos");
    getStaticParam(&mWarpAnchorUniqName_s, "WarpAnchorUniqName");
}

BOTW_EXPORT(0x022d01f0, &LastBossDemoWarp::calc_);
BOTW_EXPORT(0x022d0c7c, &LastBossDemoWarp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022cfeb0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022cff04, &LastBossDemoWarp::init_);
BOTW_EXPORT(0x022d0920, &LastBossDemoWarp::loadParams_);

} // namespace uking::action

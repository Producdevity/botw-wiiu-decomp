// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonBeastBeamMove.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

f32 invSqrtWithConsts(f32 x, f32 half_c, f32 three_c) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 est_sq = est * est;
    const f32 half_est = est * half_c;
    const f32 corr = -std::fmaf(est_sq, x, -three_c);
    return corr * half_est;
}

sead::Vector3f negatedWorldUp() {
    const void* up = detail::globalPtr(0x10549de8u);
    return {-detail::readField<f32>(up, 0x0), -detail::readField<f32>(up, 0x4),
            -detail::readField<f32>(up, 0x8)};
}

} // namespace

void GanonBeastBeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x023ba388u, this, params);
    detail::writeField<s32>(this, 0x214, detail::readField<s32>(detail::ptrOf(mRestNumMax_s), 0x0));

    void* actor = detail::ptrOf(mActor);
    const f32 ax = detail::readField<f32>(actor, 0x204);
    const f32 az = detail::readField<f32>(actor, 0x224);

    const void* player_pos = botw::abi::call<const void*>(0x02b62a40u);
    const f32 dz = detail::readField<f32>(player_pos, 0x8) - az;
    const f32 dx = detail::readField<f32>(player_pos, 0x0) - ax;
    const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
    f32 inv = 0.0f;
    if (dist_sq > 0.0f)
        inv = detail::rsqrtFast(dist_sq);

    const f32 half_dist = (inv * dist_sq) * 0.5f;
    const f32 min_limit = detail::readField<f32>(detail::ptrOf(mRestDistMinLimit_s), 0x0);
    const f32 max_limit = detail::readField<f32>(detail::ptrOf(mRestDistLimit_s), 0x0);
    f32 rest_dist;
    if (half_dist < min_limit)
        rest_dist = min_limit;
    else
        rest_dist = half_dist > max_limit ? max_limit : half_dist;
    detail::writeField<f32>(this, 0x208, rest_dist);

    if (detail::readGlobal<u32>(0x1048797cu) == 0u) {
        detail::writeGlobal<u32>(0x1048797cu, 1u);
        detail::writeGlobal<u32>(0x10488f7cu, 0x1005f280u);
    }
    void* cur_actor = detail::ptrOf(mActor);
    if (cur_actor != nullptr &&
        detail::vcallAt<u32>(cur_actor, 0xe8, 0x0c, detail::globalPtr(0x10488f7cu)) != 0u) {
        void* a = detail::ptrOf(mActor);
        detail::writeField<f32>(this, 0x1fc, detail::readField<f32>(a, 0x204));
        detail::writeField<f32>(this, 0x200, detail::readField<f32>(a, 0x214));
        detail::writeField<f32>(this, 0x204, detail::readField<f32>(a, 0x224));
    }

    detail::writeField<f32>(this, 0x20c,
                            detail::readField<f32>(detail::ptrOf(mRestDistMinLimit_s), 0x0));
    detail::writeField<u8>(this, 0x218, 0u);
    detail::writeField<s32>(this, 0x210,
                            detail::readField<s32>(detail::ptrOf(mRestDistTime_s), 0x0));
}

void GanonBeastBeamMove::calc_() {
    botw::abi::call<void>(0x023ba4b4u, this);

    if (detail::readGlobal<u32>(0x1048797cu) == 0u) {
        detail::writeGlobal<u32>(0x1048797cu, 1u);
        detail::writeGlobal<u32>(0x10488f7cu, 0x1005f280u);
    }

    void* actor = detail::ptrOf(mActor);
    if (actor == nullptr ||
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x10488f7cu)) == 0u) {
        return;
    }

    const f32 zero = detail::readGlobal<f32>(0x1005f290u);
    const f32 half_c = detail::readGlobal<f32>(0x1005f294u);
    const f32 ray_dist = detail::readGlobal<f32>(0x1005f29cu);
    const f32 three_c = detail::readGlobal<f32>(0x1005f298u);

    if (detail::readField<u8>(actor, 0x904) != 0u) {
        void* dbg = detail::readGlobalPtr(0x1047bf14u);
        if (dbg != nullptr && (detail::readField<u32>(dbg, 0x944) & 2u) != 0u) {
            const u32 ch0 = botw::abi::call<u32>(0x036f3c04u, dbg);
            const f32 param2 = detail::readGlobal<f32>(0x1005f2a0u);
            botw::abi::call<void>(0x036ffb48u, ch0, detail::fieldPtr(actor, 0x8f4), ray_dist,
                                  param2);

            const u32 ch1 = botw::abi::call<u32>(0x036f3c04u, dbg);
            const f32 param1 = detail::readGlobal<f32>(0x1005f2a4u);
            botw::abi::call<void>(0x036ff498u, ch1, detail::fieldPtr(actor, 0x8f4), param1,
                                  ray_dist);

            sead::Vector3f dir;
            dir.x = detail::readField<f32>(actor, 0x8f4) - detail::readField<f32>(this, 0x1fc);
            dir.y = zero;
            dir.z = detail::readField<f32>(actor, 0x8fc) - detail::readField<f32>(this, 0x204);

            f32 dist_sq = std::fmaf(static_cast<f32>(dir.x), static_cast<f32>(dir.x),
                                    static_cast<f32>(dir.z) * static_cast<f32>(dir.z));
            f32 dist = dist_sq;
            if (dist_sq > zero) {
                const f32 inv = invSqrtWithConsts(dist_sq, half_c, three_c);
                dir.x = static_cast<f32>(dir.x) * inv;
                dir.y = static_cast<f32>(dir.y) * inv;
                dir.z = static_cast<f32>(dir.z) * inv;
                dist = dist_sq * inv;
            }

            const f32 step_dist = detail::readGlobal<f32>(0x1005f2a8u);
            s32 count = detail::floatToS32(static_cast<f64>(dist / step_dist));

            botw::GuestLocal<std::array<be<u32>, 3>> cur_pos{};
            detail::copyWords(cur_pos.ptr(), detail::fieldPtr(this, 0x1fc), 3u);

            if (count > 0) {
                const sead::Vector3f neg_up = negatedWorldUp();
                const f32 step_x = static_cast<f32>(dir.x) * step_dist;
                const f32 step_y = static_cast<f32>(dir.y) * step_dist;
                const f32 step_z = static_cast<f32>(dir.z) * step_dist;
                for (; count != 0; --count) {
                    const f32 nx = std::bit_cast<f32>(static_cast<u32>((*cur_pos)[0])) + step_x;
                    const f32 ny =
                        std::bit_cast<f32>(static_cast<u32>((*cur_pos)[1])) + step_y + step_dist;
                    const f32 nz = std::bit_cast<f32>(static_cast<u32>((*cur_pos)[2])) + step_z;
                    (*cur_pos)[0] = std::bit_cast<u32>(nx);
                    (*cur_pos)[1] = std::bit_cast<u32>(ny);
                    (*cur_pos)[2] = std::bit_cast<u32>(nz);

                    botw::GuestLocal<sead::Vector3f> ray_dir(neg_up);
                    if (botw::abi::call<u32>(0x02b67150u, cur_pos.ptr(), cur_pos.ptr(),
                                             ray_dir.ptr(), ray_dist) == 0u) {
                        const f32 cur_y = std::bit_cast<f32>(static_cast<u32>((*cur_pos)[1]));
                        (*cur_pos)[1] = std::bit_cast<u32>(cur_y - step_dist);
                    }
                    const u32 ch2 = botw::abi::call<u32>(0x036f3c04u, dbg);
                    botw::abi::call<void>(0x036ffb48u, ch2, cur_pos.ptr(), ray_dist, param2);
                }
            }
        }

        detail::writeField<u8>(this, 0x218, 1u);
        detail::writeField<u32>(this, 0x1fc, detail::readField<u32>(actor, 0x8f4));
        detail::writeField<u32>(this, 0x200, detail::readField<u32>(actor, 0x8f8));
        detail::writeField<u32>(this, 0x204, detail::readField<u32>(actor, 0x8fc));
    }

    if (detail::readField<u8>(this, 0x218) == 0u)
        return;
    if (detail::readField<s32>(this, 0x214) <= 0)
        return;

    botw::GuestLocal<sead::Vector3f> delta;
    delta->x = detail::readField<f32>(actor, 0x8f4) - detail::readField<f32>(actor, 0x86c);
    delta->y = zero;
    delta->z = detail::readField<f32>(actor, 0x8fc) - detail::readField<f32>(actor, 0x874);

    f32 dist_sq = std::fmaf(static_cast<f32>(delta->x), static_cast<f32>(delta->x),
                            static_cast<f32>(delta->z) * static_cast<f32>(delta->z));
    f32 dist = dist_sq;
    if (dist_sq > zero) {
        const f32 inv = invSqrtWithConsts(dist_sq, half_c, three_c);
        delta->x = static_cast<f32>(delta->x) * inv;
        delta->y = static_cast<f32>(delta->y) * inv;
        delta->z = static_cast<f32>(delta->z) * inv;
        dist = dist_sq * inv;
    }

    const f32 limit = detail::readField<f32>(detail::ptrOf(mRestDistLimit_s), 0x0);
    if (dist < limit)
        return;

    botw::GuestLocal<sead::Vector3f> spawn_pos;
    spawn_pos->x = detail::readField<f32>(actor, 0x86c) + static_cast<f32>(delta->x) * limit;
    spawn_pos->y = detail::readField<f32>(actor, 0x870) + static_cast<f32>(delta->y) * limit;
    spawn_pos->z = detail::readField<f32>(actor, 0x874) + static_cast<f32>(delta->z) * limit;

    botw::GuestLocal<std::array<be<u32>, 12>> mtx{};
    detail::copyWords(mtx.ptr(), detail::globalPtr(0x10549864u), 12u);
    botw::abi::call<void>(0x037d02b4u, mtx.ptr(), delta.ptr(), detail::globalPtr(0x10549de8u),
                          detail::globalPtr(0x10549dd0u), 0u);

    botw::GuestLocal<be<f32>> out_y(zero);
    botw::GuestLocal<std::array<be<u32>, 3>> actor_pos{};
    (*actor_pos)[0] = detail::readField<u32>(actor, 0x204);
    (*actor_pos)[1] = detail::readField<u32>(actor, 0x214);
    (*actor_pos)[2] = detail::readField<u32>(actor, 0x224);

    if (botw::abi::call<u32>(0x02b636b4u, out_y.ptr(), actor_pos.ptr()) != 0u) {
        (*mtx)[3] = std::bit_cast<u32>(static_cast<f32>(spawn_pos->x));
        (*mtx)[7] = std::bit_cast<u32>(static_cast<f32>(*out_y));
        (*mtx)[11] = std::bit_cast<u32>(static_cast<f32>(spawn_pos->z));
    } else {
        spawn_pos->y = static_cast<f32>(spawn_pos->y) + ray_dist;
        botw::GuestLocal<sead::Vector3f> ray_dir(negatedWorldUp());
        const f32 ray_len = detail::readGlobal<f32>(0x1005f2acu);
        if (botw::abi::call<u32>(0x02b67150u, spawn_pos.ptr(), spawn_pos.ptr(), ray_dir.ptr(),
                                 ray_len) == 0u) {
            spawn_pos->y = static_cast<f32>(spawn_pos->y) - ray_dist;
        }
        (*mtx)[3] = std::bit_cast<u32>(static_cast<f32>(spawn_pos->x));
        (*mtx)[7] = std::bit_cast<u32>(static_cast<f32>(spawn_pos->y));
        (*mtx)[11] = std::bit_cast<u32>(static_cast<f32>(spawn_pos->z));
    }

    const u32 timer = detail::readField<u32>(this, 0x210);
    void* link_slot = detail::fieldPtr(this, 0x2c);
    void* lock_ptr = detail::fieldPtr(this, 0x70);

    while (detail::readField<u32>(lock_ptr, 0x0) == 1u) {
    }
    while (detail::readField<u32>(lock_ptr, 0x0) != 0u) {
    }
    detail::writeField<u32>(lock_ptr, 0x0, 1u);

    botw::abi::call<void>(0x03c6fe5cu, mtx.ptr(), detail::fieldPtr(link_slot, 0x10));
    detail::writeField<u32>(link_slot, 0x40, timer);
    botw::abi::call<void>(0x02022594u);

    while (detail::readField<u32>(lock_ptr, 0x0) != 1u) {
    }
    detail::writeField<u32>(lock_ptr, 0x0, 0u);

    botw::abi::call<u32>(0x02b38a6cu, link_slot, detail::fieldPtr(actor, 0x808), 0u);

    const s32 remaining = detail::readField<s32>(this, 0x214) - 1;
    detail::writeField<s32>(this, 0x214, remaining);
}

void GanonBeastBeamMove::loadParams_() {
    botw::abi::call<void>(0x023ba6f0u, this); // uking::action::SimpleLineBeam::loadParams_
    getStaticParam(&mRestDistTime_s, "RestDistTime");
    getStaticParam(&mRestDistTimeAdd_s, "RestDistTimeAdd");
    getStaticParam(&mRestNumMax_s, "RestNumMax");
    getStaticParam(&mRestDistLimit_s, "RestDistLimit");
    getStaticParam(&mRestDistMinLimit_s, "RestDistMinLimit");
    getStaticParam(&mRestDistInterval_s, "RestDistInterval");
    getStaticParam(&mRestActor_s, "RestActor");
}

bool GanonBeastBeamMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f78u, 0x10488f74u, 0x1005f250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488f70u, 0x10488f6cu, 0x1005f200u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005f1f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005f1e0u>>(type);
}

void GanonBeastBeamMove::leave_() { botw::abi::tail_call<void>(0x023ba638u, this); }

BOTW_EXPORT(0x0223d8f8, &GanonBeastBeamMove::enter_);
BOTW_EXPORT(0x0223dab0, &GanonBeastBeamMove::calc_);
BOTW_EXPORT(0x0223e180, &GanonBeastBeamMove::leave_);
BOTW_EXPORT(0x0223e184, &GanonBeastBeamMove::loadParams_);

BOTW_EXPORT(0x0223d82c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023ba32cu>);
BOTW_EXPORT(0x0223e3b4, &GanonBeastBeamMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGanonApproachOnFloorRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct GanonApproachRawVec3 {
    be<u32> x;
    be<u32> y;
    be<u32> z;
};
BOTW_CHECK_SIZE(GanonApproachRawVec3, 0x0c);

struct GanonApproachMat33 {
    be<f32> m[3][3];
};
BOTW_CHECK_SIZE(GanonApproachMat33, 0x24);

void copyRawVec3(void* dst, const void* src) {
    auto* d = static_cast<GanonApproachRawVec3*>(dst);
    const auto* s = static_cast<const GanonApproachRawVec3*>(src);
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

sead::Vector3f mulMat33(const GanonApproachMat33& mat, const sead::Vector3f& v) {
    const f32 vx = static_cast<f32>(v.x);
    const f32 vy = static_cast<f32>(v.y);
    const f32 vz = static_cast<f32>(v.z);
    const f32 m01y = static_cast<f32>(mat.m[0][1]) * vy;
    const f32 m11y = static_cast<f32>(mat.m[1][1]) * vy;
    const f32 m21y = static_cast<f32>(mat.m[2][1]) * vy;
    const f32 rx0 = std::fmaf(static_cast<f32>(mat.m[0][0]), vx, m01y);
    const f32 ry0 = std::fmaf(static_cast<f32>(mat.m[1][0]), vx, m11y);
    const f32 rz0 = std::fmaf(static_cast<f32>(mat.m[2][0]), vx, m21y);
    sead::Vector3f out;
    out.x = std::fmaf(static_cast<f32>(mat.m[0][2]), vz, rx0);
    out.y = std::fmaf(static_cast<f32>(mat.m[1][2]), vz, ry0);
    out.z = std::fmaf(static_cast<f32>(mat.m[2][2]), vz, rz0);
    return out;
}

void propagateTreeVec3(void* self, const sead::Vector3f* vec, u32 name_guest_addr) {
    void* child = virtualCall<void*>(self, 0x0cu, 25u);
    botw::GuestLocal<sead::SafeString> var_name(sead::SafeString::fromGuestAddr(name_guest_addr));
#if BOTW_GUEST_LAYOUT
    var_name->mVtable = gptr<const void>::from_raw(0x10263910u);
#endif
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf;
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = 0x0262ef94u;

    do {
        if ((fieldAt<u8>(child, 0x0bu) & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(child, 0x0cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                void* const sub = virtualCall<void*>(child, 0x0cu, 29u, i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy;
                pmf_copy->delta = pmf->delta;
                pmf_copy->index = pmf->index;
                pmf_copy->fn_or_vptr_off = pmf->fn_or_vptr_off;
                botw::abi::call<void>(0x0262f474u, sub, vec, var_name.ptr(), pmf_copy.ptr());
            }
            return;
        }
        botw::abi::call<void>(0x0262ef94u, static_cast<u8*>(child) + 4, vec, var_name.ptr());
        if ((fieldAt<u8>(child, 0x0bu) & 0x10u) == 0u)
            return;
        child = virtualCall<void*>(child, 0x0cu, 25u);
    } while (child != nullptr);
}

} // namespace

bool GanonApproachOnFloorRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0a8u, 0x1048c0a4u, 0x100fb4a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fb498u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fb488u>>(type);
}

void GanonApproachOnFloorRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    struct RawVec3 {
        be<u32> x;
        be<u32> y;
        be<u32> z;
    };
    struct Matrix33Raw {
        be<f32> m[3][3];
    };
    BOTW_CHECK_SIZE(Matrix33Raw, 0x24);

    if (botw::global_at<u8, 0x10463225u>() != 0u) {
        aiSetFinished(this);
        return;
    }

    fieldAt<u8>(this, 0x68u) = 0u;
    fieldAt<be<u32>>(this, 0x90u) = 0u;
    const f32 approach_time = static_cast<f32>(*rawPtr(mApproachTime_s));
    fieldAt<be<f32>>(this, 0x74u) = -1.0f;
    fieldAt<be<f32>>(this, 0x70u) = approach_time;
    fieldAt<be<f32>>(this, 0x88u) = 15.0f;
    fieldAt<be<f32>>(this, 0x6cu) = approach_time;
    fieldAt<be<f32>>(this, 0x84u) = 15.0f;
    fieldAt<be<f32>>(this, 0x8cu) = -1.0f;

    auto* handles = reinterpret_cast<gptr<void>*>(reinterpret_cast<u8*>(this) + 0x94u);
    for (u32 i = 0; i < 5u; ++i) {
        if (void* p = rawPtr(handles[i])) {
            if (botw::abi::call<u32>(0x034cc364u, p) == 0u)
                botw::abi::call<void>(0x034cc350u, p);
        }
        handles[i] = nullptr;
    }

    const auto& zero_vec = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    auto* check_pos = reinterpret_cast<sead::Vector3f*>(reinterpret_cast<u8*>(this) + 0xe4u);
    for (u32 i = 0; i < 15u; ++i) {
        check_pos[i].x = zero_vec.x;
        check_pos[i].y = zero_vec.y;
        check_pos[i].z = zero_vec.z;
    }
    auto* check_dist = reinterpret_cast<be<f32>*>(reinterpret_cast<u8*>(this) + 0x198u);
    for (u32 i = 0; i < 15u; ++i)
        check_dist[i] = -1.0f;

    auto* actor = rawPtr(mActor);
    botw::GuestLocal<sead::Vector3f> actor_pos;
    actor_pos->x = fieldAt<be<f32>>(actor, 0x204u);
    actor_pos->y = fieldAt<be<f32>>(actor, 0x214u);
    actor_pos->z = fieldAt<be<f32>>(actor, 0x224u);

    botw::GuestLocal<sead::Vector3f> dst_pos;
    *reinterpret_cast<RawVec3*>(dst_pos.ptr()) =
        *reinterpret_cast<const RawVec3*>(rawPtr(mMoveDstPos_d));

    f32 dx = static_cast<f32>(dst_pos->x) - static_cast<f32>(actor_pos->x);
    f32 dy = static_cast<f32>(dst_pos->y) - static_cast<f32>(actor_pos->y);
    f32 dz = static_cast<f32>(dst_pos->z) - static_cast<f32>(actor_pos->z);
    const f32 dy2 = static_cast<f32>(static_cast<f64>(dy) * static_cast<f64>(dy));
    const f32 dxy2 = static_cast<f32>(
        std::fma(static_cast<f64>(dx), static_cast<f64>(dx), static_cast<f64>(dy2)));
    f32 dist = static_cast<f32>(
        std::fma(static_cast<f64>(dz), static_cast<f64>(dz), static_cast<f64>(dxy2)));

    if (dist > 0.0f) {
        const f64 est = 1.0 / std::sqrt(static_cast<f64>(dist));
        const f32 sq = static_cast<f32>(est * est);
        const f32 half = static_cast<f32>(est * 0.5);
        const f32 corr =
            static_cast<f32>(-std::fma(static_cast<f64>(sq), static_cast<f64>(dist), -3.0));
        const f32 inv_len = static_cast<f32>(static_cast<f64>(corr) * static_cast<f64>(half));
        dx = static_cast<f32>(static_cast<f64>(dx) * static_cast<f64>(inv_len));
        dy = static_cast<f32>(static_cast<f64>(dy) * static_cast<f64>(inv_len));
        dz = static_cast<f32>(static_cast<f64>(dz) * static_cast<f64>(inv_len));
        dist = static_cast<f32>(static_cast<f64>(dist) * static_cast<f64>(inv_len));
    }

    u8 is_move_side = fieldAt<u8>(rawPtr(mIsMoveSide_d), 0u);
    botw::GuestLocal<u8> side_flag(0u);
    if (botw::abi::call<u32>(0x0295813cu, side_flag.ptr(), rawPtr(mActor),
                             reinterpret_cast<u8*>(this) + 0x1e0u, 0u, 0.3490658402442932f,
                             3.0f) != 0u) {
        is_move_side = 1u;
    }

    auto rotateAndAdd = [&](f32 angle) {
        botw::GuestLocal<Matrix33Raw> rot;
        botw::abi::call<void>(0x0203d528u, rot.ptr(),
                              &botw::global_at<sead::Vector3f, 0x10549de8u>(), angle);
        const f32 m01y = static_cast<f32>(static_cast<f64>(static_cast<f32>(rot->m[0][1])) *
                                          static_cast<f64>(dy));
        const f32 m11y = static_cast<f32>(static_cast<f64>(static_cast<f32>(rot->m[1][1])) *
                                          static_cast<f64>(dy));
        const f32 m21y = static_cast<f32>(static_cast<f64>(static_cast<f32>(rot->m[2][1])) *
                                          static_cast<f64>(dy));
        const f32 rx0 = static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(rot->m[0][0])),
                                                  static_cast<f64>(dx), static_cast<f64>(m01y)));
        const f32 ry0 = static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(rot->m[1][0])),
                                                  static_cast<f64>(dx), static_cast<f64>(m11y)));
        const f32 rz0 = static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(rot->m[2][0])),
                                                  static_cast<f64>(dx), static_cast<f64>(m21y)));
        dx = static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(rot->m[0][2])),
                                       static_cast<f64>(dz), static_cast<f64>(rx0)));
        dy = static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(rot->m[1][2])),
                                       static_cast<f64>(dz), static_cast<f64>(ry0)));
        dz = static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(rot->m[2][2])),
                                       static_cast<f64>(dz), static_cast<f64>(rz0)));
        dst_pos->x = static_cast<f32>(actor_pos->x) + dx;
        dst_pos->y = static_cast<f32>(actor_pos->y) + dy;
        dst_pos->z = static_cast<f32>(actor_pos->z) + dz;
    };

    const f32 fin_dist = static_cast<f32>(*rawPtr(mFinDist_s));
    bool use_global_timer = false;
    if (!(dist > fin_dist)) {
        const f32 scale = (dist - fin_dist) * 0.75f;
        dx *= scale;
        dy *= scale;
        dz *= scale;
        dst_pos->x = static_cast<f32>(actor_pos->x) + dx;
        dst_pos->y = static_cast<f32>(actor_pos->y) + dy;
        dst_pos->z = static_cast<f32>(actor_pos->z) + dz;

        if (botw::abi::call<u32>(0x02488020u) != 0u) {
            if (is_move_side == 0u) {
                if (botw::abi::call<u32>(0x02b67a70u, actor_pos.ptr(), dst_pos.ptr(), 0u,
                                         rawPtr(mActor), 0u, 0u, 0u, 0.0f) == 0u) {
                    aiSetFinished(this);
                }
            } else {
                use_global_timer = true;
                if (botw::abi::call<u32>(0x02b67a70u, dst_pos.ptr(), actor_pos.ptr(), 0u,
                                         rawPtr(mActor), 0u, 0u, 0u, 0.0f) != 0u) {
                    rotateAndAdd(0.6f);
                }
            }
        } else if (is_move_side != 0u) {
            use_global_timer = true;
            if (botw::abi::call<u32>(0x02b67a70u, dst_pos.ptr(), actor_pos.ptr(), 0u,
                                     rawPtr(mActor), 0u, 0u, 0u, 0.0f) != 0u) {
                rotateAndAdd(0.6f);
            }
        }
    } else if (is_move_side != 0u) {
        use_global_timer = true;
        if (*side_flag != 0u)
            rotateAndAdd(0.6f);
        else
            rotateAndAdd(-0.6f);
        if (botw::abi::call<u32>(0x02b67a70u, dst_pos.ptr(), actor_pos.ptr(), 0u, rawPtr(mActor),
                                 0u, 0u, 0u, 0.0f) != 0u) {
            rotateAndAdd((*side_flag != 0u) ? -0.6f : 0.6f);
        }
    }

    const f32 timer_val =
        use_global_timer ? static_cast<f32>(botw::global_at<be<f32>, 0x10463218u>()) : 0.0f;
    fieldAt<be<f32>>(this, 0x80u) = -1.0f;
    fieldAt<be<f32>>(this, 0x7cu) = timer_val;
    fieldAt<be<f32>>(this, 0x78u) = timer_val;
    botw::abi::call<void>(0x0262c4c8u, this, rawPtr(mTargetPos_d), dst_pos.ptr());
    fieldAt<be<f32>>(this, 0x1d4u) = dst_pos->x;
    fieldAt<be<f32>>(this, 0x1d8u) = dst_pos->y;
    fieldAt<be<f32>>(this, 0x1dcu) = dst_pos->z;
    fieldAt<be<s32>>(this, 0x200u) = 5;
}

void GanonApproachOnFloorRoot::calc_() {
    auto* const actor = rawPtr(mActor);
    botw::GuestLocal<sead::Vector3f> actor_pos;
    auto* const actor_pos_raw = reinterpret_cast<GanonApproachRawVec3*>(actor_pos.ptr());
    actor_pos_raw->x = fieldAt<be<u32>>(actor, 0x204u);
    actor_pos_raw->y = fieldAt<be<u32>>(actor, 0x214u);
    actor_pos_raw->z = fieldAt<be<u32>>(actor, 0x224u);

    botw::GuestLocal<sead::Vector3f> target_pos;
    copyRawVec3(target_pos.ptr(), rawPtr(mTargetPos_d));

    botw::GuestLocal<sead::Vector3f> dst_pos;
    copyRawVec3(dst_pos.ptr(), rawPtr(mMoveDstPos_d));

    const f32 k_radius = static_cast<f32>(botw::global_at<be<f32>, 0x100fb604u>());
    const f32 k_zero = static_cast<f32>(botw::global_at<be<f32>, 0x100fb5a8u>());
    const f32 k_one = static_cast<f32>(botw::global_at<be<f32>, 0x100fb484u>());
    const f32 k_neg_one = static_cast<f32>(botw::global_at<be<f32>, 0x100fb5e0u>());
    const f32 k_half = static_cast<f32>(botw::global_at<be<f32>, 0x100fb480u>());
    const f32 k_three = static_cast<f32>(botw::global_at<be<f32>, 0x100fb5e8u>());
    const f32 k_timer_limit = static_cast<f32>(botw::global_at<be<f32>, 0x100fb61cu>());

    if (botw::global_at<u8, 0x10463226u>() != 0u) {
        botw::GuestLocal<sead::Vector3f> debug_origin;
        botw::abi::call<void>(0x0379864cu, rawPtr(mActor), debug_origin.ptr());
        const f32 k_wrap = static_cast<f32>(botw::global_at<be<f32>, 0x100fb608u>());
        f32 angle = static_cast<f32>(botw::global_at<be<f32>, 0x1046321cu>()) +
                    static_cast<f32>(botw::global_at<be<f32>, 0x10463220u>());
        if (angle > k_wrap)
            angle -= k_wrap;
        botw::global_at<be<f32>, 0x1046321cu>() = angle;

        sead::Vector3f base_dir;
        base_dir.x = static_cast<f32>(botw::global_at<be<f32>, 0x10549df4u>()) * k_radius;
        base_dir.y = static_cast<f32>(botw::global_at<be<f32>, 0x10549df8u>()) * k_radius;
        base_dir.z = static_cast<f32>(botw::global_at<be<f32>, 0x10549dfcu>()) * k_radius;

        botw::GuestLocal<GanonApproachMat33> rot;
        botw::abi::call<void>(0x0203d528u, rot.ptr(),
                              &botw::global_at<sead::Vector3f, 0x10549de8u>(), angle);
        const sead::Vector3f rotated = mulMat33(*rot, base_dir);
        const f32 ox = static_cast<f32>(debug_origin->x) + static_cast<f32>(rotated.x);
        const f32 oy = static_cast<f32>(debug_origin->y) + static_cast<f32>(rotated.y);
        const f32 oz = static_cast<f32>(debug_origin->z) + static_cast<f32>(rotated.z);
        dst_pos->x = ox;
        dst_pos->y = oy;
        dst_pos->z = oz;
        target_pos->x = ox;
        target_pos->y = oy;
        target_pos->z = oz;
    }

    propagateTreeVec3(this, target_pos.ptr(), 0x100fb630u);

    auto finishWithMoveCheck = [&]() {
        botw::abi::call<void>(0x037924b4u, static_cast<u8*>(static_cast<void*>(this)) + 0x78u);
        const s32 res = botw::abi::call<s32>(0x0262ce00u, this, dst_pos.ptr(), actor_pos.ptr());
        if (res < 0) {
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x78u)) > k_timer_limit))
                aiSetFinished(this);
            return;
        }
        if (res == 1) {
            aiSetFailed(this);
            return;
        }
        botw::abi::call<void>(0x037924b4u, static_cast<u8*>(static_cast<void*>(this)) + 0x6cu);
        if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x6cu)) > k_timer_limit))
            aiSetFailed(this);
    };

    auto* const handles = reinterpret_cast<gptr<void>*>(reinterpret_cast<u8*>(this) + 0x94u);
    bool has_handle = false;
    for (u32 i = 0; i < 5u; ++i) {
        if (rawPtr(handles[i]) != nullptr)
            has_handle = true;
    }

    if (has_handle) {
        fieldAt<u8>(this, 0x68u) = 1u;
        for (u32 i = 0; i < 5u; ++i) {
            void* const handle = rawPtr(handles[i]);
            if (handle == nullptr)
                continue;
            if (static_cast<u32>(fieldAt<be<u32>>(handle, 0x50u)) != 1u)
                continue;
            u32 idx = static_cast<u32>(fieldAt<be<u32>>(this, 0x90u));
            u32 slot = idx * 5u + i;
            auto* check_pos =
                reinterpret_cast<sead::Vector3f*>(reinterpret_cast<u8*>(this) + 0xe4u) +
                (slot < 15u ? slot : 0u);
            if (fieldAt<u8>(handle, 0x20u) != 0u) {
                botw::abi::call<void>(0x034c9f68u, handle, check_pos);
                idx = static_cast<u32>(fieldAt<be<u32>>(this, 0x90u));
                slot = idx * 5u + i;
                check_pos = reinterpret_cast<sead::Vector3f*>(reinterpret_cast<u8*>(this) + 0xe4u) +
                            (slot < 15u ? slot : 0u);
            }
            const auto* const origin =
                reinterpret_cast<const sead::Vector3f*>(reinterpret_cast<const u8*>(this) + 0xa8u) +
                (idx < 5u ? idx : 0u);
            const f32 dist = botw::abi::call<f32>(0x03c6fd44u, check_pos, origin);
            const u32 dist_slot = static_cast<u32>(fieldAt<be<u32>>(this, 0x90u)) * 5u + i;
            auto* const check_dist =
                reinterpret_cast<be<f32>*>(reinterpret_cast<u8*>(this) + 0x198u) +
                (dist_slot < 15u ? dist_slot : 0u);
            *check_dist = dist;
            botw::abi::call<void>(0x034cc350u, handle);
            handles[i] = nullptr;
        }
        finishWithMoveCheck();
        return;
    }

    if (fieldAt<u8>(this, 0x68u) != 0u) {
        fieldAt<u8>(this, 0x68u) = 0u;
        const f32 min_dist = static_cast<f32>(botw::global_at<be<f32>, 0x10463214u>()) *
                             static_cast<f32>(botw::global_at<be<f32>, 0x100fb60cu>());
        bool force_side = false;
        u8 is_move_side = fieldAt<u8>(rawPtr(mIsMoveSide_d), 0u);
        botw::GuestLocal<u8> side_flag(0u);
        if (static_cast<u32>(botw::global_at<be<u32>, 0x10488f34u>()) == 0u) {
            botw::global_at<be<u32>, 0x10488f34u>() = 1u;
            botw::global_at<be<u32>, 0x10488f38u>() = 0x100fb560u;
        }
        auto* const cur_actor = rawPtr(mActor);
        if (cur_actor != nullptr && virtualCall<u32>(cur_actor, 0xe8u, 0u) != 0u &&
            botw::abi::call<u32>(0x02476910u, cur_actor,
                                 static_cast<f32>(botw::global_at<be<f32>, 0x100fb610u>())) != 0u &&
            botw::abi::call<u32>(
                0x0295813cu, side_flag.ptr(), cur_actor, reinterpret_cast<u8*>(this) + 0x1e0u, 0u,
                static_cast<f32>(botw::global_at<be<f32>, 0x100fb5ecu>()), k_three) != 0u) {
            is_move_side = 1u;
            force_side = true;
        }

        const f32 k_front_scale = static_cast<f32>(botw::global_at<be<f32>, 0x100fb614u>());
        const auto* const check_dist =
            reinterpret_cast<const be<f32>*>(reinterpret_cast<const u8*>(this) + 0x198u);
        f32 weights[5]{};
        u32 first_valid = 0xffffffffu;
        for (u32 i = 0; i < 5u; ++i) {
            const u32 slot = static_cast<u32>(fieldAt<be<u32>>(this, 0x90u)) * 5u + i;
            const f32 d = static_cast<f32>(check_dist[slot < 15u ? slot : 0u]);
            if (d < min_dist) {
                weights[i] = k_zero;
                continue;
            }
            if (first_valid == 0xffffffffu)
                first_valid = i;
            weights[i] = d;
            const s32 prev_dir = static_cast<s32>(fieldAt<be<u32>>(this, 0x200u));
            if (i == 0u) {
                if (prev_dir == 1 || prev_dir == 2)
                    weights[0] = k_front_scale;
                if (prev_dir == 3 || prev_dir == 4 || force_side) {
                    weights[0] = k_zero;
                } else {
                    const f32 rate = static_cast<f32>(*rawPtr(mMoveFrontRate_s));
                    if (botw::abi::call<u32>(0x02488020u) != 0u && is_move_side == 0u)
                        weights[0] = weights[0] * rate;
                    else
                        weights[0] = weights[0] * (rate * k_front_scale);
                }
            } else if (i == 1u || i == 2u) {
                const bool blocked =
                    (i == 1u) ? (prev_dir == 2 || prev_dir == 4) : (prev_dir == 1 || prev_dir == 3);
                if (blocked) {
                    weights[i] = k_zero;
                } else {
                    const f32 rate = static_cast<f32>(*rawPtr(mMoveFrontLRRate_s));
                    if (botw::abi::call<u32>(0x02488020u) != 0u && is_move_side == 0u)
                        weights[i] = weights[i] * rate;
                    else
                        weights[i] = weights[i] * (rate * k_three);
                }
            } else {
                const bool blocked = (prev_dir == 1 || prev_dir == 2) ||
                                     (i == 3u && prev_dir == 4) || (i == 4u && prev_dir == 3);
                if (blocked) {
                    weights[i] = k_zero;
                } else {
                    botw::abi::call<u32>(0x02488020u);
                    weights[i] = weights[i] * static_cast<f32>(*rawPtr(mMoveBackLRRate_s));
                }
            }
        }

        const f32 k_y_offset = static_cast<f32>(botw::global_at<be<f32>, 0x100fb600u>());
        botw::GuestLocal<sead::Vector3f> chosen_pos;
        auto loadAdjustedPos = [&](const sead::Vector3f* src) {
            const auto* const raw_src = reinterpret_cast<const GanonApproachRawVec3*>(src);
            auto* const raw_dst = reinterpret_cast<GanonApproachRawVec3*>(chosen_pos.ptr());
            raw_dst->x = raw_src->x;
            chosen_pos->y = static_cast<f32>(src->y) - k_y_offset;
            raw_dst->z = raw_src->z;
        };
        const auto* const check_pos =
            reinterpret_cast<const sead::Vector3f*>(reinterpret_cast<const u8*>(this) + 0xe4u);
        const auto* const origins =
            reinterpret_cast<const sead::Vector3f*>(reinterpret_cast<const u8*>(this) + 0xa8u);

        if (first_valid == 0xffffffffu) {
            const u32 idx = static_cast<u32>(fieldAt<be<u32>>(this, 0x90u));
            const u32 prev_idx = (idx == 0u) ? 4u : (idx - 1u);
            loadAdjustedPos(&origins[prev_idx < 5u ? prev_idx : 0u]);
        } else {
            const u32 rand_u32 = botw::abi::call<u32>(0x030c499cu, globalRandom());
            const u32 rand_bits = (rand_u32 >> 9) | 0x3f800000u;
            const f32 target_w = (std::bit_cast<f32>(rand_bits) - k_one) * min_dist;
            f32 accum = k_zero;
            bool picked = false;
            for (s32 i = 4; i >= 0; --i) {
                accum += weights[i];
                if (accum > target_w) {
                    fieldAt<be<s32>>(this, 0x200u) = i;
                    const u32 slot =
                        static_cast<u32>(fieldAt<be<u32>>(this, 0x90u)) * 5u + static_cast<u32>(i);
                    loadAdjustedPos(&check_pos[slot < 15u ? slot : 0u]);
                    picked = true;
                    break;
                }
            }
            if (!picked) {
                const u32 slot = static_cast<u32>(fieldAt<be<u32>>(this, 0x90u)) * 5u + first_valid;
                loadAdjustedPos(&check_pos[slot < 15u ? slot : 0u]);
            }
        }

        if (botw::abi::call<u32>(0x02488020u) == 0u) {
            const f32 dx = static_cast<f32>(chosen_pos->x) - static_cast<f32>(actor_pos->x);
            const f32 dz = static_cast<f32>(chosen_pos->z) - static_cast<f32>(actor_pos->z);
            const f32 fin_dist = static_cast<f32>(*rawPtr(mFinDist_s));
            if (!(std::fmaf(dx, dx, dz * dz) > fin_dist * fin_dist))
                copyRawVec3(chosen_pos.ptr(), actor_pos.ptr());
        }

        const f32 raw_dx = static_cast<f32>(chosen_pos->x) - static_cast<f32>(actor_pos->x);
        const f32 raw_dy = static_cast<f32>(chosen_pos->y) - static_cast<f32>(actor_pos->y);
        const f32 raw_dz = static_cast<f32>(chosen_pos->z) - static_cast<f32>(actor_pos->z);
        if (raw_dx != k_zero || raw_dz != k_zero) {
            botw::GuestLocal<sead::Vector3f> delta;
            delta->x = raw_dx;
            delta->y = raw_dy;
            delta->z = raw_dz;
            f32 dist = std::fmaf(raw_dx, raw_dx, raw_dz * raw_dz);
            delta->y = k_zero;
            if (dist > k_zero) {
                const f32 inv = invSqrt(dist);
                delta->x = static_cast<f32>(delta->x) * inv;
                delta->y = static_cast<f32>(delta->y) * inv;
                delta->z = static_cast<f32>(delta->z) * inv;
                dist *= inv;
            }

            auto* const front_actor = rawPtr(mActor);
            botw::GuestLocal<sead::Vector3f> front;
            auto* const front_raw = reinterpret_cast<GanonApproachRawVec3*>(front.ptr());
            front_raw->x = fieldAt<be<u32>>(front_actor, 0x200u);
            front_raw->y = fieldAt<be<u32>>(front_actor, 0x210u);
            front_raw->z = fieldAt<be<u32>>(front_actor, 0x220u);
            const f32 fx = static_cast<f32>(front->x);
            const f32 fy = static_cast<f32>(front->y);
            const f32 fz = static_cast<f32>(front->z);
            const f32 f_sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
            if (f_sq > k_zero) {
                const f32 inv_f = invSqrt(f_sq);
                front->x = static_cast<f32>(front->x) * inv_f;
                front->y = static_cast<f32>(front->y) * inv_f;
                front->z = static_cast<f32>(front->z) * inv_f;
            }

            botw::GuestLocal<sead::Vector3f> axis;
            botw::GuestLocal<be<f32>> angle_out;
            botw::abi::call<void>(0x037cd9b8u, axis.ptr(), angle_out.ptr(), front.ptr(),
                                  delta.ptr(), &botw::global_at<sead::Vector3f, 0x10549de8u>());

            const f32 ang_min = static_cast<f32>(*rawPtr(mForbitAngMin_s));
            const f32 ang_max = static_cast<f32>(*rawPtr(mForbitAngMax_s));
            const f32 raw_ang = static_cast<f32>(*angle_out);
            const f32 sign = (raw_ang < k_zero) ? k_neg_one : k_one;
            const f32 mid_ang = (ang_max + ang_min) * k_half;
            const f32 k_half_turn = static_cast<f32>(botw::global_at<be<f32>, 0x100fb618u>());
            f32 abs_ang = std::fabs(raw_ang);
            bool wrapped = false;
            if (abs_ang >= k_half_turn) {
                abs_ang -= k_half_turn;
                wrapped = true;
            }

            bool clamp = false;
            f32 clamped_ang = 0.0f;
            if (abs_ang > mid_ang) {
                if (abs_ang < ang_max) {
                    clamped_ang = ang_max;
                    clamp = true;
                }
            } else if (abs_ang > ang_min) {
                clamped_ang = ang_min;
                clamp = true;
            }

            if (clamp) {
                if (wrapped)
                    clamped_ang += k_half_turn;
                clamped_ang *= sign;
                botw::GuestLocal<sead::Vector3f> front_copy;
                copyRawVec3(front_copy.ptr(), front.ptr());
                botw::GuestLocal<GanonApproachMat33> rot;
                botw::abi::call<void>(0x0203d528u, rot.ptr(), axis.ptr(), clamped_ang);
                const sead::Vector3f rotated = mulMat33(*rot, *front_copy);
                const f32 sx = static_cast<f32>(rotated.x) * dist;
                const f32 sy = static_cast<f32>(rotated.y) * dist;
                const f32 sz = static_cast<f32>(rotated.z) * dist;
                chosen_pos->x = static_cast<f32>(actor_pos->x) + sx;
                chosen_pos->y = static_cast<f32>(actor_pos->y) + sy;
                chosen_pos->z = static_cast<f32>(actor_pos->z) + sz;
            }
        }

        propagateTreeVec3(this, chosen_pos.ptr(), 0x100fb628u);
        auto* const saved_pos =
            reinterpret_cast<GanonApproachRawVec3*>(reinterpret_cast<u8*>(this) + 0x1d4u);
        copyRawVec3(saved_pos, chosen_pos.ptr());
    }

    botw::abi::call<void>(0x037924b4u, static_cast<u8*>(static_cast<void*>(this)) + 0x84u);
    if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x84u)) > k_timer_limit)) {
        bool all_ok = true;
        for (u32 i = 0; i < 5u; ++i) {
            botw::GuestLocal<be<u32>> req_mask(15u);
            void* const mgr = botw::abi::call<void*>(0x02b6768cu, rawPtr(mActor), 0u);
            void* const h = botw::abi::call<void*>(0x034cc2f8u, mgr, req_mask.ptr());
            handles[i] = h;
            if (h == nullptr)
                all_ok = false;
        }
        if (all_ok) {
            u32 next_idx = static_cast<u32>(fieldAt<be<u32>>(this, 0x90u)) + 1u;
            if (next_idx >= 3u)
                next_idx = 0u;
            fieldAt<be<u32>>(this, 0x90u) = next_idx;

            const f32 dx = static_cast<f32>(dst_pos->x) - static_cast<f32>(actor_pos->x);
            const f32 dy = static_cast<f32>(dst_pos->y) - static_cast<f32>(actor_pos->y);
            const f32 dz = static_cast<f32>(dst_pos->z) - static_cast<f32>(actor_pos->z);
            botw::GuestLocal<sead::Vector3f> dir;
            dir->x = dx;
            dir->y = k_zero;
            dir->z = dz;
            f32 dist = std::fmaf(dx, dx, dz * dz);
            if (dist > k_zero) {
                const f32 inv = invSqrt(dist);
                dir->x = dx * inv;
                dir->y = k_zero * inv;
                dir->z = dz * inv;
                dist *= inv;
            }
            if (dy > static_cast<f32>(botw::global_at<be<f32>, 0x100fb620u>()))
                dir->y = k_one / dist;
            else if (dy < static_cast<f32>(botw::global_at<be<f32>, 0x100fb624u>()))
                dir->y = k_neg_one / dist;

            botw::abi::call<void>(0x0262cfa0u, this, dir.ptr());
            fieldAt<be<u32>>(this, 0x88u) = botw::global_at<be<u32>, 0x100fb604u>();
            fieldAt<be<u32>>(this, 0x84u) = botw::global_at<be<u32>, 0x100fb604u>();
            fieldAt<be<u32>>(this, 0x8cu) = botw::global_at<be<u32>, 0x100fb5e0u>();
        }
    }

    finishWithMoveCheck();
}

void GanonApproachOnFloorRoot::loadParams_() {
    getStaticParam(&mFinDist_s, "FinDist");
    getStaticParam(&mApproachTime_s, "ApproachTime");
    getStaticParam(&mFinFarDist_s, "FinFarDist");
    getStaticParam(&mMoveFrontRate_s, "MoveFrontRate");
    getStaticParam(&mMoveFrontLRRate_s, "MoveFrontLRRate");
    getStaticParam(&mMoveBackLRRate_s, "MoveBackLRRate");
    getStaticParam(&mCloseDist_s, "CloseDist");
    getStaticParam(&mForbitAngMin_s, "ForbitAngMin");
    getStaticParam(&mForbitAngMax_s, "ForbitAngMax");
    getStaticParam(&mCheckPosAng0_s, "CheckPosAng0");
    getStaticParam(&mCheckPosAng1_s, "CheckPosAng1");
    getStaticParam(&mCheckPosAng2_s, "CheckPosAng2");
    getStaticParam(&mCheckPosAng3_s, "CheckPosAng3");
    getStaticParam(&mCheckPosAng4_s, "CheckPosAng4");
    getDynamicParam(&mIsMoveSide_d, "IsMoveSide");
    getDynamicParam(&mIsChangeable_d, "IsChangeable");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveDstPos_d, "MoveDstPos");
}

BOTW_EXPORT(0x0262f7c4, &GanonApproachOnFloorRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0262c5dc, &GanonApproachOnFloorRoot::enter_);
BOTW_EXPORT(0x0262d24c, &GanonApproachOnFloorRoot::calc_);
BOTW_EXPORT(0x0262e620, &GanonApproachOnFloorRoot::loadParams_);

} // namespace uking::ai

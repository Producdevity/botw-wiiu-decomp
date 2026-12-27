// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTrolleyOnRail.h"

#include <cmath>

#include "Game/Actor/AI/aiObjectPropsCommon.h"

namespace uking::ai {

namespace {

f32 invSqrtTrolley(f32 x, f32 three, f32 half) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est) * half;
    return -std::fmaf(est_sq, x, -three) * half_est;
}

f32 lerpF32(f32 a, f32 b, f32 t) { return std::fma(b - a, t, a); }

sead::Vector3f projectBlendVec(const sead::Vector3f& side, const sead::Vector3f& up,
                               const sead::Vector3f& fwd, const sead::Vector3f& cur_vel,
                               const sead::Vector3f& target_vel, const sead::Vector3f& weights,
                               f32 fwd_scale) {
    const f32 v_side = lerpF32(props::dotVec3(side, target_vel), props::dotVec3(side, cur_vel),
                               static_cast<f32>(weights.x));
    const f32 v_up = lerpF32(props::dotVec3(up, target_vel), props::dotVec3(up, cur_vel),
                             static_cast<f32>(weights.y));
    const f32 v_fwd = lerpF32(props::dotVec3(fwd, target_vel), props::dotVec3(fwd, cur_vel),
                              static_cast<f32>(weights.z)) *
                      fwd_scale;

    return {
        static_cast<f32>(side.x) * v_side + static_cast<f32>(up.x) * v_up +
            static_cast<f32>(fwd.x) * v_fwd,
        static_cast<f32>(side.y) * v_side + static_cast<f32>(up.y) * v_up +
            static_cast<f32>(fwd.y) * v_fwd,
        static_cast<f32>(side.z) * v_side + static_cast<f32>(up.z) * v_up +
            static_cast<f32>(fwd.z) * v_fwd,
    };
}

} // namespace

void TrolleyOnRail::loadParams_() {
    getDynamicParam(&mRailDist_d, "RailDist");
    getDynamicParam(&mVelocityReduce_d, "VelocityReduce");
    getDynamicParam(&mRailPos_d, "RailPos");
    getDynamicParam(&mRailDir_d, "RailDir");
}

bool TrolleyOnRail::init_(sead::Heap* heap) { return true; }

void TrolleyOnRail::calc_() {
    void* actor = rawPtr(mActor);
    if (void* phys_comp = rawPtr(fieldAt<gptr<void>>(actor, 0x450u))) {
        botw::abi::call<void>(0x03368ef4u, phys_comp, 1u);
    }

    botw::GuestLocal<sead::Vector3f> rail_pos;
    rail_pos->x = mRailPos_d->x;
    rail_pos->y = mRailPos_d->y;
    rail_pos->z = mRailPos_d->z;

    const f32 rail_dist = static_cast<f32>(*rawPtr(mRailDist_d));

    botw::GuestLocal<sead::Vector3f> rail_dir;
    rail_dir->x = mRailDir_d->x;
    rail_dir->y = mRailDir_d->y;
    rail_dir->z = mRailDir_d->z;

    const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x1016c14cu>());
    if (rail_dist < zero) {
        return;
    }

    const f32 min_d = static_cast<f32>(botw::global_at<be<f32>, 0x10463440u>());
    const f32 max_d = static_cast<f32>(botw::global_at<be<f32>, 0x10463444u>());
    f32 ratio = (rail_dist - min_d) / (max_d - min_d);
    const f32 one = static_cast<f32>(botw::global_at<be<f32>, 0x1016c150u>());
    if (ratio < zero) {
        ratio = zero;
    } else if (ratio > one) {
        ratio = one;
    }

    void* phys_ctrl = rawPtr(fieldAt<gptr<void>>(actor, 0xf4u));
    if (phys_ctrl == nullptr) {
        return;
    }

    const sead::Vector3f actor_right = {fieldAt<be<f32>>(actor, 0x200u),
                                        fieldAt<be<f32>>(actor, 0x210u),
                                        fieldAt<be<f32>>(actor, 0x220u)};
    if (props::dotVec3(actor_right, *rail_dir.ptr()) < zero) {
        const f32 neg_one = static_cast<f32>(botw::global_at<be<f32>, 0x1016c154u>());
        rail_dir->x = static_cast<f32>(rail_dir->x) * neg_one;
        rail_dir->y = static_cast<f32>(rail_dir->y) * neg_one;
        rail_dir->z = -static_cast<f32>(rail_dir->z);
    }

    botw::GuestLocal<sead::Vector3f> side;
    const auto& up = botw::global_at<sead::Vector3f, 0x10549de8u>();
    botw::abi::call<void>(0x03c6fc8cu, &up, rail_dir.ptr(), side.ptr());
    const f32 half = static_cast<f32>(botw::global_at<be<f32>, 0x1016c158u>());
    const f32 side_len_sq = props::lengthSqVec3(*side.ptr());
    if (side_len_sq > zero) {
        const f32 three = static_cast<f32>(botw::global_at<be<f32>, 0x1016c15cu>());
        const f32 inv = invSqrtTrolley(side_len_sq, three, half);
        side->x = static_cast<f32>(side->x) * inv;
        side->y = static_cast<f32>(side->y) * inv;
        side->z = static_cast<f32>(side->z) * inv;
    }

    botw::GuestLocal<sead::Vector3f> new_up;
    botw::abi::call<void>(0x03c6fc8cu, rail_dir.ptr(), side.ptr(), new_up.ptr());

    botw::GuestLocal<props::Matrix34f> mtx;
    mtx->m[0][0] = side->x;
    mtx->m[0][1] = new_up->x;
    mtx->m[0][2] = rail_dir->x;
    mtx->m[0][3] = rail_pos->x;
    mtx->m[1][0] = side->y;
    mtx->m[1][1] = new_up->y;
    mtx->m[1][2] = rail_dir->y;
    mtx->m[1][3] = rail_pos->y;
    mtx->m[2][0] = side->z;
    mtx->m[2][1] = new_up->z;
    mtx->m[2][2] = rail_dir->z;
    mtx->m[2][3] = rail_pos->z;

    botw::GuestLocal<sead::Vector3f> lin_vel;
    botw::GuestLocal<sead::Vector3f> ang_vel;
    botw::GuestLocal<sead::Vector3f> out_lin;
    botw::GuestLocal<sead::Vector3f> out_ang;
    botw::abi::call<void>(0x03488aecu, phys_ctrl, lin_vel.ptr());
    botw::abi::call<void>(0x03488b8cu, phys_ctrl, ang_vel.ptr());
    botw::abi::call<void>(0x0348b00cu, phys_ctrl, out_lin.ptr(), out_ang.ptr(), mtx.ptr());

    const u32 core_id = botw::abi::call<u32>(0x04005070u);
#if BOTW_GUEST_LAYOUT
    (void)*botw::guest_to_host<const volatile u32>(0x1054aba0u + (core_id << 2));
#else
    (void)core_id;
#endif

    const f32 reduce = static_cast<f32>(*rawPtr(mVelocityReduce_d)) *
                       (one - std::fabs(static_cast<f32>(rail_dir->y)));
    const f32 lin_scale = one - reduce;

    const auto& hi = botw::global_at<sead::Vector3f, 0x10549e00u>();
    const auto& lo_lin = botw::global_at<sead::Vector3f, 0x104f2c18u>();
    const auto& lo_ang = botw::global_at<sead::Vector3f, 0x104f2c24u>();
    const sead::Vector3f w_lin = {
        lerpF32(static_cast<f32>(lo_lin.x), static_cast<f32>(hi.x), ratio),
        lerpF32(static_cast<f32>(lo_lin.y), static_cast<f32>(hi.y), ratio),
        lerpF32(static_cast<f32>(lo_lin.z), static_cast<f32>(hi.z), ratio),
    };
    const sead::Vector3f w_ang = {
        lerpF32(static_cast<f32>(lo_ang.x), static_cast<f32>(hi.x), ratio),
        lerpF32(static_cast<f32>(lo_ang.y), static_cast<f32>(hi.y), ratio),
        lerpF32(static_cast<f32>(lo_ang.z), static_cast<f32>(hi.z), ratio),
    };

    const f32 eps = static_cast<f32>(botw::global_at<be<f32>, 0x1016c160u>());
    botw::GuestLocal<sead::Vector3f> new_lin;
    *new_lin.ptr() = projectBlendVec(*side.ptr(), *new_up.ptr(), *rail_dir.ptr(), *lin_vel.ptr(),
                                     *out_lin.ptr(), w_lin, lin_scale);
    botw::abi::call<void>(0x03489708u, phys_ctrl, new_lin.ptr(), eps);

    botw::GuestLocal<sead::Vector3f> new_ang;
    *new_ang.ptr() = projectBlendVec(*side.ptr(), *new_up.ptr(), *rail_dir.ptr(), *ang_vel.ptr(),
                                     *out_ang.ptr(), w_ang, 1.0f);
    botw::abi::call<void>(0x03489868u, phys_ctrl, new_ang.ptr(), eps);

    const f32 speed_along_rail = props::dotVec3(*lin_vel.ptr(), *rail_dir.ptr());
    const f32 neg_one = static_cast<f32>(botw::global_at<be<f32>, 0x1016c154u>());
    const f32 sign_factor = (-speed_along_rail >= 0.0f) ? one : neg_one;
    f32 friction = std::fma(static_cast<f32>(rail_dir->y), sign_factor, half);
    if (friction < zero) {
        friction = zero;
    } else if (friction > one) {
        friction = one;
    }
    botw::abi::call<void>(0x0348cfa4u, phys_ctrl, friction);

    actor = rawPtr(mActor);
    const f32 speed = botw::abi::call<f32>(0x03c6fcf0u, reinterpret_cast<u8*>(actor) + 0x25cu);
    if (speed > static_cast<f32>(botw::global_at<be<f32>, 0x1016c164u>())) {
        void* handle = rawPtr(fieldAt<gptr<void>>(this, 0x30u));
        if (handle == nullptr || static_cast<u32>(fieldAt<be<u32>>(handle, 0x0cu)) !=
                                     static_cast<u32>(fieldAt<be<u32>>(this, 0x34u))) {
            const u64 pair = botw::abi::call<u64>(0x0359baa8u, actor,
                                                  botw::global_ptr_at<u8, 0x1016c178u>(), 0u);
            fieldAt<be<u64>>(this, 0x30u) = pair;
        }
    }

    const f32 prev_speed = static_cast<f32>(fieldAt<be<f32>>(this, 0x38u));
    if ((prev_speed - speed) >= static_cast<f32>(botw::global_at<be<f32>, 0x1016c168u>()) &&
        static_cast<s32>(fieldAt<be<s32>>(this, 0x3cu)) <= 0) {
        botw::abi::call<u64>(0x0359baa8u, rawPtr(mActor), botw::global_ptr_at<u8, 0x1016c16cu>(),
                             0u);
        fieldAt<be<s32>>(this, 0x3cu) = 5;
    }

    fieldAt<be<f32>>(this, 0x38u) = speed;
    const s32 timer = static_cast<s32>(fieldAt<be<s32>>(this, 0x3cu));
    if (timer > 0) {
        fieldAt<be<s32>>(this, 0x3cu) = timer - 1;
    }
}

bool TrolleyOnRail::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0dcu, 0x1048e0d8u, 0x1016c124u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016c114u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016c104u>>(type);
}

BOTW_EXPORT(0x02941230, &TrolleyOnRail::loadParams_);

BOTW_EXPORT(0x0294084c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029408a0, &TrolleyOnRail::init_);
BOTW_EXPORT(0x02940958, &TrolleyOnRail::calc_);
BOTW_EXPORT(0x02941bb4, &TrolleyOnRail::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

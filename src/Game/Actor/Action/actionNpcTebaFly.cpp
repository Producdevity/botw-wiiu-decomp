// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNpcTebaFly.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "random/seadRandom.h"

namespace uking::action {

namespace {

#if BOTW_GUEST_LAYOUT
f32 invSqrtWithConsts(f32 x, f32 half, f32 three) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * static_cast<f64>(half));
    return -std::fmaf(est_sq, x, -three) * half_est;
}

f32 s32ToF32WithBias(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - bias);
}

f32 angleBetweenVec3(const sead::Vector3f* a, const sead::Vector3f* b) {
    const f32 xy = static_cast<f32>(a->x) * static_cast<f32>(b->x) +
                   static_cast<f32>(a->y) * static_cast<f32>(b->y);
    const f32 dot = std::fmaf(static_cast<f32>(a->z), static_cast<f32>(b->z), xy);
    botw::GuestLocal<sead::Vector3f> cross;
    botw::abi::call<void>(0x03c6fc8cu, a, b, cross.ptr());
    const f32 sin_len = botw::abi::call<f32>(0x03c6fcf0u, cross.ptr());
    return botw::abi::call<f32>(0x04210e90u, sin_len, dot);
}

void rotateVec3ByQuat(sead::Vector3f& v, f32 qx, f32 qy, f32 qz, f32 qw) {
    const f32 vx = v.x;
    const f32 vy = v.y;
    const f32 vz = v.z;

    const f32 py = std::fmaf(qw, vy, std::fmaf(qz, vx, -(qx * vz)));
    const f32 px = std::fmaf(qw, vx, std::fmaf(qy, vz, -(qz * vy)));
    const f32 pz = std::fmaf(qw, vz, std::fmaf(qx, vy, -(qy * vx)));
    const f32 pw = std::fmaf(-qz, vz, std::fmaf(-qy, vy, -(qx * vx)));

    const f32 rx = std::fmaf(pz, qy, std::fmaf(px, qw, -(py * qz)));
    const f32 ry = std::fmaf(-pz, qx, std::fmaf(px, qz, py * qw));
    const f32 rz = std::fmaf(pz, qw, std::fmaf(py, qx, -(px * qy)));

    v.x = std::fmaf(-pw, qx, rx);
    v.y = std::fmaf(-pw, qy, ry);
    v.z = std::fmaf(-pw, qz, rz);
}
#endif

} // namespace

bool NpcTebaFly::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ea8u, 0x10489ea4u, 0x10087488u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10087438u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10087428u>>(type);
}

void NpcTebaFly::leave_() {}

void NpcTebaFly::loadParams_() {
    getStaticParam(&mTurnEnableFrame_s, "TurnEnableFrame");
    getStaticParam(&mStartTurnDist_s, "StartTurnDist");
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getStaticParam(&mInterpolateTurnFrameForMaxSpeed_s, "InterpolateTurnFrameForMaxSpeed");
    getStaticParam(&mInterpolateMoveFrameForMaxSpeed_s, "InterpolateMoveFrameForMaxSpeed");
    getStaticParam(&mTurnEndRad_s, "TurnEndRad");
    getStaticParam(&mMoveSpeedMin_s, "MoveSpeedMin");
    getStaticParam(&mMoveSpeedMax_s, "MoveSpeedMax");
    getStaticParam(&mTurnReduceSpeedRatio_s, "TurnReduceSpeedRatio");
    getStaticParam(&mEvacuateRemainsDist_s, "EvacuateRemainsDist");
    getStaticParam(&mTargetPosRatio_s, "TargetPosRatio");
    getStaticParam(&mPlayerApproachCannonDist_s, "PlayerApproachCannonDist");
}

bool NpcTebaFly::init_(sead::Heap* heap) {
    (void)heap;
    auto* gval_1 = detail::readGlobalPtr(0x104868f4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        return true;
    } else {
        detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x10087478u));
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        return true;
    }
}

void NpcTebaFly::calc_() {
#if BOTW_GUEST_LAYOUT
    void* const actor = detail::ptrOf(mActor);
    void* const sub = botw::abi::call<void*>(0x037966a8u, actor);
    if (sub == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::GuestLocal<sead::Vector3f> remains_pos;
    botw::abi::call<void>(0x02332594u, remains_pos.ptr(), this);

    const void* const player_pos_ptr = botw::abi::call<const void*>(0x02b62a40u);
    botw::GuestLocal<sead::Vector3f> player_pos;
    std::memcpy(&player_pos->x, static_cast<const u8*>(player_pos_ptr) + 0x0, 4u);
    std::memcpy(&player_pos->y, static_cast<const u8*>(player_pos_ptr) + 0x4, 4u);
    std::memcpy(&player_pos->z, static_cast<const u8*>(player_pos_ptr) + 0x8, 4u);

    botw::GuestLocal<sead::Vector3f> actor_pos;
    std::memcpy(&actor_pos->x, detail::fieldPtr(actor, 0x204), 4u);
    std::memcpy(&actor_pos->y, detail::fieldPtr(actor, 0x214), 4u);
    std::memcpy(&actor_pos->z, detail::fieldPtr(actor, 0x224), 4u);

    const f32 dist_to_remains =
        botw::abi::call<f32>(0x03c6fd44u, remains_pos.ptr(), actor_pos.ptr());
    if (dist_to_remains < static_cast<f32>(*mEvacuateRemainsDist_s))
        mNeedsNewTarget = true;

    void* const action_obj = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
    if (detail::readGlobal<u32>(0x1048624cu) == 0u) {
        detail::writeGlobal<u32>(0x1048624cu, 1u);
        detail::writeGlobal<u32>(0x104864acu, 0x10087468u);
    }

    const f32 c_one = detail::readGlobal<f32>(0x100874f4u);
    const f32 c_zero = detail::readGlobal<f32>(0x10087498u);
    const f32 c_half = detail::readGlobal<f32>(0x100874f0u);
    const f32 c_three = detail::readGlobal<f32>(0x1008751cu);
    const f64 c_int_bias = detail::readGlobal<f64>(0x10087510u);
    auto* const rng = botw::global_at<gptr<sead::Random>, 0x1046c948u>().get();

    bool is_type_27 = false;
    if (action_obj != nullptr &&
        detail::vcallAt<u32>(action_obj, 0x1c, 0x0c, detail::globalPtr(0x104864acu)) != 0u &&
        detail::vcallAt<s32>(action_obj, 0x1c, 0x44) == 27) {
        is_type_27 = true;
        mNeedsNewTarget = true;
    }

    bool should_retarget = false;
    if (is_type_27 || detail::readBool(mNeedsNewTarget)) {
        const f32 dist_to_target = botw::abi::call<f32>(0x03c6fd44u, &mTargetPos, actor_pos.ptr());
        if (dist_to_target > static_cast<f32>(*mStartTurnDist_s))
            should_retarget = true;
    }

    if (should_retarget) {
        botw::GuestLocal<sead::Vector3f> cannon_pos;
        const u32 has_cannon = botw::abi::call<u32>(0x023327acu, this, cannon_pos.ptr());
        void* const cur_actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> cur_actor_pos;
        std::memcpy(&cur_actor_pos->x, detail::fieldPtr(cur_actor, 0x204), 4u);
        std::memcpy(&cur_actor_pos->y, detail::fieldPtr(cur_actor, 0x214), 4u);
        std::memcpy(&cur_actor_pos->z, detail::fieldPtr(cur_actor, 0x224), 4u);
        const f32 cur_remains_dist =
            botw::abi::call<f32>(0x03c6fd44u, remains_pos.ptr(), cur_actor_pos.ptr());

        bool evacuate = (cur_remains_dist < static_cast<f32>(*mEvacuateRemainsDist_s));
        if (!evacuate && has_cannon != 0u) {
            const f32 cannon_player_dist =
                botw::abi::call<f32>(0x03c6fd44u, cannon_pos.ptr(), player_pos.ptr());
            if (cannon_player_dist < detail::readGlobal<f32>(0x100874f8u))
                evacuate = true;
        }
        if (!evacuate && static_cast<f32>(player_pos->y) < detail::readGlobal<f32>(0x100874fcu))
            evacuate = true;

        if (evacuate) {
            mTargetPos.x = static_cast<f32>(remains_pos->x) + c_zero;
            mTargetPos.y = static_cast<f32>(remains_pos->y) + detail::readGlobal<f32>(0x10087500u);
            std::memcpy(&mTargetPos.z, &remains_pos->z, 4u);
        } else if (is_type_27) {
            void* const a = detail::ptrOf(mActor);
            mTargetPos.x = detail::readField<f32>(a, 0x204) + c_zero;
            mTargetPos.y = detail::readField<f32>(a, 0x214) + detail::readGlobal<f32>(0x100874f8u);
            std::memcpy(&mTargetPos.z, detail::fieldPtr(a, 0x224), 4u);
        } else if (has_cannon != 0u &&
                   botw::abi::call<f32>(0x03c6fd44u, player_pos.ptr(), cannon_pos.ptr()) <
                       static_cast<f32>(*mPlayerApproachCannonDist_s)) {
            const f32 ratio = static_cast<f32>(*mTargetPosRatio_s);
            const f32 inv_ratio = c_one - ratio;
            mTargetPos.x = static_cast<f32>(cannon_pos->x) * inv_ratio +
                           static_cast<f32>(player_pos->x) * ratio;
            mTargetPos.y = static_cast<f32>(cannon_pos->y) * inv_ratio +
                           static_cast<f32>(player_pos->y) * ratio;
            mTargetPos.z = static_cast<f32>(cannon_pos->z) * inv_ratio +
                           static_cast<f32>(player_pos->z) * ratio;
        } else {
            const f32 ratio = static_cast<f32>(*mTargetPosRatio_s);
            const f32 inv_ratio = c_one - ratio;
            const f32 tx = static_cast<f32>(player_pos->x) * ratio +
                           static_cast<f32>(remains_pos->x) * inv_ratio;
            const f32 ty = static_cast<f32>(player_pos->y) * ratio +
                           static_cast<f32>(remains_pos->y) * inv_ratio;
            const f32 tz = static_cast<f32>(player_pos->z) * ratio +
                           static_cast<f32>(remains_pos->z) * inv_ratio;
            mTargetPos.x = tx;
            mTargetPos.y = ty;
            mTargetPos.z = tz;

            void* const a = detail::ptrOf(mActor);
            botw::GuestLocal<sead::Vector3f> to_player;
            to_player->x = static_cast<f32>(player_pos->x) - tx;
            to_player->y = c_zero;
            to_player->z = static_cast<f32>(player_pos->z) - tz;
            botw::GuestLocal<sead::Vector3f> to_actor;
            to_actor->x = detail::readField<f32>(a, 0x204) - tx;
            to_actor->y = c_zero;
            to_actor->z = detail::readField<f32>(a, 0x224) - tz;

            const f32 ang_low = detail::readGlobal<f32>(0x10087504u);
            const f32 ang_high = detail::readGlobal<f32>(0x10087508u);
            bool need_offset = (angleBetweenVec3(to_player.ptr(), to_actor.ptr()) < ang_low);
            if (!need_offset && angleBetweenVec3(to_player.ptr(), to_actor.ptr()) > ang_high)
                need_offset = true;

            if (need_offset) {
                const u32 r = rng->getU32();
                const f32 sign = s32ToF32WithBias((r & 2u) - 1u, c_int_bias);
                botw::GuestLocal<sead::Vector3f> rot_axis;
                rot_axis->x = c_zero;
                rot_axis->y = detail::readGlobal<f32>(0x10087518u) * sign;
                rot_axis->z = c_zero;

                botw::GuestLocal<std::array<u8, 0x30u>> mtx_buf;
                botw::abi::call<void>(0x020344ecu, mtx_buf.ptr(), rot_axis.ptr());

                const f32 m00 = detail::readField<f32>(mtx_buf.ptr(), 0x00);
                const f32 m01 = detail::readField<f32>(mtx_buf.ptr(), 0x04);
                const f32 m02 = detail::readField<f32>(mtx_buf.ptr(), 0x08);
                const f32 m10 = detail::readField<f32>(mtx_buf.ptr(), 0x0c);
                const f32 m11 = detail::readField<f32>(mtx_buf.ptr(), 0x10);
                const f32 m12 = detail::readField<f32>(mtx_buf.ptr(), 0x14);
                const f32 m20 = detail::readField<f32>(mtx_buf.ptr(), 0x18);
                const f32 m21 = detail::readField<f32>(mtx_buf.ptr(), 0x1c);
                const f32 m22 = detail::readField<f32>(mtx_buf.ptr(), 0x20);

                const f32 vx = to_player->x;
                const f32 vy = to_player->y;
                const f32 vz = to_player->z;
                const f32 ox = std::fmaf(m02, vz, std::fmaf(m00, vx, m01 * vy));
                const f32 oy = std::fmaf(m12, vz, std::fmaf(m10, vx, m11 * vy));
                const f32 oz = std::fmaf(m22, vz, std::fmaf(m20, vx, m21 * vy));

                mTargetPos.x = tx + ox * c_half;
                mTargetPos.y = ty + oy * c_half;
                mTargetPos.z = tz + oz * c_half;
            }
        }

        mIsTurning = true;
        mNeedsNewTarget = false;
        const f32 turn_frames =
            s32ToF32WithBias(static_cast<u32>(static_cast<s32>(*mTurnEnableFrame_s)), c_int_bias);
        mTurnTimer = turn_frames;
        mTurnTimerMax = turn_frames;
        mTurnTimerRate = detail::readGlobal<f32>(0x100874a8u);
    }

    void* const actor_cur = detail::ptrOf(mActor);
    const f32 dx = static_cast<f32>(mTargetPos.x) - detail::readField<f32>(actor_cur, 0x204);
    const f32 dy = static_cast<f32>(mTargetPos.y) - detail::readField<f32>(actor_cur, 0x214);
    const f32 dz = static_cast<f32>(mTargetPos.z) - detail::readField<f32>(actor_cur, 0x224);
    mTargetDir.x = dx;
    mTargetDir.y = dy;
    mTargetDir.z = dz;
    const f32 dir_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (dir_sq > c_zero) {
        const f32 inv_len = invSqrtWithConsts(dir_sq, c_half, c_three);
        mTargetDir.x = static_cast<f32>(mTargetDir.x) * inv_len;
        mTargetDir.y = static_cast<f32>(mTargetDir.y) * inv_len;
        mTargetDir.z = static_cast<f32>(mTargetDir.z) * inv_len;
    }

    if (detail::readBool(mIsTurning)) {
        void* const a = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> front;
        std::memcpy(&front->x, detail::fieldPtr(a, 0x200), 4u);
        std::memcpy(&front->y, detail::fieldPtr(a, 0x210), 4u);
        std::memcpy(&front->z, detail::fieldPtr(a, 0x220), 4u);
        if (angleBetweenVec3(&mTargetDir, front.ptr()) < static_cast<f32>(*mTurnEndRad_s)) {
            mIsTurning = false;
            const f32 min_spd = static_cast<f32>(*mMoveSpeedMin_s);
            const f32 max_spd = static_cast<f32>(*mMoveSpeedMax_s);
            const f32 rand01 = std::bit_cast<f32>((rng->getU32() >> 9u) | 0x3f800000u) - c_one;
            const f32 speed_scale = detail::readGlobal<f32>(0x10087520u);
            mTargetMoveSpeed = std::fmaf(rand01, max_spd - min_spd, min_spd) * speed_scale;
        }
    }

    botw::abi::call<void>(0x037924b4u, &mTurnTimer);

    void* const a_dist = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> pos_check;
    std::memcpy(&pos_check->x, detail::fieldPtr(a_dist, 0x204), 4u);
    std::memcpy(&pos_check->y, detail::fieldPtr(a_dist, 0x214), 4u);
    std::memcpy(&pos_check->z, detail::fieldPtr(a_dist, 0x224), 4u);
    if (botw::abi::call<f32>(0x03c6fd44u, &mTargetPos, pos_check.ptr()) <
            static_cast<f32>(*mStartTurnDist_s) ||
        !(static_cast<f32>(mTurnTimer) > detail::readGlobal<f32>(0x10087524u))) {
        mNeedsNewTarget = true;
    }

    botw::GuestLocal<be<f32>> zero_target;
    if (detail::readBool(mIsTurning)) {
        const f32 turn_spd = static_cast<f32>(*mTurnSpeed_s);
        const f32 turn_frames = static_cast<f32>(*mInterpolateTurnFrameForMaxSpeed_s);
        botw::abi::call<void>(0x037945e8u, &mTurnAngle, mTurnSpeed_s.get(), turn_spd / turn_frames);
        *zero_target = c_zero;
        botw::abi::call<void>(0x037941f0u, &mMoveSpeed, zero_target.ptr(),
                              static_cast<f32>(*mTurnReduceSpeedRatio_s));
    } else {
        *zero_target = c_zero;
        botw::abi::call<void>(0x037941f0u, &mTurnAngle, zero_target.ptr(),
                              detail::readGlobal<f32>(0x10087528u));
        const f32 target_spd = static_cast<f32>(mTargetMoveSpeed);
        const f32 move_frames = static_cast<f32>(*mInterpolateMoveFrameForMaxSpeed_s);
        botw::abi::call<void>(0x037945e8u, &mMoveSpeed, &mTargetMoveSpeed,
                              target_spd / move_frames);
    }

    botw::GuestLocal<sead::Vector3f> cur_dir;
    std::memcpy(&cur_dir->x, detail::fieldPtr(sub, 0x34), 4u);
    std::memcpy(&cur_dir->y, detail::fieldPtr(sub, 0x38), 4u);
    std::memcpy(&cur_dir->z, detail::fieldPtr(sub, 0x3c), 4u);

    const f32 max_angle = static_cast<f32>(mTurnAngle);
    botw::GuestLocal<sead::Vector3f> axis;
    botw::abi::call<void>(0x03c6fc8cu, cur_dir.ptr(), &mTargetDir, axis.ptr());
    const f32 dot_xy = static_cast<f32>(cur_dir->x) * static_cast<f32>(mTargetDir.x) +
                       static_cast<f32>(cur_dir->y) * static_cast<f32>(mTargetDir.y);
    const f32 dot = std::fmaf(static_cast<f32>(cur_dir->z), static_cast<f32>(mTargetDir.z), dot_xy);
    const f32 one_plus_dot = dot + c_one;
    const f32 eps = detail::readGlobal<f32>(0x1008752cu);

    f32 qx = c_zero;
    f32 qy = c_zero;
    f32 qz = c_zero;
    f32 qw = c_one;
    if (one_plus_dot > eps) {
        const f64 cos_max = botw::abi::call<f64>(0x04210d48u, static_cast<f64>(max_angle));
        if (cos_max > static_cast<f64>(dot)) {
            const f32 half_term = static_cast<f32>(cos_max + static_cast<f64>(c_one));
            const f32 s2 = half_term + half_term;
            const f32 inv_s = (s2 > c_zero) ? invSqrtWithConsts(s2, c_half, c_three) : c_zero;
            const f64 sin_max = botw::abi::call<f64>(0x04210514u, static_cast<f64>(max_angle));
            const f32 sin2 = std::fmaf(-dot, dot, c_one);
            const f32 inv_sin = (sin2 > c_zero) ? invSqrtWithConsts(sin2, c_half, c_three) : c_zero;
            const f32 k = inv_s * static_cast<f32>(sin_max * static_cast<f64>(inv_sin));
            qx = static_cast<f32>(axis->x) * k;
            qy = static_cast<f32>(axis->y) * k;
            qz = static_cast<f32>(axis->z) * k;
            qw = (s2 * inv_s) * c_half;
        } else {
            const f32 s2 = one_plus_dot + one_plus_dot;
            const f32 inv_s = (s2 > c_zero) ? invSqrtWithConsts(s2, c_half, c_three) : c_zero;
            qx = static_cast<f32>(axis->x) * inv_s;
            qy = static_cast<f32>(axis->y) * inv_s;
            qz = static_cast<f32>(axis->z) * inv_s;
            qw = (s2 * inv_s) * c_half;
        }
    }

    rotateVec3ByQuat(*cur_dir, qx, qy, qz, qw);

    const f32 out_x = static_cast<f32>(cur_dir->x);
    const f32 out_y = static_cast<f32>(cur_dir->y);
    const f32 out_z = static_cast<f32>(cur_dir->z);
    const f32 out_sq = std::fmaf(out_z, out_z, std::fmaf(out_x, out_x, out_y * out_y));
    if (out_sq > c_zero) {
        const f32 inv_len = invSqrtWithConsts(out_sq, c_half, c_three);
        cur_dir->x = out_x * inv_len;
        cur_dir->y = out_y * inv_len;
        cur_dir->z = out_z * inv_len;
    }

    botw::abi::call<void>(0x02b63230u, sub, cur_dir.ptr());
    botw::abi::call<void>(0x0344b2bcu, sub, cur_dir.ptr());
    botw::abi::call<void>(0x03448b44u, sub, static_cast<f32>(mMoveSpeed));
#endif
}

BOTW_EXPORT(0x0233252c, &NpcTebaFly::init_);
BOTW_EXPORT(0x023329ec, &NpcTebaFly::calc_);
BOTW_EXPORT(0x02333b80, &NpcTebaFly::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023324d8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023338d4, &NpcTebaFly::leave_);
BOTW_EXPORT(0x023338d8, &NpcTebaFly::loadParams_);

} // namespace uking::action

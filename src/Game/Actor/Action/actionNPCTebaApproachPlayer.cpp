// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTebaApproachPlayer.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

constexpr u32 kGetMotionCtrl = 0x037966a8u;
constexpr u32 kResetActorFlag339a080 = 0x0339a080u;
constexpr u32 kAcquirePlayerHandle = 0x02d41c94u;
constexpr u32 kGetActorMtxPtr = 0x030e3a9cu;
constexpr u32 kGetActorVelPtr = 0x030e4334u;
constexpr u32 kUpdateTimer = 0x037924b4u;
constexpr u32 kVec3Length = 0x03c6fcf0u;
constexpr u32 kVec3Distance = 0x03c6fd44u;
constexpr u32 kVec3Cross = 0x03c6fc8cu;
constexpr u32 kCalcSignedAngle = 0x037cd9b8u;
constexpr u32 kMakeMtx33FromEuler = 0x020344ecu;
constexpr u32 kChaseFloat = 0x037941f0u;
constexpr u32 kApproxCos = 0x04210d48u;
constexpr u32 kApproxSin = 0x04210514u;
constexpr u32 kSetMotionDir = 0x02b63230u;
constexpr u32 kOrthoBasisRight = 0x037cfcc4u;
constexpr u32 kTurnCtrlUpdate = 0x02b80f50u;
constexpr u32 kTurnCtrlApply = 0x02b81480u;
constexpr u32 kSetMotionSpeed = 0x03448b44u;
constexpr u32 kDestroyActorHandle = 0x031f9d70u;
constexpr u32 kGlobalUpVecAddr = 0x10549de8u;

inline void writeVec3(void* dst, f32 x, f32 y, f32 z) {
    detail::writeField<f32>(dst, 0x0, x);
    detail::writeField<f32>(dst, 0x4, y);
    detail::writeField<f32>(dst, 0x8, z);
}

inline void normalizeVec3(void* vec) {
    const f32 x = detail::readField<f32>(vec, 0x0);
    const f32 y = detail::readField<f32>(vec, 0x4);
    const f32 z = detail::readField<f32>(vec, 0x8);
    const f32 len_sq = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (len_sq > 0.0f) {
        const f32 inv = detail::invSqrt(len_sq);
        detail::writeField<f32>(vec, 0x0, x * inv);
        detail::writeField<f32>(vec, 0x4, y * inv);
        detail::writeField<f32>(vec, 0x8, z * inv);
    }
}

inline void normalizeXZ(void* vec) {
    const f32 x = detail::readField<f32>(vec, 0x0);
    const f32 z = detail::readField<f32>(vec, 0x8);
    const f32 len_sq = std::fmaf(x, x, z * z);
    if (len_sq > 0.0f) {
        const f32 inv = detail::invSqrt(len_sq);
        detail::writeField<f32>(vec, 0x0, x * inv);
        detail::writeField<f32>(vec, 0x4, detail::readField<f32>(vec, 0x4) * inv);
        detail::writeField<f32>(vec, 0x8, z * inv);
    }
}

inline void mulMtx33Vec3(const void* mtx, f32 x, f32 y, f32 z, f32& ox, f32& oy, f32& oz) {
    const f32 m00 = detail::readField<f32>(mtx, 0x00);
    const f32 m01 = detail::readField<f32>(mtx, 0x04);
    const f32 m02 = detail::readField<f32>(mtx, 0x08);
    const f32 m10 = detail::readField<f32>(mtx, 0x0c);
    const f32 m11 = detail::readField<f32>(mtx, 0x10);
    const f32 m12 = detail::readField<f32>(mtx, 0x14);
    const f32 m20 = detail::readField<f32>(mtx, 0x18);
    const f32 m21 = detail::readField<f32>(mtx, 0x1c);
    const f32 m22 = detail::readField<f32>(mtx, 0x20);
    ox = std::fmaf(m02, z, std::fmaf(m00, x, m01 * y));
    oy = std::fmaf(m12, z, std::fmaf(m10, x, m11 * y));
    oz = std::fmaf(m22, z, std::fmaf(m20, x, m21 * y));
}

} // namespace

NPCTebaApproachPlayer* NPCTebaApproachPlayer::construct(NPCTebaApproachPlayer* self,
                                                        const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<NPCTebaApproachPlayer*>(0x0308e578u, 0xa0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1008731cu);
    self->mUpdateTargetFrame_s = nullptr;
    self->mPlayerMaxHeight_s = nullptr;
    self->mMaxMoveSpeed_s = nullptr;
    self->mTurnSpeed_s = nullptr;
    self->mTurnRadius_s = nullptr;
    self->mReduceMaxSpeedChasePlayer_s = nullptr;

    detail::writeField<u32>(self, 0x34, 0u);
    botw::abi::call<void>(0x03793f2cu, detail::fieldPtr(self, 0x38));
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x4c, 0.0f);

    detail::writeField<u32>(self, 0x94, 0x10087014u);
    botw::abi::call<void>(0x0378dca0u, detail::fieldPtr(self, 0x74));
    detail::writeField<u32>(self, 0x80, 0xffffffffu);
    detail::writeField<u32>(self, 0x84, 0xffffffffu);
    detail::writeField<u32>(self, 0x88, 0u);
    detail::writeField<u32>(self, 0x8c, 0u);
    detail::writeField<u8>(self, 0x90, 0u);
    detail::writeField<u32>(self, 0x94, 0x101ad020u);
    detail::writeField<u32>(self, 0x98, 0x01800019u);
    detail::writeField<u8>(self, 0x9c, 0u);
    detail::writeField<u32>(self, 0x94, 0x10087034u);
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool NPCTebaApproachPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ea0u, 0x10489e9cu, 0x10087054u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10087004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10086ff4u>>(type);
}

bool NPCTebaApproachPlayer::init_(sead::Heap* heap) { return true; }

void NPCTebaApproachPlayer::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* body = botw::abi::call<void*>(kGetMotionCtrl, actor);
    if (body == nullptr) {
        setFailed();
        return;
    }

    if (detail::readField<u8>(this, 0x90) != 0u) {
        botw::abi::call<void>(kResetActorFlag339a080, actor);
    }

    botw::GuestLocal<detail::LocalStorage<0x10u>> handle{};
    detail::writeField<u8>(handle.ptr(), 0x8, 0u);
    detail::writeField<u32>(handle.ptr(), 0x4, 0u);
    detail::writeField<u8>(handle.ptr(), 0x0, 0u);
    botw::abi::call<void>(kAcquirePlayerHandle, handle.ptr());

    void* player_mtx = botw::abi::call<void*>(kGetActorMtxPtr, handle.ptr());
    botw::GuestLocal<sead::Vector3f> player_pos{};
    detail::writeField<u32>(player_pos.ptr(), 0x0, detail::readField<u32>(player_mtx, 0x0c));
    detail::writeField<u32>(player_pos.ptr(), 0x4, detail::readField<u32>(player_mtx, 0x1c));
    detail::writeField<u32>(player_pos.ptr(), 0x8, detail::readField<u32>(player_mtx, 0x2c));

    void* actor_cur = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> actor_pos{};
    detail::writeField<u32>(actor_pos.ptr(), 0x0, detail::readField<u32>(actor_cur, 0x204));
    detail::writeField<u32>(actor_pos.ptr(), 0x4, detail::readField<u32>(actor_cur, 0x214));
    detail::writeField<u32>(actor_pos.ptr(), 0x8, detail::readField<u32>(actor_cur, 0x224));

    botw::abi::call<void>(kUpdateTimer, detail::fieldPtr(this, 0x44));
    void* player_vel = botw::abi::call<void*>(kGetActorVelPtr, handle.ptr());
    const f32 player_speed = botw::abi::call<f32>(kVec3Length, player_vel);

    const f32 zero = detail::readGlobal<f32>(0x10087250u);
    const f32 neg_one = detail::readGlobal<f32>(0x10087254u);
    const f32 half = detail::readGlobal<f32>(0x10087268u);
    const f32 one = detail::readGlobal<f32>(0x10087270u);
    const f32 slow_thresh = detail::readGlobal<f32>(0x10087274u);
    const f32 eps = detail::readGlobal<f32>(0x10087280u);
    const f32 min_speed = detail::readGlobal<f32>(0x1008729cu);

    botw::GuestLocal<sead::Vector3f> cross_out{};
    botw::GuestLocal<be<f32>> angle_out{};
    botw::GuestLocal<detail::LocalStorage<0x24u>> rot_mtx{};
    botw::GuestLocal<sead::Vector3f> euler{};

    if (!(player_speed >= slow_thresh)) {
        void* actor_fwd = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> fwd_xz{};
        writeVec3(fwd_xz.ptr(), detail::readField<f32>(actor_fwd, 0x200), zero,
                  detail::readField<f32>(actor_fwd, 0x220));
        normalizeXZ(fwd_xz.ptr());

        botw::GuestLocal<sead::Vector3f> to_actor_xz{};
        writeVec3(to_actor_xz.ptr(),
                  detail::readField<f32>(actor_pos.ptr(), 0x0) -
                      detail::readField<f32>(player_pos.ptr(), 0x0),
                  zero,
                  detail::readField<f32>(actor_pos.ptr(), 0x8) -
                      detail::readField<f32>(player_pos.ptr(), 0x8));
        normalizeXZ(to_actor_xz.ptr());

        botw::abi::call<void>(kCalcSignedAngle, cross_out.ptr(), angle_out.ptr(), fwd_xz.ptr(),
                              to_actor_xz.ptr(), detail::globalPtr(kGlobalUpVecAddr));

        const f32 turn_rad = detail::readField<f32>(detail::ptrOf(mTurnRadius_s), 0x0);
        const f32 scaled_x = detail::readField<f32>(to_actor_xz.ptr(), 0x0) * turn_rad;
        const f32 scaled_y = detail::readField<f32>(to_actor_xz.ptr(), 0x4) * turn_rad;
        const f32 scaled_z = detail::readField<f32>(to_actor_xz.ptr(), 0x8) * turn_rad;

        const f32 sign = (detail::readField<f32>(cross_out.ptr(), 0x4) >= 0.0f) ? one : neg_one;
        const f32 yaw =
            (-sign * detail::readGlobal<f32>(0x10087278u)) / detail::readGlobal<f32>(0x1008727cu);
        writeVec3(euler.ptr(), zero, yaw, zero);
        botw::abi::call<void>(kMakeMtx33FromEuler, rot_mtx.ptr(), euler.ptr());

        f32 rx = 0.0f;
        f32 ry = 0.0f;
        f32 rz = 0.0f;
        mulMtx33Vec3(rot_mtx.ptr(), scaled_x, scaled_y, scaled_z, rx, ry, rz);
        detail::writeField<f32>(this, 0x2c, detail::readField<f32>(player_pos.ptr(), 0x4) + ry);
        detail::writeField<f32>(this, 0x28, detail::readField<f32>(player_pos.ptr(), 0x0) + rx);
        detail::writeField<f32>(this, 0x30, detail::readField<f32>(player_pos.ptr(), 0x8) + rz);
    } else if (!(detail::readField<f32>(this, 0x44) > eps)) {
        const s32 raw_frames =
            static_cast<s32>(detail::readField<u32>(detail::ptrOf(mUpdateTargetFrame_s), 0x0));
        const f32 frames = static_cast<f32>(raw_frames);
        detail::writeField<f32>(this, 0x44, frames);
        detail::writeField<f32>(this, 0x48, frames);
        detail::writeField<f32>(this, 0x4c, neg_one);

        void* player_mtx2 = botw::abi::call<void*>(kGetActorMtxPtr, handle.ptr());
        botw::GuestLocal<sead::Vector3f> player_fwd{};
        detail::writeField<u32>(player_fwd.ptr(), 0x0, detail::readField<u32>(player_mtx2, 0x08));
        detail::writeField<u32>(player_fwd.ptr(), 0x4, detail::readField<u32>(player_mtx2, 0x18));
        detail::writeField<u32>(player_fwd.ptr(), 0x8, detail::readField<u32>(player_mtx2, 0x28));

        botw::GuestLocal<sead::Vector3f> to_player_xz{};
        writeVec3(to_player_xz.ptr(),
                  detail::readField<f32>(player_pos.ptr(), 0x0) -
                      detail::readField<f32>(actor_pos.ptr(), 0x0),
                  zero,
                  detail::readField<f32>(player_pos.ptr(), 0x8) -
                      detail::readField<f32>(actor_pos.ptr(), 0x8));
        normalizeXZ(to_player_xz.ptr());

        botw::abi::call<void>(kCalcSignedAngle, cross_out.ptr(), angle_out.ptr(), player_fwd.ptr(),
                              to_player_xz.ptr(), detail::globalPtr(kGlobalUpVecAddr));

        const f32 turn_rad = detail::readField<f32>(detail::ptrOf(mTurnRadius_s), 0x0);
        const f32 scaled_x = detail::readField<f32>(player_fwd.ptr(), 0x0) * turn_rad;
        const f32 scaled_y = detail::readField<f32>(player_fwd.ptr(), 0x4) * turn_rad;
        const f32 scaled_z = detail::readField<f32>(player_fwd.ptr(), 0x8) * turn_rad;

        const f32 sign = (detail::readField<f32>(cross_out.ptr(), 0x4) >= 0.0f) ? one : neg_one;
        const f32 yaw = -sign * detail::readGlobal<f32>(0x10087290u);
        writeVec3(euler.ptr(), zero, yaw, zero);
        botw::abi::call<void>(kMakeMtx33FromEuler, rot_mtx.ptr(), euler.ptr());

        f32 rx = 0.0f;
        f32 ry = 0.0f;
        f32 rz = 0.0f;
        mulMtx33Vec3(rot_mtx.ptr(), scaled_x, scaled_y, scaled_z, rx, ry, rz);
        detail::writeField<f32>(this, 0x2c, detail::readField<f32>(player_pos.ptr(), 0x4) + ry);
        detail::writeField<f32>(this, 0x30, detail::readField<f32>(player_pos.ptr(), 0x8) + rz);
        detail::writeField<f32>(this, 0x28, detail::readField<f32>(player_pos.ptr(), 0x0) + rx);
    }

    const f32 turn_rad = detail::readField<f32>(detail::ptrOf(mTurnRadius_s), 0x0);
    f32 max_speed = detail::readField<f32>(detail::ptrOf(mMaxMoveSpeed_s), 0x0);
    const f32 dist0 = botw::abi::call<f32>(kVec3Distance, player_pos.ptr(), actor_pos.ptr());
    const f32 clamped_dist = (dist0 - turn_rad >= 0.0f) ? dist0 : turn_rad;
    const f32 ratio = clamped_dist / detail::readField<f32>(detail::ptrOf(mTurnRadius_s), 0x0);
    f32 reduce = detail::readField<f32>(detail::ptrOf(mReduceMaxSpeedChasePlayer_s), 0x0) / ratio;

    const f32 dist1 = botw::abi::call<f32>(kVec3Distance, player_pos.ptr(), actor_pos.ptr());
    if (dist1 > detail::readGlobal<f32>(0x10087294u)) {
        const f32 base_speed = detail::readField<f32>(detail::ptrOf(mMaxMoveSpeed_s), 0x0);
        reduce = zero;
        max_speed = base_speed + base_speed;
    } else {
        const f32 dist2 = botw::abi::call<f32>(kVec3Distance, player_pos.ptr(), actor_pos.ptr());
        if (dist2 > detail::readGlobal<f32>(0x10087298u)) {
            reduce = zero;
            max_speed = detail::readField<f32>(detail::ptrOf(mMaxMoveSpeed_s), 0x0);
        }
    }

    const f32 speed_diff = max_speed - reduce;
    const f32 clamped_speed = (min_speed - speed_diff >= 0.0f) ? min_speed : speed_diff;
    botw::GuestLocal<be<f32>> desired_speed(clamped_speed * detail::readGlobal<f32>(0x100872a0u));
    botw::abi::call<void>(kChaseFloat, detail::fieldPtr(this, 0x38), desired_speed.ptr(),
                          min_speed);

    botw::GuestLocal<sead::Vector3f> cur_dir{};
    detail::writeField<u32>(cur_dir.ptr(), 0x0, detail::readField<u32>(body, 0x34));
    detail::writeField<u32>(cur_dir.ptr(), 0x4, detail::readField<u32>(body, 0x38));
    detail::writeField<u32>(cur_dir.ptr(), 0x8, detail::readField<u32>(body, 0x3c));

    botw::GuestLocal<sead::Vector3f> to_target{};
    writeVec3(to_target.ptr(),
              detail::readField<f32>(this, 0x28) - detail::readField<f32>(actor_pos.ptr(), 0x0),
              detail::readField<f32>(this, 0x2c) - detail::readField<f32>(actor_pos.ptr(), 0x4),
              detail::readField<f32>(this, 0x30) - detail::readField<f32>(actor_pos.ptr(), 0x8));
    normalizeVec3(to_target.ptr());

    const f32 turn_speed = detail::readField<f32>(detail::ptrOf(mTurnSpeed_s), 0x0);
    botw::GuestLocal<sead::Vector3f> cross_axis{};
    botw::abi::call<void>(kVec3Cross, cur_dir.ptr(), to_target.ptr(), cross_axis.ptr());

    const f32 dot = std::fmaf(
        detail::readField<f32>(cur_dir.ptr(), 0x8), detail::readField<f32>(to_target.ptr(), 0x8),
        detail::readField<f32>(cur_dir.ptr(), 0x0) * detail::readField<f32>(to_target.ptr(), 0x0) +
            detail::readField<f32>(cur_dir.ptr(), 0x4) *
                detail::readField<f32>(to_target.ptr(), 0x4));
    const f32 dot_plus_one = dot + one;

    f32 qx = zero;
    f32 qy = zero;
    f32 qz = zero;
    f32 qw = one;
    if (dot_plus_one > detail::readGlobal<f32>(0x100872a4u)) {
        const f32 cos_limit = botw::abi::call<f32>(kApproxCos, turn_speed);
        if (cos_limit > dot) {
            const f32 c1 = cos_limit + one;
            const f32 s2 = c1 + c1;
            const f32 inv_s = (s2 > 0.0f) ? detail::invSqrt(s2) : zero;
            const f32 sin_limit = botw::abi::call<f32>(kApproxSin, turn_speed);
            const f32 sin_rem = detail::nmsub(dot, dot, one);
            const f32 inv_cross = (sin_rem > 0.0f) ? detail::invSqrt(sin_rem) : zero;
            const f32 axis_scale = inv_s * (sin_limit * inv_cross);
            qx = detail::readField<f32>(cross_axis.ptr(), 0x0) * axis_scale;
            qy = detail::readField<f32>(cross_axis.ptr(), 0x4) * axis_scale;
            qz = detail::readField<f32>(cross_axis.ptr(), 0x8) * axis_scale;
            qw = (s2 * inv_s) * half;
        } else {
            const f32 s2 = dot_plus_one + dot_plus_one;
            const f32 inv_s = (s2 > 0.0f) ? detail::invSqrt(s2) : zero;
            qx = detail::readField<f32>(cross_axis.ptr(), 0x0) * inv_s;
            qy = detail::readField<f32>(cross_axis.ptr(), 0x4) * inv_s;
            qz = detail::readField<f32>(cross_axis.ptr(), 0x8) * inv_s;
            qw = (s2 * inv_s) * half;
        }
    }

    detail::rotateVecByQuat(*cur_dir, qx, qy, qz, qw);
    normalizeVec3(cur_dir.ptr());
    botw::abi::call<void>(kSetMotionDir, body, cur_dir.ptr());

    botw::GuestLocal<sead::Vector3f> norm_dir{};
    detail::writeField<u32>(norm_dir.ptr(), 0x0, detail::readField<u32>(cur_dir.ptr(), 0x0));
    detail::writeField<u32>(norm_dir.ptr(), 0x4, detail::readField<u32>(cur_dir.ptr(), 0x4));
    detail::writeField<u32>(norm_dir.ptr(), 0x8, detail::readField<u32>(cur_dir.ptr(), 0x8));
    normalizeVec3(norm_dir.ptr());

    botw::GuestLocal<sead::Vector3f> neg_body_dir{};
    const f32 bx = -detail::readField<f32>(body, 0x40);
    const f32 by = -detail::readField<f32>(body, 0x44);
    const f32 bz = -detail::readField<f32>(body, 0x48);
    f32 b_len = std::fmaf(bz, bz, std::fmaf(bx, bx, by * by));
    writeVec3(neg_body_dir.ptr(), bx, by, bz);
    if (b_len > 0.0f) {
        const f32 inv = detail::invSqrt(b_len);
        writeVec3(neg_body_dir.ptr(), bx * inv, by * inv, bz * inv);
        b_len = b_len * inv;
    }
    if (!(b_len >= eps)) {
        detail::writeField<u32>(neg_body_dir.ptr(), 0x0, detail::readGlobal<u32>(kGlobalUpVecAddr));
        detail::writeField<u32>(neg_body_dir.ptr(), 0x4,
                                detail::readGlobal<u32>(kGlobalUpVecAddr + 4u));
        detail::writeField<u32>(neg_body_dir.ptr(), 0x8,
                                detail::readGlobal<u32>(kGlobalUpVecAddr + 8u));
    }

    botw::GuestLocal<sead::Vector3f> right{};
    botw::abi::call<void>(kOrthoBasisRight, right.ptr(), neg_body_dir.ptr(), norm_dir.ptr());
    normalizeVec3(right.ptr());
    botw::abi::call<void>(kTurnCtrlUpdate, detail::fieldPtr(this, 0x50), norm_dir.ptr(),
                          right.ptr(), 1u, detail::readGlobal<f32>(0x100872a8u));
    botw::abi::call<void>(kTurnCtrlApply, detail::fieldPtr(this, 0x50), body);
    botw::abi::call<void>(kSetMotionSpeed, body, detail::readField<f32>(this, 0x38));
    botw::abi::call<void>(kDestroyActorHandle, handle.ptr(), 2u);
}

void NPCTebaApproachPlayer::loadParams_() {
    getStaticParam(&mUpdateTargetFrame_s, "UpdateTargetFrame");
    getStaticParam(&mPlayerMaxHeight_s, "PlayerMaxHeight");
    getStaticParam(&mMaxMoveSpeed_s, "MaxMoveSpeed");
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getStaticParam(&mTurnRadius_s, "TurnRadius");
    getStaticParam(&mReduceMaxSpeedChasePlayer_s, "ReduceMaxSpeedChasePlayer");
}

bool NPCTebaApproachPlayer::handleMessage_(const ksys::Message& message) {
    u8 val_1 = detail::readField<u8>(this, 0x90);
    if (val_1 != 0) {
        return false;
    }
    return botw::abi::tail_call<bool>(0x02b343fcu, detail::fieldPtr(this, 0x74), &message);
}

BOTW_EXPORT(0x023306d0, &NPCTebaApproachPlayer::construct);
BOTW_EXPORT(0x02331824, &NPCTebaApproachPlayer::handleMessage_);
BOTW_EXPORT(0x02332294, &NPCTebaApproachPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02330904, &NPCTebaApproachPlayer::init_);
BOTW_EXPORT(0x023309f0, &NPCTebaApproachPlayer::calc_);
BOTW_EXPORT(0x02331730, &NPCTebaApproachPlayer::loadParams_);

} // namespace uking::action

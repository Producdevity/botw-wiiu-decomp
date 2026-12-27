// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelAttackASPlay.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

inline f32 invSqrtExact(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 est_sq = est * est;
    return std::fmaf(-est_sq, x, three) * (est * half);
}

inline void copyActorMatrixColBits(sead::Vector3f& dst, const void* actor, s32 base_offset) {
    detail::writeField<u32>(&dst, 0x0, detail::readField<u32>(actor, base_offset));
    detail::writeField<u32>(&dst, 0x4, detail::readField<u32>(actor, base_offset + 0x10));
    detail::writeField<u32>(&dst, 0x8, detail::readField<u32>(actor, base_offset + 0x20));
}

inline void copyVec3Bits(sead::Vector3f& dst, const void* src, s32 base_offset) {
    detail::writeField<u32>(&dst, 0x0, detail::readField<u32>(src, base_offset));
    detail::writeField<u32>(&dst, 0x4, detail::readField<u32>(src, base_offset + 0x4));
    detail::writeField<u32>(&dst, 0x8, detail::readField<u32>(src, base_offset + 0x8));
}

inline void writeNegatedWorldUp(sead::Vector3f& dst) {
    detail::writeField<u32>(&dst, 0x0, detail::readGlobal<u32>(0x10549de8u) ^ 0x80000000u);
    detail::writeField<u32>(&dst, 0x4, detail::readGlobal<u32>(0x10549decu) ^ 0x80000000u);
    detail::writeField<u32>(&dst, 0x8, detail::readGlobal<u32>(0x10549df0u) ^ 0x80000000u);
}

inline void scaleVec3(sead::Vector3f& dst, const sead::Vector3f& src, f32 scale) {
    dst.x = static_cast<f32>(src.x) * scale;
    dst.y = static_cast<f32>(src.y) * scale;
    dst.z = static_cast<f32>(src.z) * scale;
}

} // namespace

void LynelAttackASPlay::calc_() {
    botw::abi::call<void>(0x022e9fa8u, this);

    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> actor_pos;
    copyActorMatrixColBits(*actor_pos, actor, 0x204);

    botw::abi::call<void>(0x022e9c18u, this, actor_pos.ptr());
    botw::abi::call<void>(0x022ea0e8u, this, actor_pos.ptr());

    void* phys_init = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    const f32 jump_reduce = detail::readField<f32>(detail::ptrOf(mJumpUpSpeedReduceRatio_s), 0x0);
    botw::abi::call<void>(0x02b74344u, phys_init, jump_reduce);

    const u8 initial_flags = detail::readField<u8>(this, 0x134);
    const f32 scale_const = detail::readGlobal<f32>(0x1007a97cu);

    if ((initial_flags & 0x01u) != 0u) {
        void* tracker = detail::fieldPtr(this, 0x54);
        botw::abi::call<void>(0x02b39a88u, tracker);
        const f32 turn_rate = detail::readGlobal<f32>(0x1007a988u);
        const f32 rot_speed = detail::readField<f32>(detail::ptrOf(mRotSpeed_s), 0x0);
        const f32 rot_acc_ratio = detail::readField<f32>(detail::ptrOf(mRotAccRatio_s), 0x0);
        botw::abi::call<void>(0x02b39a9cu, tracker, detail::ptrOf(mTargetPos_d), turn_rate,
                              rot_speed, rot_acc_ratio);

        if ((detail::readField<u8>(this, 0x134) & 0x04u) == 0u)
            return;

        botw::GuestLocal<sead::Vector3f> front;
        copyActorMatrixColBits(*front, detail::ptrOf(mActor), 0x200);

        const f32 fx = static_cast<f32>(front->x);
        const f32 fy = static_cast<f32>(front->y);
        const f32 fz = static_cast<f32>(front->z);
        const f32 front_sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
        const f32 eps = detail::readGlobal<f32>(0x1007a968u);
        const f32 half = detail::readGlobal<f32>(0x1007a96cu);
        const f32 three = detail::readGlobal<f32>(0x1007a970u);
        if (front_sq > eps) {
            const f32 inv = invSqrtExact(front_sq, half, three);
            front->x = fx * inv;
            front->y = fy * inv;
            front->z = fz * inv;
        }

        botw::GuestLocal<be<f32>> scaled_speed;
        *scaled_speed = detail::readField<f32>(this, 0x138) * scale_const;

        void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
        if (!phys)
            return;

        botw::GuestLocal<sead::Vector3f> current_pos;
        copyActorMatrixColBits(*current_pos, detail::ptrOf(mActor), 0x204);
        botw::abi::call<void>(0x022ea464u, this, scaled_speed.ptr(), current_pos.ptr());
        botw::abi::call<void>(0x022ea654u, this, scaled_speed.ptr(), current_pos.ptr());

        sead::Vector3f lin_vel;
        copyVec3Bits(lin_vel, phys, 0x34);
        const f32 cur_speed = botw::abi::call<f32>(0x0344a2c0u, phys);
        const f32 boost = static_cast<f32>(*scaled_speed);

        const f32 ax = static_cast<f32>(lin_vel.x) * cur_speed;
        const f32 ay = static_cast<f32>(lin_vel.y) * cur_speed;
        const f32 az = static_cast<f32>(lin_vel.z) * cur_speed;
        const f32 bx = static_cast<f32>(front->x) * boost;
        const f32 by = static_cast<f32>(front->y) * boost;
        const f32 bz = static_cast<f32>(front->z) * boost;

        const f32 vx = ax + bx;
        const f32 vy = ay + by;
        const f32 vz = az + bz;

        botw::GuestLocal<sead::Vector3f> new_dir;
        new_dir->x = vx;
        new_dir->y = vy;
        new_dir->z = vz;

        f32 new_speed = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
        if (new_speed > eps) {
            const f32 inv = invSqrtExact(new_speed, half, three);
            new_dir->x = vx * inv;
            new_dir->y = vy * inv;
            new_dir->z = vz * inv;
            new_speed = new_speed * inv;
        }
        botw::abi::call<void>(0x0344a29cu, phys, new_dir.ptr());
        botw::abi::call<void>(0x03448b44u, phys, new_speed);
        return;
    }

    const bool use_anime = detail::readField<u8>(detail::ptrOf(mUseAnimeDriven_s), 0x0) != 0u;
    void* current_actor = detail::ptrOf(mActor);
    if (use_anime) {
        void* as_ctrl = detail::readPtr(current_actor, 0x394);
        void* phys = botw::abi::call<void*>(0x037966a8u, current_actor);
        if (!as_ctrl || !phys) {
            detail::setFailed(this);
            return;
        }

        const u8 state_flags = detail::readField<u8>(this, 0x134);
        if ((state_flags & 0x04u) != 0u) {
            if ((state_flags & 0x02u) != 0u) {
                botw::abi::call<void>(0x022ea750u, this, phys, actor_pos.ptr());
            } else {
                const auto* anime_vel =
                    botw::abi::call<const sead::Vector3f*>(0x0370edecu, as_ctrl);
                botw::GuestLocal<sead::Vector3f> scaled_vel;
                scaleVec3(*scaled_vel, *anime_vel, scale_const);
                botw::abi::call<void>(0x0344afc8u, phys, scaled_vel.ptr());
            }
            botw::abi::call<void>(0x022ea9d0u, this, phys, actor_pos.ptr());
            return;
        }

        if ((state_flags & 0x08u) != 0u) {
            if ((state_flags & 0x02u) != 0u) {
                botw::abi::call<void>(0x022ea750u, this, phys, actor_pos.ptr());
            } else {
                const auto* anime_vel =
                    botw::abi::call<const sead::Vector3f*>(0x0370edecu, as_ctrl);
                botw::GuestLocal<sead::Vector3f> scaled_vel;
                scaleVec3(*scaled_vel, *anime_vel, scale_const);
                botw::abi::call<void>(0x0344afc8u, phys, scaled_vel.ptr());
            }
            botw::abi::call<void>(0x022ead50u, this, phys, actor_pos.ptr());
            return;
        }

        if ((state_flags & 0x02u) != 0u) {
            const f32 blend = detail::readGlobal<f32>(0x1007a980u);
            botw::abi::call<void>(0x033099e0u, as_ctrl, phys, blend);
            botw::abi::call<void>(0x022ea750u, this, phys, actor_pos.ptr());
            return;
        }

        void* mover = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424);
        if (!mover) {
            const f32 blend = detail::readGlobal<f32>(0x1007a980u);
            botw::abi::call<void>(0x0330970cu, as_ctrl, phys, blend);
            return;
        }
        botw::abi::call<void>(0x03309c1cu, mover, as_ctrl, phys);
        return;
    }

    void* phys = botw::abi::call<void*>(0x037966a8u, current_actor);
    if (!phys) {
        detail::setFailed(this);
        return;
    }

    const u8 state_flags = detail::readField<u8>(this, 0x134);
    if ((state_flags & 0x04u) != 0u) {
        if ((state_flags & 0x02u) != 0u) {
            botw::abi::call<void>(0x022ea750u, this, phys, actor_pos.ptr());
        } else {
            const f32 rot_reduce = detail::readField<f32>(detail::ptrOf(mRotReduceRatio_s), 0x0);
            botw::abi::call<void>(0x02b744a0u, phys, rot_reduce);
        }
        botw::abi::call<void>(0x022ea9d0u, this, phys, actor_pos.ptr());
        return;
    }

    if ((state_flags & 0x08u) != 0u) {
        if ((state_flags & 0x02u) != 0u) {
            botw::abi::call<void>(0x022ea750u, this, phys, actor_pos.ptr());
        } else {
            const f32 rot_reduce = detail::readField<f32>(detail::ptrOf(mRotReduceRatio_s), 0x0);
            botw::abi::call<void>(0x02b744a0u, phys, rot_reduce);
        }
        botw::abi::call<void>(0x022ead50u, this, phys, actor_pos.ptr());
        return;
    }

    botw::GuestLocal<sead::Vector3f> neg_up;
    writeNegatedWorldUp(*neg_up);
    const f32 pos_reduce = detail::readField<f32>(detail::ptrOf(mPosReduceRatio_s), 0x0);
    if ((state_flags & 0x02u) != 0u) {
        botw::abi::call<void>(0x02b73c60u, phys, neg_up.ptr(), pos_reduce);
        botw::abi::call<void>(0x022ea750u, this, phys, actor_pos.ptr());
        return;
    }

    botw::abi::call<void>(0x02b73c60u, phys, neg_up.ptr(), pos_reduce);
    const f32 rot_reduce = detail::readField<f32>(detail::ptrOf(mRotReduceRatio_s), 0x0);
    botw::abi::call<void>(0x02b744a0u, phys, rot_reduce);
}

void LynelAttackASPlay::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mEndState_s, "EndState");
    getStaticParam(&mChangeableTiming_s, "ChangeableTiming");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mTransAccRatio_s, "TransAccRatio");
    getStaticParam(&mRotAccRatio_s, "RotAccRatio");
    getStaticParam(&mRange_s, "Range");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mJumpUpSpeedReduceRatio_s, "JumpUpSpeedReduceRatio");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mUseAnimeDriven_s, "UseAnimeDriven");
    getStaticParam(&mIsCheckNavMesh_s, "IsCheckNavMesh");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LynelAttackASPlay::init_(sead::Heap* heap) { return true; }

bool LynelAttackASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104899e0u, 0x104899dcu, 0x1007a958u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007a948u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007a938u>>(type);
}

void LynelAttackASPlay::leave_() {
    botw::abi::tail_call<void>(0x02b39830u, detail::fieldPtr(this, 0x54));
}

BOTW_EXPORT(0x022eae38, &LynelAttackASPlay::calc_);
BOTW_EXPORT(0x022eb7f0, &LynelAttackASPlay::leave_);
BOTW_EXPORT(0x022eb7f8, &LynelAttackASPlay::loadParams_);

BOTW_EXPORT(0x022e9c10, &LynelAttackASPlay::init_);
BOTW_EXPORT(0x022ebe04, &LynelAttackASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

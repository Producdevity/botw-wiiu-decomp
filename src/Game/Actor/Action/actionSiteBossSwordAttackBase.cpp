// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordAttackBase.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

void SiteBossSwordAttackBase::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* body = botw::abi::call<void*>(0x037966a8u, actor);
    if (body == nullptr) {
        setFailed();
        return;
    }

    botw::GuestLocal<std::array<be<u32>, 3>> up_vec;
    (*up_vec)[0] = detail::readGlobal<u32>(0x10549de8u);
    (*up_vec)[1] = detail::readGlobal<u32>(0x10549decu);
    (*up_vec)[2] = detail::readGlobal<u32>(0x10549df0u);

    botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x5c), detail::ptrOf(mActor));

    actor = detail::ptrOf(mActor);
    const u32 actor_x_bits = detail::readField<u32>(actor, 0x204);
    const u32 actor_y_bits = detail::readField<u32>(actor, 0x214);
    const u32 actor_z_bits = detail::readField<u32>(actor, 0x224);

    const auto* target_pos = detail::ptrOf(mTargetPos_d);
    const u32 target_x_bits = detail::readField<u32>(target_pos, 0x0);
    const u32 target_z_bits = detail::readField<u32>(target_pos, 0x8);

    const f32 zero_f = detail::readGlobal<f32>(0x100a48d8u);
    botw::GuestLocal<sead::Vector3f> diff;
    diff->x = std::bit_cast<f32>(target_x_bits) - std::bit_cast<f32>(actor_x_bits);
    diff->y = zero_f;
    diff->z = std::bit_cast<f32>(target_z_bits) - std::bit_cast<f32>(actor_z_bits);

    const u32 move_mode = botw::abi::call<u32>(0x029534d8u, actor, 41u, 0u, 0u, 0u);
    const f32 avoid_pad = detail::readGlobal<f32>(0x100a48f4u);

    if (move_mode != 0u) {
        const f32 rate_denom = detail::readGlobal<f32>(0x100a48f8u);
        const f32 rot_spd = detail::readField<f32>(detail::ptrOf(mRotSpd_s), 0x0);
        const f32 target_rate = detail::readGlobal<f32>(0x100a48fcu);
        botw::abi::call<void>(0x037942c0u, detail::fieldPtr(this, 0x50), target_rate,
                              rot_spd / rate_denom);
        botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x50));

        const f32 cur_rate = detail::readField<f32>(this, 0x50);
        const f32 base_rot_ratio = detail::readField<f32>(detail::ptrOf(mBaseRotRatio_s), 0x0);
        botw::abi::call<void>(0x02b7fe28u, detail::fieldPtr(this, 0x5c), diff.ptr(), up_vec.ptr(),
                              1u, base_rot_ratio, cur_rate, cur_rate / rate_denom);

        const f32 dx = static_cast<f32>(diff->x);
        const f32 dy = static_cast<f32>(diff->y);
        const f32 dz = static_cast<f32>(diff->z);
        const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        f32 len = len_sq;
        if (len_sq > zero_f) {
            const f32 inv_len = detail::invSqrt(len_sq);
            diff->x = dx * inv_len;
            diff->y = dy * inv_len;
            diff->z = dz * inv_len;
            len = len_sq * inv_len;
        }

        const f32 keep_dist = detail::readField<f32>(detail::ptrOf(mKeepDistance_s), 0x0);
        const f32 far_mult = detail::readGlobal<f32>(0x100a4904u);
        const f32 near_mult = detail::readGlobal<f32>(0x100a4900u);

        botw::GuestLocal<std::array<be<u32>, 12>> mtx;
        (*mtx)[0] = detail::readField<u32>(this, 0x5c);
        (*mtx)[1] = detail::readField<u32>(this, 0x60);
        (*mtx)[2] = detail::readField<u32>(this, 0x64);
        (*mtx)[4] = detail::readField<u32>(this, 0x68);
        (*mtx)[5] = detail::readField<u32>(this, 0x6c);
        (*mtx)[6] = detail::readField<u32>(this, 0x70);
        (*mtx)[8] = detail::readField<u32>(this, 0x74);
        (*mtx)[9] = detail::readField<u32>(this, 0x78);
        (*mtx)[10] = detail::readField<u32>(this, 0x7c);

        if (len > keep_dist * far_mult) {
            const f32 double_keep = keep_dist + keep_dist;
            const f32 move_speed = detail::readField<f32>(detail::ptrOf(mMoveSpeed_s), 0x0);
            const f32 limit = (len > double_keep) ? (len * near_mult) : move_speed;
            const f32 speed = (move_speed - limit >= 0.0f) ? limit : move_speed;
            const f32 step = speed * detail::getWorldDelta();
            (*mtx)[3] = std::bit_cast<u32>(std::bit_cast<f32>(actor_x_bits) +
                                           static_cast<f32>(diff->x) * step);
            (*mtx)[7] = std::bit_cast<u32>(std::bit_cast<f32>(actor_y_bits) +
                                           static_cast<f32>(diff->y) * step);
            (*mtx)[11] = std::bit_cast<u32>(std::bit_cast<f32>(actor_z_bits) +
                                            static_cast<f32>(diff->z) * step);
        } else if (len < keep_dist * near_mult) {
            const f32 move_speed = detail::readField<f32>(detail::ptrOf(mMoveSpeed_s), 0x0);
            const f32 speed = (move_speed - len >= 0.0f) ? len : move_speed;
            const f32 step = speed * detail::getWorldDelta();
            (*mtx)[3] = std::bit_cast<u32>(std::bit_cast<f32>(actor_x_bits) -
                                           static_cast<f32>(diff->x) * step);
            (*mtx)[7] = std::bit_cast<u32>(std::bit_cast<f32>(actor_y_bits) -
                                           static_cast<f32>(diff->y) * step);
            (*mtx)[11] = std::bit_cast<u32>(std::bit_cast<f32>(actor_z_bits) -
                                            static_cast<f32>(diff->z) * step);
        } else {
            (*mtx)[3] = actor_x_bits;
            (*mtx)[7] = actor_y_bits;
            (*mtx)[11] = actor_z_bits;
        }

        botw::abi::call<void>(0x0344b07cu, body, mtx.ptr());
    } else {
        botw::GuestLocal<sead::Vector3f> vel;
        botw::abi::call<void>(0x0344e698u, body, vel.ptr());
        const f32 scale = detail::readGlobal<f32>(0x100a4908u);
        vel->x = static_cast<f32>(vel->x) * scale;
        vel->y = static_cast<f32>(vel->y) * scale;
        vel->z = static_cast<f32>(vel->z) * scale;
        botw::abi::call<void>(0x0344afc8u, body, vel.ptr());

        botw::GuestLocal<std::array<be<u32>, 3>> body_pos;
        botw::abi::call<void>(0x0344a890u, body, body_pos.ptr());
        const f32 reduce_ratio = detail::readField<f32>(detail::ptrOf(mPosReduceRatio_s), 0x0);
        vel->x = std::bit_cast<f32>(static_cast<u32>((*body_pos)[0])) * reduce_ratio;
        vel->y = std::bit_cast<f32>(static_cast<u32>((*body_pos)[1])) * reduce_ratio;
        vel->z = std::bit_cast<f32>(static_cast<u32>((*body_pos)[2])) * reduce_ratio;
        botw::abi::call<void>(0x0344ae90u, body, vel.ptr());
    }

    const f32 side_dist = detail::readField<f32>(detail::ptrOf(mJustAvoidSideDist_s), 0x0);
    const f32 back_dist = detail::readField<f32>(detail::ptrOf(mJustAvoidBackDist_s), 0x0);
    const f32 avoid_angle = detail::readField<f32>(detail::ptrOf(mJustAvoidAngle_s), 0x0);
    botw::abi::call<void>(0x0294ffa8u, detail::ptrOf(mActor), 0u, side_dist + avoid_pad,
                          back_dist + avoid_pad, avoid_angle);

    botw::GuestLocal<sead::SafeString> empty_str(sead::SafeString::fromGuestAddr(0x10263a00u));
    if (botw::abi::call<u32>(0x02953430u, detail::ptrOf(mActor), empty_str.ptr(), 0u, 0u) != 0u ||
        botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 81u, empty_str.ptr(), 0u, 0u) !=
            0u) {
        botw::abi::call<void>(0x023dadb4u, this, empty_str.ptr());
    } else if (botw::abi::call<u32>(0x02953484u, detail::ptrOf(mActor), 0u, 0u, 0u) != 0u) {
        botw::abi::call<void>(0x023dae9cu, this);
    }

    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u)
        setFinished();
}

void SiteBossSwordAttackBase::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mKeepDistance_s, "KeepDistance");
    getStaticParam(&mIsIgnoreCancelAttack_s, "IsIgnoreCancelAttack");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SiteBossSwordAttackBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7ccu, 0x1048a7c8u, 0x100a4870u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a4860u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a4850u>>(type);
}

void SiteBossSwordAttackBase::leave_() { botw::abi::tail_call<void>(0x023dae9cu, this); }

bool SiteBossSwordAttackBase::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x023daf04, &SiteBossSwordAttackBase::calc_);
BOTW_EXPORT(0x023dbe98, &SiteBossSwordAttackBase::isFinished);
BOTW_EXPORT(0x023db514, &SiteBossSwordAttackBase::leave_);
BOTW_EXPORT(0x023daaf0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023db518, &SiteBossSwordAttackBase::loadParams_);
BOTW_EXPORT(0x023dbdd4, &SiteBossSwordAttackBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonMove.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

f32 calcInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

void copyVec3Bits(void* dst, const void* src, s32 src_offset) {
    detail::writeField<u32>(dst, 0x0, detail::readField<u32>(src, src_offset));
    detail::writeField<u32>(dst, 0x4, detail::readField<u32>(src, src_offset + 4));
    detail::writeField<u32>(dst, 0x8, detail::readField<u32>(src, src_offset + 8));
}

void normalizeVec3(void* vec, f32 zero_threshold, f32 half, f32 three) {
    const f32 x = detail::readField<f32>(vec, 0x0);
    const f32 y = detail::readField<f32>(vec, 0x4);
    const f32 z = detail::readField<f32>(vec, 0x8);
    const f32 sq_len = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (!(sq_len > zero_threshold))
        return;
    const f32 inv_len = calcInvSqrt(sq_len, half, three);
    detail::writeField<f32>(vec, 0x8, z * inv_len);
    detail::writeField<f32>(vec, 0x0, x * inv_len);
    detail::writeField<f32>(vec, 0x4, y * inv_len);
}

f32 readCoreSpeedScale() {
    void* mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x020077c4u);
    const u32 slot_idx = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const s32 entry_offset = (slot_idx < 3u) ? static_cast<s32>(0xc0u + slot_idx * 4u) : 0xc0;
    void* value_ptr = detail::readPtr(mgr, entry_offset);
    return detail::readField<f32>(value_ptr, 0x0);
}

} // namespace

void GanonMove::loadParams_() {
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mMoveAccel_s, "MoveAccel");
    getStaticParam(&mAvoidMoveSpeed_s, "AvoidMoveSpeed");
    getStaticParam(&mAvoidMoveAccel_s, "AvoidMoveAccel");
    getStaticParam(&mIsUpEqualGravity_s, "IsUpEqualGravity");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mIsChangeable_d, "IsChangeable");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mDstPos_d, "DstPos");
}

bool GanonMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488facu, 0x10488fa8u, 0x1005ffb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005ffa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005ff98u>>(type);
}

bool GanonMove::init_(sead::Heap* heap) {
    (void)heap;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x330);
    if (val_1 == 0) {
        detail::writeField<u16>(this, 0x8e, static_cast<u16>(0xffffffffu));
        detail::writeField<u16>(this, 0x8c, static_cast<u16>(0xffffffffu));
        return true;
    } else {
        botw::GuestCString key_2_cs("Head");
        botw::GuestLocal<sead::SafeString> key_2(key_2_cs.cstr());
        botw::abi::call<void>(0x0398863cu, detail::fieldPtr(this, 0x90), val_1, key_2.ptr());
        return true;
    }
}

void GanonMove::calc_() {
    void* ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!ctrl) {
        setFailed();
        return;
    }

    void* actor = detail::ptrOf(mActor);
    if (detail::readGlobal<u32>(0x10488f34u) == 0u) {
        detail::writeGlobal<u32>(0x10488f34u, 1u);
        detail::writeGlobal<u32>(0x10488f38u, 0x10060008u);
    }
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0xc, botw::global_ptr_at<u8, 0x10488f38u>()) != 0u) {
        const u32 flags = detail::readField<u32>(actor, 0xea4);
        if (((flags >> 18u) & 1u) != 0u) {
            detail::writeField<u32>(actor, 0xea4, flags & 0xfffbffffu);
            const u16 ext_flags = detail::readField<u16>(actor, 0xec8);
            detail::writeField<u16>(actor, 0xec8, static_cast<u16>(ext_flags | 0x100u));
        }
    }

    botw::abi::call<void>(0x02b815f0u, detail::fieldPtr(this, 0x60), detail::ptrOf(mActor));

    botw::GuestLocal<sead::Vector3f> actor_pos;
    {
        void* pos_actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor_pos.ptr(), 0x0, detail::readField<u32>(pos_actor, 0x204));
        detail::writeField<u32>(actor_pos.ptr(), 0x4, detail::readField<u32>(pos_actor, 0x214));
        detail::writeField<u32>(actor_pos.ptr(), 0x8, detail::readField<u32>(pos_actor, 0x224));
    }

    botw::GuestLocal<sead::Vector3f> up_vec;
    botw::abi::call<void>(0x022447fcu, this, up_vec.ptr());

    const f32 zero_threshold = detail::readGlobal<f32>(0x10060018u);
    const f32 half = detail::readGlobal<f32>(0x10060024u);
    const f32 three = detail::readGlobal<f32>(0x10060028u);

    botw::GuestLocal<sead::Vector3f> to_target;
    {
        void* target_ptr = detail::readPtr(this, 0x30);
        copyVec3Bits(to_target.ptr(), target_ptr, 0x0);
        const f32 ax = detail::readField<f32>(actor_pos.ptr(), 0x0);
        const f32 ay = detail::readField<f32>(actor_pos.ptr(), 0x4);
        const f32 az = detail::readField<f32>(actor_pos.ptr(), 0x8);
        detail::writeField<f32>(to_target.ptr(), 0x8,
                                detail::readField<f32>(to_target.ptr(), 0x8) - az);
        detail::writeField<f32>(to_target.ptr(), 0x0,
                                detail::readField<f32>(to_target.ptr(), 0x0) - ax);
        detail::writeField<f32>(to_target.ptr(), 0x4,
                                detail::readField<f32>(to_target.ptr(), 0x4) - ay);
    }

    botw::abi::call<void>(0x037cfcc4u, to_target.ptr(), to_target.ptr(), up_vec.ptr());
    normalizeVec3(to_target.ptr(), zero_threshold, half, three);

    botw::abi::call<void>(0x02b81b78u, detail::fieldPtr(this, 0x60), to_target.ptr(), up_vec.ptr(),
                          1u, detail::readGlobal<f32>(0x10060030u),
                          detail::readGlobal<f32>(0x10060034u),
                          detail::readGlobal<f32>(0x10060038u));

    botw::GuestLocal<sead::Vector3f> moved_pos;
    copyVec3Bits(moved_pos.ptr(), actor_pos.ptr(), 0x0);

    botw::GuestLocal<sead::Vector3f> move_dir;
    {
        void* dst_ptr = detail::readPtr(this, 0x34);
        copyVec3Bits(move_dir.ptr(), dst_ptr, 0x0);
        const f32 ax = detail::readField<f32>(actor_pos.ptr(), 0x0);
        const f32 ay = detail::readField<f32>(actor_pos.ptr(), 0x4);
        const f32 az = detail::readField<f32>(actor_pos.ptr(), 0x8);
        detail::writeField<f32>(move_dir.ptr(), 0x0,
                                detail::readField<f32>(move_dir.ptr(), 0x0) - ax);
        detail::writeField<f32>(move_dir.ptr(), 0x4,
                                detail::readField<f32>(move_dir.ptr(), 0x4) - ay);
        detail::writeField<f32>(move_dir.ptr(), 0x8,
                                detail::readField<f32>(move_dir.ptr(), 0x8) - az);
    }
    normalizeVec3(move_dir.ptr(), zero_threshold, half, three);

    const f32 turn_limit = detail::readGlobal<f32>(0x1006003cu);
    if (detail::readField<u8>(detail::readPtr(this, 0x20), 0x0) == 0u) {
        botw::GuestLocal<sead::Vector3f> prev_vel;
        copyVec3Bits(prev_vel.ptr(), this, 0x48);
        normalizeVec3(prev_vel.ptr(), zero_threshold, half, three);
        botw::abi::call<void>(0x037ce150u, prev_vel.ptr(), move_dir.ptr(), turn_limit);
        detail::writeField<u32>(move_dir.ptr(), 0x0, detail::readField<u32>(prev_vel.ptr(), 0x0));
        detail::writeField<u32>(move_dir.ptr(), 0x8, detail::readField<u32>(prev_vel.ptr(), 0x8));
        detail::writeField<f32>(move_dir.ptr(), 0x4, zero_threshold);
    }

    botw::GuestLocal<sead::Vector3f> target_pos;
    copyVec3Bits(target_pos.ptr(), detail::readPtr(this, 0x30), 0x0);
    const f32 tx = detail::readField<f32>(target_pos.ptr(), 0x0);
    const f32 tz = detail::readField<f32>(target_pos.ptr(), 0x8);
    const f32 dz_target = tz - detail::readField<f32>(actor_pos.ptr(), 0x8);
    const f32 dx_target = tx - detail::readField<f32>(actor_pos.ptr(), 0x0);
    const f32 dist_sq_target = std::fmaf(dx_target, dx_target, dz_target * dz_target);

    void* dst_now = detail::readPtr(this, 0x34);
    const f32 dz_dst = tz - detail::readField<f32>(dst_now, 0x8);
    const f32 dx_dst = tx - detail::readField<f32>(dst_now, 0x0);
    const f32 dist_sq_dst = std::fmaf(dx_dst, dx_dst, dz_dst * dz_dst);

    f32 move_speed = detail::readField<f32>(detail::readPtr(this, 0x10), 0x0);
    f32 move_accel = detail::readField<f32>(detail::readPtr(this, 0x14), 0x0);

    botw::GuestLocal<u8> avoid_flag;
    *avoid_flag.ptr() = 0u;
    const u32 avoid_hit = botw::abi::call<u32>(
        0x0295813cu, avoid_flag.ptr(), detail::ptrOf(mActor), detail::fieldPtr(this, 0x8c),
        detail::readGlobal<f32>(0x10060040u), detail::readGlobal<f32>(0x10060044u));
    const bool is_up_gravity = detail::readField<u8>(detail::readPtr(this, 0x20), 0x0) != 0u;
    if (avoid_hit != 0u) {
        move_speed = detail::readField<f32>(detail::readPtr(this, 0x18), 0x0);
        move_accel = detail::readField<f32>(detail::readPtr(this, 0x1c), 0x0);
    }

    if (!is_up_gravity && !(dist_sq_target > detail::readGlobal<f32>(0x10060048u)) &&
        !(dist_sq_dst > detail::readGlobal<f32>(0x1006004cu))) {
        move_speed = ((move_speed - turn_limit) >= 0.0f) ? turn_limit : move_speed;
    }
    botw::abi::call<void>(0x02034490u, detail::fieldPtr(this, 0x38), move_speed,
                          move_accel * readCoreSpeedScale());

    const f32 dot_xy = (detail::readField<f32>(to_target.ptr(), 0x0) *
                        detail::readField<f32>(move_dir.ptr(), 0x0)) +
                       (detail::readField<f32>(to_target.ptr(), 0x4) *
                        detail::readField<f32>(move_dir.ptr(), 0x4));
    const f32 dot = std::fmaf(detail::readField<f32>(to_target.ptr(), 0x8),
                              detail::readField<f32>(move_dir.ptr(), 0x8), dot_xy);
    f32 step_scale = detail::readGlobal<f32>(0x1005ff94u);
    if (dot > zero_threshold) {
        const bool up_gravity_now = detail::readField<u8>(detail::readPtr(this, 0x20), 0x0) != 0u;
        if (!up_gravity_now && ((botw::abi::call<u32>(0x02488020u) ^ 1u) & 0xffu) != 0u) {
            if (dist_sq_target < detail::readGlobal<f32>(0x10060050u)) {
                detail::writeField<f32>(this, 0x88, zero_threshold);
                step_scale = detail::readGlobal<f32>(0x1006002cu);
            } else {
                botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x88),
                                      detail::readGlobal<f32>(0x1005ff94u));
                if (!(detail::readField<f32>(this, 0x88) < detail::readGlobal<f32>(0x10060054u)) &&
                    dist_sq_target < detail::readGlobal<f32>(0x10060058u)) {
                    detail::writeField<f32>(this, 0x38, zero_threshold);
                }
            }
        }
    }

    f32 cur_speed = detail::readField<f32>(this, 0x38) * readCoreSpeedScale();
    if (detail::readField<u8>(detail::readPtr(this, 0x20), 0x0) != 0u) {
        botw::GuestLocal<sead::Vector3f> actor_vel;
        botw::abi::call<void>(0x0379864cu, detail::ptrOf(mActor), actor_vel.ptr());
        if (detail::readField<f32>(actor_pos.ptr(), 0x4) <
            detail::readField<f32>(actor_vel.ptr(), 0x4) + detail::readGlobal<f32>(0x1006005cu)) {
            cur_speed = cur_speed + cur_speed;
        }
    }

    const f32 move_step = cur_speed * step_scale;
    const f32 step_x = detail::readField<f32>(move_dir.ptr(), 0x0) * move_step;
    const f32 step_y = detail::readField<f32>(move_dir.ptr(), 0x4) * move_step;
    const f32 step_z = detail::readField<f32>(move_dir.ptr(), 0x8) * move_step;
    detail::writeField<f32>(this, 0x50, step_z);
    detail::writeField<f32>(move_dir.ptr(), 0x0, step_x);
    detail::writeField<f32>(move_dir.ptr(), 0x4, step_y);
    detail::writeField<f32>(this, 0x4c, step_y);
    detail::writeField<f32>(this, 0x48, step_x);
    detail::writeField<f32>(move_dir.ptr(), 0x8, step_z);

    detail::writeField<f32>(moved_pos.ptr(), 0x0,
                            detail::readField<f32>(moved_pos.ptr(), 0x0) + step_x);
    detail::writeField<f32>(moved_pos.ptr(), 0x4,
                            detail::readField<f32>(moved_pos.ptr(), 0x4) + step_y);
    detail::writeField<f32>(moved_pos.ptr(), 0x8,
                            detail::readField<f32>(moved_pos.ptr(), 0x8) + step_z);

    botw::abi::call<void>(0x037cfcc4u, move_dir.ptr(), move_dir.ptr(), up_vec.ptr());
    normalizeVec3(move_dir.ptr(), zero_threshold, half, three);

    botw::GuestLocal<sead::Vector3f> front_vec;
    {
        void* front_actor = detail::ptrOf(mActor);
        detail::writeField<u32>(front_vec.ptr(), 0x0, detail::readField<u32>(front_actor, 0x200));
        detail::writeField<u32>(front_vec.ptr(), 0x4, detail::readField<u32>(front_actor, 0x210));
        detail::writeField<u32>(front_vec.ptr(), 0x8, detail::readField<u32>(front_actor, 0x220));
    }
    normalizeVec3(up_vec.ptr(), zero_threshold, half, three);
    botw::abi::call<void>(0x037cfcc4u, front_vec.ptr(), front_vec.ptr(), up_vec.ptr());
    normalizeVec3(front_vec.ptr(), zero_threshold, half, three);

    botw::GuestLocal<sead::Vector3f> turn_axis;
    botw::GuestLocal<be<f32>> turn_angle;
    botw::abi::call<void>(0x037cd9b8u, turn_axis.ptr(), turn_angle.ptr(), front_vec.ptr(),
                          move_dir.ptr(), botw::global_ptr_at<u8, 0x10549de8u>());

    const f32 anim_turn =
        (detail::readField<f32>(turn_angle.ptr(), 0x0) * detail::readGlobal<f32>(0x10060060u)) *
        detail::readField<f32>(turn_axis.ptr(), 0x4);
    botw::abi::call<void>(0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394), 9u, 0u,
                          anim_turn);

    const u32 rot_has_nan = botw::abi::call<u32>(0x02245f70u, detail::fieldPtr(this, 0x60));
    const f32 mpx = detail::readField<f32>(moved_pos.ptr(), 0x0);
    const f32 mpy = detail::readField<f32>(moved_pos.ptr(), 0x4);
    const f32 mpz = detail::readField<f32>(moved_pos.ptr(), 0x8);
    if ((rot_has_nan & 0xffu) == 0u && mpx == mpx && mpy == mpy && mpz == mpz) {
        botw::GuestLocal<std::array<be<u32>, 12>> out_mtx;
        detail::writeField<u32>(out_mtx.ptr(), 0x00, detail::readField<u32>(this, 0x60));
        detail::writeField<u32>(out_mtx.ptr(), 0x04, detail::readField<u32>(this, 0x64));
        detail::writeField<u32>(out_mtx.ptr(), 0x08, detail::readField<u32>(this, 0x68));
        detail::writeField<u32>(out_mtx.ptr(), 0x0c, detail::readField<u32>(moved_pos.ptr(), 0x0));
        detail::writeField<u32>(out_mtx.ptr(), 0x10, detail::readField<u32>(this, 0x6c));
        detail::writeField<u32>(out_mtx.ptr(), 0x14, detail::readField<u32>(this, 0x70));
        detail::writeField<u32>(out_mtx.ptr(), 0x18, detail::readField<u32>(this, 0x74));
        detail::writeField<u32>(out_mtx.ptr(), 0x1c, detail::readField<u32>(moved_pos.ptr(), 0x4));
        detail::writeField<u32>(out_mtx.ptr(), 0x20, detail::readField<u32>(this, 0x78));
        detail::writeField<u32>(out_mtx.ptr(), 0x24, detail::readField<u32>(this, 0x7c));
        detail::writeField<u32>(out_mtx.ptr(), 0x28, detail::readField<u32>(this, 0x80));
        detail::writeField<u32>(out_mtx.ptr(), 0x2c, detail::readField<u32>(moved_pos.ptr(), 0x8));
        botw::abi::call<void>(0x0344b07cu, ctrl, out_mtx.ptr());
    } else {
        void* fallback_actor = detail::ptrOf(mActor);
        void* actor_mtx = detail::fieldPtr(fallback_actor, 0x1f8);
        if ((botw::abi::call<u32>(0x0203d564u, actor_mtx) & 0xffu) == 0u) {
            botw::abi::call<void>(0x0344b07cu, ctrl, actor_mtx);
        }
    }

    if (detail::readField<u8>(detail::readPtr(this, 0x20), 0x0) != 0u) {
        botw::GuestLocal<sead::Vector3f> vel_after;
        botw::abi::call<void>(0x0379864cu, detail::ptrOf(mActor), vel_after.ptr());
        botw::GuestLocal<sead::Vector3f> blended_pos;
        botw::abi::call<void>(0x02476924u, blended_pos.ptr(), moved_pos.ptr(), vel_after.ptr(),
                              detail::readGlobal<f32>(0x1006005cu));
        const f32 blend_rate = turn_limit * readCoreSpeedScale();
        botw::abi::call<void>(0x020077e4u, detail::fieldPtr(this, 0x54), blended_pos.ptr(),
                              blend_rate);
        normalizeVec3(detail::fieldPtr(this, 0x54), zero_threshold, half, three);
        botw::abi::call<void>(0x0344a2d0u, ctrl, detail::fieldPtr(this, 0x54));

        const f32 out_scale = detail::readGlobal<f32>(0x10060064u);
        botw::GuestLocal<sead::Vector3f> scaled_dir;
        detail::writeField<f32>(scaled_dir.ptr(), 0x0,
                                detail::readField<f32>(this, 0x54) * out_scale);
        detail::writeField<f32>(scaled_dir.ptr(), 0x4,
                                detail::readField<f32>(this, 0x58) * out_scale);
        detail::writeField<f32>(scaled_dir.ptr(), 0x8,
                                detail::readField<f32>(this, 0x5c) * out_scale);
        botw::abi::call<void>(0x0344a2fcu, ctrl, scaled_dir.ptr());
    }
}

void GanonMove::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344ae90u, res_1, detail::globalPtr(0x10549dd0u));
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x02244484, &GanonMove::init_);
BOTW_EXPORT(0x0224491c, &GanonMove::calc_);
BOTW_EXPORT(0x0224538c, &GanonMove::leave_);
BOTW_EXPORT(0x022453e8, &GanonMove::loadParams_);

BOTW_EXPORT(0x02245eb4, &GanonMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

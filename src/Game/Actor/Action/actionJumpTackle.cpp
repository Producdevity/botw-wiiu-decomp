// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionJumpTackle.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

f32 invSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

} // namespace

void JumpTackle::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mMinSpeed_s, "MinSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpHeightMaxOffset_s, "JumpHeightMaxOffset");
    getStaticParam(&mIsFinishedAtPreLandFrame_s, "IsFinishedAtPreLandFrame");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool JumpTackle::init_(sead::Heap* heap) { return true; }

bool JumpTackle::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489024u, 0x10489028u, 0x10074374u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007433cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007432cu>>(type);
}

void JumpTackle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* model = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (model == nullptr)
        return;

    botw::abi::call<void>(0x037946f0u, this, botw::global_ptr_at<const char, 0x100743a4u>(), 0u, 0u,
                          0u, detail::readGlobal<f32>(0x10074384u));

    const sead::Vector3f* target_pos = detail::ptrOf(mTargetPos_d);
    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> pos{};
    detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));

    const f32 half = detail::readGlobal<f32>(0x10074388u);
    f32 jump_height = static_cast<f32>(*detail::ptrOf(mJumpHeight_s));
    const f32 dy = static_cast<f32>(target_pos->y) - static_cast<f32>(pos->y);
    const f32 half_height = jump_height * half;
    if (dy > half_height) {
        f32 extra = dy - half_height;
        const f32 max_offset = static_cast<f32>(*detail::ptrOf(mJumpHeightMaxOffset_s));
        if (extra > max_offset)
            extra = max_offset;
        jump_height += extra;
    }

    botw::GuestLocal<sead::Vector3f> dir{};
    dir->x = static_cast<f32>(target_pos->x) - static_cast<f32>(pos->x);
    dir->y = static_cast<f32>(target_pos->y) - static_cast<f32>(pos->y);
    dir->z = static_cast<f32>(target_pos->z) - static_cast<f32>(pos->z);

    botw::GuestLocal<sead::Vector3f> up{};
    const f32 up_x = -detail::readField<f32>(model, 0x40);
    const f32 up_y = -detail::readField<f32>(model, 0x44);
    const f32 up_z = -detail::readField<f32>(model, 0x48);
    up->x = up_x;
    up->y = up_y;
    up->z = up_z;

    const f32 zero_f = detail::readGlobal<f32>(0x1007438cu);
    f32 up_len = std::fmaf(up_z, up_z, std::fmaf(up_x, up_x, up_y * up_y));
    if (up_len > zero_f) {
        const f32 three = detail::readGlobal<f32>(0x10074390u);
        const f32 inv_len = invSqrt(up_len, half, three);
        up->x = up_x * inv_len;
        up->y = up_y * inv_len;
        up->z = up_z * inv_len;
        up_len *= inv_len;
    }
    if (up_len < detail::readGlobal<f32>(0x10074394u)) {
        up->x = detail::readGlobal<f32>(0x10549de8u);
        up->y = detail::readGlobal<f32>(0x10549decu);
        up->z = detail::readGlobal<f32>(0x10549df0u);
    }

    botw::GuestLocal<sead::Vector3f> up_copy{};
    detail::writeField<u32>(up_copy.ptr(), 0x0, detail::readField<u32>(up.ptr(), 0x0));
    detail::writeField<u32>(up_copy.ptr(), 0x4, detail::readField<u32>(up.ptr(), 0x4));
    detail::writeField<u32>(up_copy.ptr(), 0x8, detail::readField<u32>(up.ptr(), 0x8));
    botw::abi::call<void>(0x037cfcc4u, dir.ptr(), dir.ptr(), up_copy.ptr());

    const f32 dir_x = static_cast<f32>(dir->x);
    const f32 dir_y = static_cast<f32>(dir->y);
    const f32 dir_z = static_cast<f32>(dir->z);
    f32 dir_len = std::fmaf(dir_z, dir_z, std::fmaf(dir_x, dir_x, dir_y * dir_y));
    if (dir_len > zero_f) {
        const f32 three = detail::readGlobal<f32>(0x10074390u);
        const f32 inv_len = invSqrt(dir_len, half, three);
        dir->x = dir_x * inv_len;
        dir->y = dir_y * inv_len;
        dir->z = dir_z * inv_len;
        dir_len *= inv_len;
    }

    const f32 min_dir_len = detail::readGlobal<f32>(0x10074398u);
    if (dir_len < min_dir_len) {
        const f32 min_speed = static_cast<f32>(*detail::ptrOf(mMinSpeed_s));
        detail::writeField<f32>(this, 0x40, min_speed);
        detail::writeField<f32>(this, 0x44, min_speed);
    } else {
        botw::GuestLocal<be<f32>> out_time(zero_f);
        botw::GuestLocal<sead::Vector3f> gravity{};
        botw::GuestLocal<be<f32>> out_speed(zero_f);
        botw::abi::call<void>(0x02b6659cu, gravity.ptr(), detail::ptrOf(mActor));

        const f32 grav_scale = detail::readGlobal<f32>(0x1007439cu);
        botw::GuestLocal<sead::Vector3f> scaled_gravity{};
        scaled_gravity->x = static_cast<f32>(gravity->x) * grav_scale;
        scaled_gravity->y = static_cast<f32>(gravity->y) * grav_scale;
        scaled_gravity->z = static_cast<f32>(gravity->z) * grav_scale;

        if (botw::abi::call<u32>(0x02b651a4u, out_speed.ptr(), out_time.ptr(), pos.ptr(),
                                 detail::ptrOf(mTargetPos_d), scaled_gravity.ptr(),
                                 jump_height) != 0u) {
            const u32 speed_bits = detail::readField<u32>(out_speed.ptr(), 0x0);
            detail::writeField<u32>(this, 0x44, speed_bits);
            detail::writeField<u32>(this, 0x40, speed_bits);
            botw::abi::call<void>(0x037941c0u, detail::fieldPtr(this, 0x40),
                                  detail::ptrOf(mMinSpeed_s), detail::ptrOf(mMaxSpeed_s));
        } else {
            const f32 max_speed = static_cast<f32>(*detail::ptrOf(mMaxSpeed_s));
            detail::writeField<f32>(this, 0x40, max_speed);
            detail::writeField<f32>(this, 0x44, max_speed);
        }
    }

    botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x40));
    botw::abi::call<void>(0x0344a2b8u, model, min_dir_len);
    botw::abi::call<void>(0x03448b44u, model,
                          detail::readField<f32>(this, 0x40) *
                              detail::readGlobal<f32>(0x100743a0u));

    actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> front{};
    detail::writeField<u32>(front.ptr(), 0x0, detail::readField<u32>(actor, 0x200));
    detail::writeField<u32>(front.ptr(), 0x4, detail::readField<u32>(actor, 0x210));
    detail::writeField<u32>(front.ptr(), 0x8, detail::readField<u32>(actor, 0x220));
    botw::abi::call<void>(0x02b63230u, model, front.ptr());

    botw::abi::call<void>(0x0344e840u, model, jump_height);
    botw::abi::call<void>(0x0344a3e8u, model, 1u);
    detail::writeField<u8>(this, 0x58, 0u);
    detail::vcallAt<void>(this, 0x0c, 0x104);
    botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 4u, detail::fieldPtr(this, 0x28));
}

void JumpTackle::leave_() {
    detail::vcallAt<void>(this, 0xc, 0x10c);
    botw::abi::call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x28));
}

bool JumpTackle::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u8 val_2 = detail::readField<u8>(this, 0x58);
    if (val_2 == 0) {
        u8 val_3 = detail::readField<u8>(detail::ptrOf(mIsFinishedAtPreLandFrame_s), 0x0);
        if (val_3 == 0) {
            return ((0u & 0xffu)) != 0;
        } else {
            u32 res_4 = botw::abi::call<u32>(0x029586f0u, detail::ptrOf(mActor));
            if (res_4 != 0) {
                return ((1u & 0xffu)) != 0;
            }
            return ((0u & 0xffu)) != 0;
        }
    } else {
        u32 res_5 = detail::vcallAt<u32>(this, 0xc, 0x114);
        if (res_5 != 0) {
            return ((1u & 0xffu)) != 0;
        }
        u8 val_6 = detail::readField<u8>(detail::ptrOf(mIsFinishedAtPreLandFrame_s), 0x0);
        if (val_6 == 0) {
            return ((0u & 0xffu)) != 0;
        } else {
            u32 res_7 = botw::abi::call<u32>(0x029586f0u, detail::ptrOf(mActor));
            if (res_7 != 0) {
                return ((1u & 0xffu)) != 0;
            }
            return ((0u & 0xffu)) != 0;
        }
    }
}

BOTW_EXPORT(0x022bf120, &JumpTackle::enter_);
BOTW_EXPORT(0x022bf694, &JumpTackle::leave_);
BOTW_EXPORT(0x022bf8dc, &JumpTackle::isFinished);
BOTW_EXPORT(0x022bf6d8, &JumpTackle::loadParams_);

BOTW_EXPORT(0x022bf118, &JumpTackle::init_);
BOTW_EXPORT(0x022bfe18, &JumpTackle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerZoraJump.h"

#include <array>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

u32 atan2Idx(f32 x, f32 z) {
    const f32 zero = detail::readGlobal<f32>(0x101ddc48u);
    if (z == zero && x == zero) {
        return 0u;
    }
    if (z < zero) {
        if (x < zero) {
            if (z > x) {
                return 0xc0000000u - botw::abi::call<u32>(0x030ab9a0u, z / x);
            }
            return botw::abi::call<u32>(0x030ab9a0u, x / z) + 0x80000000u;
        }
        if (-z < x) {
            return botw::abi::call<u32>(0x030ab9a0u, -(z / x)) + 0x40000000u;
        }
        return 0x80000000u - botw::abi::call<u32>(0x030ab9a0u, -(x / z));
    }
    if (x < zero) {
        if (z < -x) {
            return botw::abi::call<u32>(0x030ab9a0u, -(z / x)) + 0xc0000000u;
        }
        return 0u - botw::abi::call<u32>(0x030ab9a0u, -(x / z));
    }
    if (z < x) {
        return 0x40000000u - botw::abi::call<u32>(0x030ab9a0u, z / x);
    }
    return botw::abi::call<u32>(0x030ab9a0u, x / z);
}

} // namespace

bool PlayerZoraJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900d8u, 0x1049117cu, 0x101ddc2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ddc1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ddc0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ddbfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ddbecu>>(type);
}

void PlayerZoraJump::loadParams_() {
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void PlayerZoraJump::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 2u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x844, detail::readField<u32>(actor, 0x844) | 0x01000000u);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101ddc4cu), 1u,
                          detail::readGlobal<f32>(0x101ddc3cu));
    void* const phys_obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (phys_obj == nullptr) {
        return;
    }

    const f32 jump_height = static_cast<f32>(*mJumpHeight_s);
    botw::GuestLocal<sead::Vector3f> adjusted_target;
    std::memcpy(&adjusted_target->x, &mTargetPos_d->x, sizeof(u32));
    adjusted_target->y = static_cast<f32>(mTargetPos_d->y) + static_cast<f32>(*mJumpHeight_s);
    std::memcpy(&adjusted_target->z, &mTargetPos_d->z, sizeof(u32));

    botw::GuestLocal<std::array<be<u32>, 3>> base_vec;
    (*base_vec)[0] = detail::readGlobal<u32>(0x10549dd0u);
    (*base_vec)[1] = detail::readGlobal<u32>(0x10549dd4u);
    (*base_vec)[2] = detail::readGlobal<u32>(0x10549dd8u);
    botw::abi::call<void>(0x0344c0d4u, phys_obj, base_vec.ptr(), jump_height);

    botw::GuestLocal<sead::Vector3f> dir;
    botw::abi::call<void>(0x02b6659cu, dir.ptr(), detail::ptrOf(mActor));
    const f32 dir_scale = detail::readGlobal<f32>(0x101ddc40u);
    botw::GuestLocal<sead::Vector3f> scaled_dir;
    scaled_dir->x = static_cast<f32>(dir->x) * dir_scale;
    scaled_dir->y = static_cast<f32>(dir->y) * dir_scale;
    scaled_dir->z = static_cast<f32>(dir->z) * dir_scale;

    const f32 base_y = detail::readGlobal<f32>(0x10549dd4u);
    const f32 time_arg = base_y / detail::readGlobal<f32>(0x101ddc44u);
    botw::GuestLocal<be<f32>> out_speed;
    botw::GuestLocal<be<f32>> out_time;
    botw::abi::call<void>(0x02b653d4u, out_speed.ptr(), out_time.ptr(),
                          detail::fieldPtr(detail::ptrOf(mActor), 0x1238), adjusted_target.ptr(),
                          scaled_dir.ptr(), time_arg);

    const f32 max_speed = static_cast<f32>(*mJumpSpeedF_s);
    if (static_cast<f32>(*out_speed) > max_speed) {
        *out_speed = max_speed;
    }
    actor = detail::ptrOf(mActor);
    const u32 speed_bits = detail::readField<u32>(out_speed.ptr(), 0);
    detail::writeField<u32>(actor, 0x1ae4, speed_bits);
    detail::writeField<u32>(actor, 0x1ae8, speed_bits);

    actor = detail::ptrOf(mActor);
    const f32 dx = static_cast<f32>(adjusted_target->x) - detail::readField<f32>(actor, 0x1238);
    const f32 dz = static_cast<f32>(adjusted_target->z) - detail::readField<f32>(actor, 0x1240);
    const u32 angle = atan2Idx(dx, dz);
    detail::writeField<u32>(actor, 0x1694, angle);

    actor = detail::ptrOf(mActor);
    botw::abi::call<void>(0x02d66930u, actor, detail::fieldPtr(actor, 0x1694));
    botw::abi::call<void>(0x0344a3e8u, phys_obj, 1u);
    botw::abi::call<void>(0x0344e840u, phys_obj, jump_height);
}

void PlayerZoraJump::calc_() {
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mActor), 0x260);
    if (fval_1 > 0.00999999978f) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02cfb8b4, &PlayerZoraJump::enter_);
BOTW_EXPORT(0x02cfbd24, &PlayerZoraJump::calc_);
BOTW_EXPORT(0x02cfbd74, &PlayerZoraJump::loadParams_);
BOTW_EXPORT(0x02cfc3b0, &PlayerZoraJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cfc4f0, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

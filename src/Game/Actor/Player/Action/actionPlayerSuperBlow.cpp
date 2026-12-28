// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSuperBlow.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

u32 lookupSuperBlowAtan(f32 ratio) { return botw::abi::call<u32>(0x030ab9a0u, ratio); }

u32 computeSuperBlowYaw(f32 dx, f32 dz, f32 zero_f) {
    if (dz == zero_f && dx == zero_f)
        return 0u;
    if (!(dz < zero_f)) {
        if (!(dx < zero_f)) {
            if (!(dz < dx))
                return lookupSuperBlowAtan(dx / dz);
            return 0x40000000u - lookupSuperBlowAtan(dz / dx);
        }
        if (!(dz < -dx))
            return static_cast<u32>(-static_cast<s32>(lookupSuperBlowAtan(-(dx / dz))));
        return 0xc0000000u + lookupSuperBlowAtan(-(dz / dx));
    }
    if (!(dx < zero_f)) {
        if (!(-dz < dx))
            return 0x80000000u - lookupSuperBlowAtan(-(dx / dz));
        return 0x40000000u + lookupSuperBlowAtan(-(dz / dx));
    }
    if (!(dz > dx))
        return 0x80000000u + lookupSuperBlowAtan(dx / dz);
    return 0xc0000000u - lookupSuperBlowAtan(dz / dx);
}

} // namespace

bool PlayerSuperBlow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490058u, 0x104910f4u, 0x101d9da8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d9d98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d9d88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d9d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d9d68u>>(type);
}

void PlayerSuperBlow::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x80000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 2u);

    const u32 param_f32_bits = detail::readGlobal<u32>(0x101d9db8u);
    const f32 param_f32 = detail::readGlobal<f32>(0x101d9db8u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x854, detail::readField<u32>(actor, 0x854) | 0x2000u);

    const u32 no_ragdoll_bits = detail::readField<u32>(detail::ptrOf(mNoRagdollTime_s), 0x0);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x1300, no_ragdoll_bits);
    detail::writeField<u32>(actor, 0x1304, param_f32_bits);
    detail::writeField<u32>(actor, 0x12fc, no_ragdoll_bits);

    const u32 init_speed_bits_a = detail::readField<u32>(detail::ptrOf(mInitSpeed_s), 0x0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x1af0, init_speed_bits_a);
    const u32 init_speed_bits_b = detail::readField<u32>(detail::ptrOf(mInitSpeed_s), 0x0);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x1ae4, init_speed_bits_b);
    detail::writeField<u32>(actor, 0x1ae8, init_speed_bits_b);

    if (void* model = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x0344a3e8u, model, 1u);
        botw::abi::call<void>(0x0344e840u, model, static_cast<f32>(*detail::ptrOf(mJumpHeight_s)));
    }

    void* blow_obj = botw::abi::call<void*>(0x02b62bc8u, detail::ptrOf(mActor));
    const f32 zero_f = detail::readGlobal<f32>(0x101d9dbcu);
    botw::GuestLocal<sead::Vector3f> blow_dir{};
    blow_dir->x = zero_f;
    blow_dir->y = zero_f;
    blow_dir->z = zero_f;
    if (blow_obj != nullptr) {
        detail::vcallAt<void>(blow_obj, 0x1c, 0xf4, blow_dir.ptr());
    }

    const f32 dz = static_cast<f32>(blow_dir->z);
    const f32 dx = static_cast<f32>(blow_dir->x);
    const u32 yaw = computeSuperBlowYaw(dx, dz, zero_f);

    botw::GuestLocal<be<u32>> cur_yaw{};
    botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), cur_yaw.ptr());
    const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
    const u32 masked_diff = (yaw - static_cast<u32>(*cur_yaw)) & mask;

    botw::GuestLocal<be<u32>> angle_arg(masked_diff);
    botw::GuestLocal<be<u32>> flag_arg(mask & 0x20000000u);
    const u8 turn_res =
        botw::abi::call<u8>(0x02d69d4cu, detail::ptrOf(mActor), angle_arg.ptr(), flag_arg.ptr());
    detail::writeField<u8>(detail::ptrOf(mActor), 0x90c, turn_res);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x1694, yaw);

    void* as_list = detail::readPtr(detail::ptrOf(mActor), 0x394);
    botw::GuestLocal<be<u32>> diff_arg((yaw - static_cast<u32>(*cur_yaw)) & mask);
    const s32 abs_diff = botw::abi::call<s32>(0x037cd5acu, diff_arg.ptr());
    const f32 angle_deg = static_cast<f32>(abs_diff) * detail::readGlobal<f32>(0x1058039cu);
    botw::abi::call<void>(0x03713060u, as_list, 9u, 0u, angle_deg);

    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                          botw::global_ptr_at<const char, 0x101d9dc8u>(), 1u, param_f32);
    botw::GuestLocal<be<u32>> one(1u);
    botw::abi::call<void>(0x02daa580u, detail::readGlobalPtr(0x10463fe8u), one.ptr(), 1u);
}

void PlayerSuperBlow::loadParams_() {
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mDecSpeed_s, "DecSpeed");
    getStaticParam(&mNoRagdollTime_s, "NoRagdollTime");
}

BOTW_EXPORT(0x02cdf72c, &PlayerSuperBlow::enter_);
BOTW_EXPORT(0x02cdfc00, &PlayerSuperBlow::loadParams_);
BOTW_EXPORT(0x02cdff78, &PlayerSuperBlow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce00b8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

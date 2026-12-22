// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFloatDrownDeath.h"

#include "Game/Actor/Action/actionCommon.h"
#include "math/seadVector.h"

namespace uking::action {

void FloatDrownDeath::loadParams_() {
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatSpeed_s, "FloatSpeed");
    getStaticParam(&mASName_s, "ASName");
}

bool FloatDrownDeath::init_(sead::Heap* heap) { return true; }

bool FloatDrownDeath::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488654u, 0x10488658u, 0x10046d48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10046d38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10046d28u>>(type);
}

void FloatDrownDeath::calc_() {
    void* actor = detail::ptrOf(mActor);
    if (void* phys = botw::abi::call<void*>(0x037966a8u, actor); phys != nullptr) {
        botw::GuestLocal<sead::Vector3f> vel;
        botw::abi::call<void>(0x0344a890u, phys, vel.ptr());

        void* world_mgr = detail::readGlobalPtr(0x1047c258u);
        const u32 core_x = botw::abi::call<u32>(0x020077c4u);
        const u32 slot_x = detail::readGlobal<u32>(0x1054aba0u + core_x * 4u);
        const s32 off_x = 0xc0 + (slot_x < 3u ? static_cast<s32>(slot_x * 4u) : 0);
        const f32 dt_x = detail::readField<f32>(detail::readPtr(world_mgr, off_x), 0);

        const f32 damp_base = detail::readGlobal<f32>(0x10046d5cu);
        const f32 decay_x = botw::abi::call<f32>(0x0202356cu, damp_base, dt_x);
        vel->x = static_cast<f32>(vel->x) * decay_x;

        const f32 y_scale = detail::readGlobal<f32>(0x10046d60u);
        botw::GuestLocal<be<f32>> vel_y_norm(static_cast<f32>(vel->y) / y_scale);

        actor = detail::ptrOf(mActor);
        const f32 float_depth = static_cast<f32>(*detail::ptrOf(mFloatDepth_s));
        const f32 float_speed = static_cast<f32>(*detail::ptrOf(mFloatSpeed_s));
        const f32 k1 = detail::readGlobal<f32>(0x10046d64u);
        const f32 k2 = detail::readGlobal<f32>(0x10046d68u);

        if (detail::readField<u8>(actor, 0x437) == 0u) {
            botw::abi::call<void>(0x029564b0u, vel_y_norm.ptr(), static_cast<f32>(*vel_y_norm), k1,
                                  float_depth, k1, k2, y_scale, float_speed);
        } else {
            const f32 target_y =
                detail::readField<f32>(actor, 0x474) - detail::readField<f32>(actor, 0x214);
            botw::abi::call<void>(0x029564b0u, vel_y_norm.ptr(), static_cast<f32>(*vel_y_norm),
                                  target_y, float_depth, k1, k2, y_scale, float_speed);
        }
        vel->y = static_cast<f32>(*vel_y_norm) * y_scale;

        world_mgr = detail::readGlobalPtr(0x1047c258u);
        const u32 core_z = botw::abi::call<u32>(0x020077c4u);
        const u32 slot_z = detail::readGlobal<u32>(0x1054aba0u + core_z * 4u);
        const s32 off_z = 0xc0 + (slot_z < 3u ? static_cast<s32>(slot_z * 4u) : 0);
        const f32 dt_z = detail::readField<f32>(detail::readPtr(world_mgr, off_z), 0);

        const f32 decay_z = botw::abi::call<f32>(0x0202356cu, damp_base, dt_z);
        vel->z = static_cast<f32>(vel->z) * decay_z;

        botw::abi::call<void>(0x0344ae90u, phys, vel.ptr());
        botw::abi::call<void>(0x02b744a0u, phys, detail::readGlobal<f32>(0x10046d6cu));
    }

    if (botw::abi::call<s32>(0x03794838u, this, 0, 0) != 0)
        detail::setFinished(this);
}

void FloatDrownDeath::leave_() {
    u32 res_1 =
        botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x20), detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x20), res_1);
}

BOTW_EXPORT(0x021d4384, &FloatDrownDeath::calc_);
BOTW_EXPORT(0x021d4574, &FloatDrownDeath::leave_);
BOTW_EXPORT(0x021d45b4, &FloatDrownDeath::loadParams_);

BOTW_EXPORT(0x021d42d8, &FloatDrownDeath::init_);
BOTW_EXPORT(0x021d473c, &FloatDrownDeath::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

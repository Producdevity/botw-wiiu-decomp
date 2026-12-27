// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLaunch.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

u32 lookupLaunchAtanIdx(f32 ratio) { return botw::abi::call<u32>(0x030ab9a0u, ratio); }

u32 computeLaunchYaw(f32 dx, f32 dz, f32 zero) {
    if (dz == zero && dx == zero)
        return 0u;
    if (!(dz < zero)) {
        if (!(dx < zero)) {
            if (!(dz < dx))
                return lookupLaunchAtanIdx(dx / dz);
            return 0x40000000u - lookupLaunchAtanIdx(dz / dx);
        }
        if (!(dz < -dx))
            return static_cast<u32>(-static_cast<s32>(lookupLaunchAtanIdx(-(dx / dz))));
        return 0xc0000000u + lookupLaunchAtanIdx(-(dz / dx));
    }
    if (!(dx < zero)) {
        if (!(-dz < dx))
            return 0x80000000u - lookupLaunchAtanIdx(-(dx / dz));
        return 0x40000000u + lookupLaunchAtanIdx(-(dz / dx));
    }
    if (!(dz > dx))
        return 0x80000000u + lookupLaunchAtanIdx(dx / dz);
    return 0xc0000000u - lookupLaunchAtanIdx(dz / dx);
}

} // namespace

void PlayerLaunch::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 2u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x02000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 8u);

    if (botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor)) == 0u) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x100u);
        if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c) != 0u) {
            botw::abi::call<void>(0x0330556cu, detail::fieldPtr(detail::ptrOf(mActor), 0x1f74));
            if (void* comp = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
                comp != nullptr) {
                const f32 scale = detail::readGlobal<f32>(0x101d3cccu);
                botw::GuestLocal<sead::Vector3f> vel{};
                vel->x = detail::readField<f32>(detail::ptrOf(mActor), 0x25c) * scale;
                vel->y = detail::readField<f32>(detail::ptrOf(mActor), 0x260) * scale;
                vel->z = detail::readField<f32>(detail::ptrOf(mActor), 0x264) * scale;
                botw::abi::call<void>(0x0344ae90u, comp, vel.ptr());
            }
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x850, detail::readField<u32>(actor, 0x850) | 8u);
            botw::abi::call<void>(0x03713120u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x42u,
                                  0x1bu, 0u, 0u);
        }
        return;
    }

    botw::abi::call<void>(0x02da33b0u, detail::ptrOf(mActor));
    detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x724, 0u);

    const u32 init_speed_bits = detail::readField<u32>(detail::ptrOf(mInitSpeed_s), 0);
    const u32 no_ragdoll_bits = detail::readField<u32>(detail::ptrOf(mNoRagdollTime_s), 0);
    const f32 jump_height = static_cast<f32>(*mJumpHeight_s);
    const f32 blend_f = detail::readGlobal<f32>(0x101d3cc4u);
    const u32 blend_bits = detail::readGlobal<u32>(0x101d3cc4u);

    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x1300, no_ragdoll_bits);
    detail::writeField<u32>(actor, 0x1304, blend_bits);
    detail::writeField<u32>(actor, 0x12fc, no_ragdoll_bits);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x1ae4, init_speed_bits);
    detail::writeField<u32>(actor, 0x1ae8, init_speed_bits);

    if (void* comp = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); comp != nullptr) {
        botw::abi::call<void>(0x0344a3e8u, comp, 1u);
        botw::abi::call<void>(0x0344e840u, comp, jump_height);
    }

    detail::writeField<u32>(detail::ptrOf(mActor), 0x12b8,
                            detail::readField<u32>(detail::ptrOf(mAddLinearImpulse_s), 0));
    detail::writeField<u32>(detail::ptrOf(mActor), 0x12bc,
                            detail::readField<u32>(detail::ptrOf(mAddRollImpulse_s), 0));

    actor = detail::ptrOf(mActor);
    const sead::Vector3f* base_pos = detail::ptrOf(mBasePos_d);
    const f32 dx = detail::readField<f32>(actor, 0x1238) - static_cast<f32>(base_pos->x);
    const f32 dz = detail::readField<f32>(actor, 0x1240) - static_cast<f32>(base_pos->z);
    const f32 zero = detail::readGlobal<f32>(0x101d3cc8u);
    detail::writeField<u32>(actor, 0x1694, computeLaunchYaw(dx, dz, zero));

    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d3cd0u), 1u,
                          blend_f);
    botw::GuestLocal<be<u32>> one(1u);
    botw::abi::call<void>(0x02daa580u, detail::readGlobalPtr(0x10463fe8u), one.ptr(), 1u);

    actor = detail::ptrOf(mActor);
    const u32 dmg = static_cast<u32>(*mDamage_s);
    detail::writeField<u32>(actor, 0x854, detail::readField<u32>(actor, 0x854) | 0x4000u);
    detail::writeField<u32>(actor, 0xa18, dmg);
}

bool PlayerLaunch::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffa8u, 0x10491048u, 0x101d3ac8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d3ab8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d3aa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d3a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d3a88u>>(type);
}

void PlayerLaunch::loadParams_() {
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mAddLinearImpulse_s, "AddLinearImpulse");
    getStaticParam(&mAddRollImpulse_s, "AddRollImpulse");
    getStaticParam(&mNoRagdollTime_s, "NoRagdollTime");
    getStaticParam(&mDamage_s, "Damage");
    getDynamicParam(&mBasePos_d, "BasePos");
}

BOTW_EXPORT(0x02cad904, &PlayerLaunch::enter_);
BOTW_EXPORT(0x02cadfd8, &PlayerLaunch::loadParams_);
BOTW_EXPORT(0x02caee18, &PlayerLaunch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02caef58, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

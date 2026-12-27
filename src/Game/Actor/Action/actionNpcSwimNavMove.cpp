// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNpcSwimNavMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include <bit>
#include <cmath>

namespace uking::action {

bool NpcSwimNavMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489e24u, 0x10489e20u, 0x100863b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881d4u, 0x104881d0u, 0x100863a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10086388u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10086378u>>(type);
}

void NpcSwimNavMove::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::writeField<u32>(this, 0xac, detail::readGlobal<u32>(0x100863f0u));
    mFlags.set(ksys::act::ai::ActionBase::Flag_Changeable);

    void* actor = detail::ptrOf(mActor);
    void* comp = botw::abi::call<void*>(0x037966a8u, actor);
    if (comp == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x02b6157cu, detail::fieldPtr(this, 0xb8), comp);
    if (detail::readField<f32>(comp, 0x1cc) > static_cast<f32>(*detail::ptrOf(mInWaterDepth_s))) {
        detail::writeField<u8>(this, 0xb4, 1u);
        botw::abi::call<void>(0x02b16ef0u, comp);
    } else {
        detail::writeField<u8>(this, 0xb4, 0u);
        botw::abi::call<void>(0x02b16f24u, comp);
    }

    if (detail::readGlobal<u32>(0x104868f4u) == 0u) {
        detail::writeGlobal<u32>(0x104868f4u, 1u);
        detail::writeGlobal<u32>(0x104868f8u, 0x100863d8u);
    }
    void* npc_actor = nullptr;
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104868f8u)) != 0u) {
        npc_actor = actor;
        if (npc_actor != nullptr) {
            detail::writeField<u32>(npc_actor, 0xb34,
                                    detail::readField<u32>(npc_actor, 0xb34) | 0x10000000u);
        }
    }

    detail::writeField<f32>(this, 0xb0,
                            detail::readField<f32>(detail::ptrOf(mActor), 0x260) *
                                detail::readGlobal<f32>(0x100863fcu));
    if (botw::abi::call<u32>(0x02325228u, this) != 0u) {
        detail::setFinished(this);
        return;
    }

    const u32 zero_bits = detail::readGlobal<u32>(0x100863e8u);
    const f32 zero_f = std::bit_cast<f32>(zero_bits);
    f32 dist_val;
    if (npc_actor == nullptr) {
        dist_val = detail::readGlobal<f32>(0x100863ecu);
    } else {
        const u32 varg = detail::vcallAt<u32>(this, 0x0c, 0x11c);
        dist_val = botw::abi::call<f32>(0x0202c418u, npc_actor, varg);
        if (!(dist_val > zero_f)) {
            dist_val = detail::readGlobal<f32>(0x100863ecu);
        }
    }

    detail::writeField<u32>(this, 0x7c, zero_bits);
    detail::writeField<u32>(this, 0x80, zero_bits);
    detail::writeField<f32>(this, 0xa8, dist_val);
    detail::writeField<u32>(this, 0x8c, zero_bits);
    detail::writeField<u32>(this, 0x84, zero_bits);

    if (void* as_ctrl = detail::readPtr(actor, 0x394); as_ctrl != nullptr) {
        const f32 fx = detail::readField<f32>(actor, 0x200);
        const f32 fz = detail::readField<f32>(actor, 0x220);
        const f32 f_sq = std::fmaf(fx, fx, fz * fz);
        botw::GuestLocal<sead::Vector3f> dir_front{};
        dir_front->x = fx;
        dir_front->y = zero_f;
        dir_front->z = fz;
        if (f_sq > zero_f) {
            const f32 inv = detail::invSqrt(f_sq);
            dir_front->x = fx * inv;
            dir_front->y = zero_f * inv;
            dir_front->z = fz * inv;
        }

        const sead::Vector3f* target_pos = detail::ptrOf(mTargetPos_d);
        const f32 dx = static_cast<f32>(target_pos->x) - detail::readField<f32>(actor, 0x204);
        const f32 dz = static_cast<f32>(target_pos->z) - detail::readField<f32>(actor, 0x224);
        const f32 t_sq = std::fmaf(dx, dx, dz * dz);
        botw::GuestLocal<sead::Vector3f> dir_target{};
        dir_target->x = dx;
        dir_target->y = zero_f;
        dir_target->z = dz;
        if (t_sq > zero_f) {
            const f32 inv = detail::invSqrt(t_sq);
            dir_target->x = dx * inv;
            dir_target->y = zero_f * inv;
            dir_target->z = dz * inv;
        }

        botw::GuestLocal<sead::Vector3f> axis{};
        botw::GuestLocal<be<f32>> angle{};
        botw::abi::call<void>(0x037cd9b8u, axis.ptr(), angle.ptr(), dir_front.ptr(),
                              dir_target.ptr(), detail::globalPtr(0x10549de8u));
        const f32 stick_val = (static_cast<f32>(*angle) * detail::readGlobal<f32>(0x10086400u)) *
                              static_cast<f32>(axis->y);
        botw::abi::call<void>(0x03713060u, as_ctrl, 9u, 0u, stick_val);
    }

    detail::vcallAt<void>(this, 0x0c, 0x114);
    botw::abi::call<void>(0x0311638cu, this, params);
    void* nav_obj = detail::vcallAt<void*>(actor, 0xe8, 0x16c);
    if (detail::readGlobal<u32>(0x1046fe50u) == 0u) {
        detail::setFailed(this);
        return;
    }
    if (nav_obj == nullptr) {
        return;
    }

    const u32 lim_bits = detail::readGlobal<u32>(0x10086404u);
    const f32 lim_f = std::bit_cast<f32>(lim_bits);
    void* nav_vptr = detail::readPtr(nav_obj, 0x04);
    void* nav_sub = detail::readPtr(nav_vptr, 0x78);
    if (!(lim_f < detail::readField<f32>(nav_sub, 0x08))) {
        void* lock_ptr = detail::fieldPtr(nav_obj, 0x198);
        botw::abi::call<void>(0x030bb668u, lock_ptr);
        detail::writeField<u32>(nav_obj, 0x274, lim_bits);
        detail::writeField<u32>(nav_obj, 0x1d4, detail::readField<u32>(nav_obj, 0x1d4) | 0x800u);
        botw::abi::call<void>(0x030bb69cu, lock_ptr);
    }

    botw::GuestLocal<sead::Vector3f> actor_front_vec{};
    detail::writeField<u32>(actor_front_vec.ptr(), 0x0, detail::readField<u32>(actor, 0x200));
    detail::writeField<u32>(actor_front_vec.ptr(), 0x4, detail::readField<u32>(actor, 0x210));
    detail::writeField<u32>(actor_front_vec.ptr(), 0x8, detail::readField<u32>(actor, 0x220));
    botw::abi::call<void>(0x03467cfcu, nav_obj, actor_front_vec.ptr());
    botw::abi::call<void>(0x03467784u, nav_obj, static_cast<f32>(*detail::ptrOf(mFinRadius_s)));
    detail::writeField<u32>(nav_obj, 0x284, detail::readGlobal<u32>(0x10086408u));
    detail::writeField<u32>(nav_obj, 0x288, detail::readGlobal<u32>(0x1008640cu));
}

void NpcSwimNavMove::loadParams_() {
    botw::abi::call<void>(0x03116c8cu, this);
    getStaticParam(&mUpdateTargetPosInterval_s, "UpdateTargetPosInterval");
    getStaticParam(&mRotRadPerSec_s, "RotRadPerSec");
    getStaticParam(&mWallHitTime_s, "WallHitTime");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mFinHeight_s, "FinHeight");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatRadius_s, "FloatRadius");
    getStaticParam(&mFloatCycleTime_s, "FloatCycleTime");
    getStaticParam(&mChangeDepthSpeed_s, "ChangeDepthSpeed");
    getStaticParam(&mIsClampRotVel_s, "IsClampRotVel");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mAddCalcStickX_s, "AddCalcStickX");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0232532c, &NpcSwimNavMove::enter_);
BOTW_EXPORT(0x023276c0, &NpcSwimNavMove::loadParams_);
BOTW_EXPORT(0x02327e10, &NpcSwimNavMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

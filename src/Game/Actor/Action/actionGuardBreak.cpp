// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardBreak.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct GuardBreakProcLink {
    be<u8> flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    be<u8> flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(GuardBreakProcLink, 0x0c);

struct GuardBreakDropParam {
    gptr<const char> name{};
    be<u8> mode{};
    u8 pad5[3]{};
};
BOTW_CHECK_SIZE(GuardBreakDropParam, 0x08);

using detail::invSqrt;

} // namespace

void GuardBreak::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    void* ctrl = botw::abi::call<void*>(0x037966a8u, actor);
    if (ctrl == nullptr)
        return;

    void* equip = botw::abi::call<void*>(0x02b62bc8u, actor);
    botw::GuestLocal<sead::Vector3f> vel;
    vel->x = detail::readField<f32>(actor, 0x25c);
    vel->y = detail::readField<f32>(actor, 0x260);
    vel->z = detail::readField<f32>(actor, 0x264);

    if (botw::abi::call<u32>(0x02c19940u, actor) != 0u) {
        void* hit = botw::abi::call<void*>(0x02c19904u, actor, 0u);
        f32 impact = static_cast<f32>(*detail::ptrOf(mHitImpactForce_s));
        vel->x = static_cast<f32>(vel->x) + detail::readField<f32>(hit, 0x0c) * impact;
        vel->y = static_cast<f32>(vel->y) + detail::readField<f32>(hit, 0x10) * impact;
        vel->z = static_cast<f32>(vel->z) + detail::readField<f32>(hit, 0x14) * impact;
    } else if (equip != nullptr) {
        botw::GuestLocal<sead::Vector3f> dir;
        botw::abi::call<void>(0x02959f64u, dir.ptr(), detail::ptrOf(mActor), equip);
        f32 impact = static_cast<f32>(*detail::ptrOf(mHitImpactForce_s));
        vel->x = static_cast<f32>(vel->x) + static_cast<f32>(dir->x) * impact;
        vel->y = static_cast<f32>(vel->y) + static_cast<f32>(dir->y) * impact;
        vel->z = static_cast<f32>(vel->z) + static_cast<f32>(dir->z) * impact;
    }

    botw::GuestLocal<sead::Vector3f> raw_dir;
    botw::abi::call<void>(0x02b6659cu, raw_dir.ptr(), actor);
    f32 nx = -static_cast<f32>(raw_dir->x);
    f32 ny = -static_cast<f32>(raw_dir->y);
    f32 nz = -static_cast<f32>(raw_dir->z);
    f32 len_sq = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
    f32 len = len_sq;
    if (len_sq > 0.0f) {
        f32 inv = invSqrt(len_sq);
        nx *= inv;
        ny *= inv;
        nz *= inv;
        len = len_sq * inv;
    }
    if (len < detail::readGlobal<f32>(0x10067994u)) {
        nx = detail::readGlobal<f32>(0x10549de8u);
        ny = detail::readGlobal<f32>(0x10549decu);
        nz = detail::readGlobal<f32>(0x10549df0u);
    }
    botw::GuestLocal<sead::Vector3f> neg_dir;
    neg_dir->x = nx;
    neg_dir->y = ny;
    neg_dir->z = nz;
    botw::abi::call<void>(0x037cfcc4u, vel.ptr(), vel.ptr(), neg_dir.ptr());
    botw::abi::call<void>(0x02b63230u, ctrl, vel.ptr());

    detail::vcallAt<void>(this, 0x0c, 0x104);
    f32 knock_time = static_cast<f32>(static_cast<s32>(*detail::ptrOf(mKnockBackTime_s)));
    detail::writeField<f32>(this, 0x28, knock_time);
    detail::writeField<f32>(this, 0x2c, knock_time);
    detail::writeField<f32>(this, 0x30, -1.0f);

    if (detail::vcallAt<s32>(this, 0x0c, 0x10c) >= 0 && equip != nullptr) {
        botw::GuestLocal<GuardBreakProcLink> link;
        link->flag8 = 0u;
        link->flag0 = 0u;
        link->ptr4 = 0u;

        void* proc_ref = detail::vcallAt<void*>(equip, 0x1c, 0x12c);
        if (detail::readField<s32>(proc_ref, 0x4) == -1) {
            botw::abi::call<void>(0x031f9dc0u, link.ptr(), nullptr);
        } else {
            void* lock_obj = botw::abi::call<void*>(0x0378d87cu, detail::readPtr(proc_ref, 0x0));
            void* proc_ptr = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(proc_ref, 0x0),
                                                    detail::readField<u32>(proc_ref, 0x4),
                                                    detail::readField<u8>(proc_ref, 0x8));
            if (proc_ptr != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x10067950u);
                }
                void* cast_proc =
                    detail::vcallAt<u32>(proc_ptr, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) != 0u
                        ? proc_ptr
                        : nullptr;
                botw::abi::call<void>(0x031f9dc0u, link.ptr(), cast_proc);
            }
            if (lock_obj != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock_obj);
        }

        void* target_actor = botw::abi::call<void*>(0x030e15b8u, link.ptr());
        bool should_drop = false;
        if (detail::vcallAt<s32>(equip, 0x1c, 0x3c) == 1) {
            if (target_actor == nullptr) {
                should_drop = true;
            } else {
                u32 count = detail::readField<u32>(target_actor, 0x240);
                void* entries = detail::readPtr(target_actor, 0x244);
                void* entry =
                    detail::readPtr(count > 14u ? detail::fieldPtr(entries, 56) : entries, 0x0);
                auto* name_ss = detail::fieldPtr<sead::SafeString>(entry, 0x220);
                botw::GuestLocal<sead::SafeString> fan_ss(
                    sead::SafeString::fromGuestAddr(0x100679a4u));
                name_ss->callAssureTermination();
                name_ss->callAssureTermination();
                const char* lhs = name_ss->cstr();
                fan_ss->callAssureTermination();
                const char* rhs = fan_ss->cstr();
                if (lhs != rhs) {
                    const char* lhs_cur = name_ss->cstr();
                    u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
                    should_drop = true;
                    for (u32 i = 0; i < 0x80001u; ++i) {
                        u8 a = static_cast<u8>(lhs_cur[i]);
                        u8 b = static_cast<u8>(rhs[i]);
                        if (a != b)
                            break;
                        if (a == null_ch) {
                            should_drop = false;
                            break;
                        }
                    }
                }
            }
        }

        if (should_drop) {
            detail::vcallAt<void>(this, 0x0c, 0x114);
            botw::GuestLocal<sead::Vector3f> drop_vel(*vel);
            f32 dx = drop_vel->x;
            f32 dy = drop_vel->y;
            f32 dz = drop_vel->z;
            f32 dsq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
            if (dsq > 0.0f) {
                f32 inv = invSqrt(dsq);
                dx *= inv;
                dy *= inv;
                dz *= inv;
            }
            f32 wv = static_cast<f32>(*detail::ptrOf(mWeaponVel_s));
            drop_vel->x = dx * wv;
            drop_vel->y = dy * wv + static_cast<f32>(*detail::ptrOf(mWeaponVelY_s));
            drop_vel->z = dz * wv;

            botw::GuestLocal<GuardBreakDropParam> drop_param;
            drop_param->name = detail::globalPtr<const char>(0x10067960u);
            drop_param->mode = 4u;
            s32 drop_idx = detail::vcallAt<s32>(this, 0x0c, 0x10c);
            botw::abi::call<void>(0x0294d96cu, actor, drop_vel.ptr(), drop_idx, 0u, 0u,
                                  drop_param.ptr(), 0u);
        }
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
    }

    detail::writeField<u8>(this, 0x0b, detail::readField<u8>(this, 0x0b) | 4u);
}

void GuardBreak::loadParams_() {
    getStaticParam(&mKnockBackTime_s, "KnockBackTime");
    getStaticParam(&mDropIdx_s, "DropIdx");
    getStaticParam(&mHitImpactForce_s, "HitImpactForce");
    getStaticParam(&mVelReduce_s, "VelReduce");
    getStaticParam(&mWeaponVel_s, "WeaponVel");
    getStaticParam(&mWeaponVelY_s, "WeaponVelY");
}

bool GuardBreak::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void GuardBreak::leave_() {}

bool GuardBreak::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489260u, 0x1048925cu, 0x10067940u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10067930u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10067920u>>(type);
}

BOTW_EXPORT(0x0226c240, &GuardBreak::loadParams_);

BOTW_EXPORT(0x0226bac8, &GuardBreak::init_);
BOTW_EXPORT(0x0226bad0, &GuardBreak::enter_);
BOTW_EXPORT(0x0226c23c, &GuardBreak::leave_);
BOTW_EXPORT(0x0226c61c, &GuardBreak::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0226c6e8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

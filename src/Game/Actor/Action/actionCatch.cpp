// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCatch.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct ScopedActorLink {
    be<u8> flag0;
    u8 pad0[3];
    be<u32> actor_ptr;
    be<u8> flag8;
    u8 pad1[3];
};

struct EventRangeArg {
    be<u32> first;
    be<u32> second;
};

void acquireActorLink(ScopedActorLink* out_link, void* src_link) {
    out_link->flag0 = 0u;
    out_link->actor_ptr = 0u;
    out_link->flag8 = 0u;
    if (detail::readField<s32>(src_link, 0x4) == -1) {
        botw::abi::call<void>(0x031f9dc0u, out_link, nullptr);
        return;
    }

    void* lock = botw::abi::call<void*>(0x0378d87cu, detail::readPtr(src_link, 0x0));
    void* proc = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(src_link, 0x0),
                                        detail::readField<u32>(src_link, 0x4),
                                        detail::readField<u8>(src_link, 0x8));
    if (proc != nullptr) {
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x10029768u);
        }
        if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
            proc = nullptr;
        botw::abi::call<void>(0x031f9dc0u, out_link, proc);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);
}

void computeUpFromGravity(void* ctrl, sead::Vector3f* out_up) {
    f32 gx = -detail::readField<f32>(ctrl, 0x40);
    f32 gy = -detail::readField<f32>(ctrl, 0x44);
    f32 gz = -detail::readField<f32>(ctrl, 0x48);
    const f32 len_sq = std::fmaf(gz, gz, std::fmaf(gx, gx, gy * gy));
    f32 len = len_sq;
    if (len_sq > 0.0f) {
        const f32 inv = detail::rsqrtFast(len_sq);
        gx *= inv;
        gy *= inv;
        gz *= inv;
        len = len_sq * inv;
    }
    if (len < 1.1920928955078125e-07f) {
        gx = detail::readGlobal<f32>(0x10549de8u);
        gy = detail::readGlobal<f32>(0x10549decu);
        gz = detail::readGlobal<f32>(0x10549df0u);
    }
    out_up->x = gx;
    out_up->y = gy;
    out_up->z = gz;
}

} // namespace

void Catch::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (ctrl == nullptr)
        return;

    botw::GuestLocal<ScopedActorLink> link;
    acquireActorLink(&*link, detail::ptrOf(mTargetWeapon_d));

    void* as_list = detail::readPtr(detail::ptrOf(mActor), 0x394);
    const u32 id = botw::abi::call<u32>(0x030e04c8u, &*link);
    botw::abi::call<void>(0x0370ee34u, as_list, 44u, id, 0u);

    botw::GuestLocal<sead::Vector3f> up;
    computeUpFromGravity(ctrl, &*up);

    detail::vcallAt<void>(this, 0x0c, 0x104);

    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> vel;
    vel->x = detail::readField<f32>(actor, 0x25c);
    vel->y = detail::readField<f32>(actor, 0x260);
    vel->z = detail::readField<f32>(actor, 0x264);
    botw::abi::call<void>(0x037cfcc4u, &*vel, &*vel, &*up);

    const f32 vx = static_cast<f32>(vel->x);
    const f32 vy = static_cast<f32>(vel->y);
    const f32 vz = static_cast<f32>(vel->z);
    const f32 vlen_sq = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
    f32 vlen = vlen_sq;
    if (vlen_sq > 0.0f) {
        const f32 inv = detail::rsqrtFast(vlen_sq);
        vel->x = vx * inv;
        vel->y = vy * inv;
        vel->z = vz * inv;
        vlen = vlen_sq * inv;
    }
    detail::writeField<f32>(this, 0x48, vlen);
    detail::writeField<f32>(this, 0x4c, vlen);
    botw::abi::call<void>(0x02b63230u, ctrl, &*vel);

    const f32 ang_len =
        botw::abi::call<f32>(0x03c6fcf0u, detail::fieldPtr(detail::ptrOf(mActor), 0x268));
    detail::writeField<f32>(this, 0x58, ang_len);
    detail::writeField<f32>(this, 0x54, ang_len);
    botw::abi::call<void>(0x02b816e8u, detail::fieldPtr(this, 0x24), detail::ptrOf(mActor));
    detail::writeField<u8>(this, 0x60, 0u);
    detail::writeField<u8>(this, 0x61, 0u);
    botw::abi::call<void>(0x031f9d70u, &*link, 2u);
}

void Catch::calc_() {
    void* ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (ctrl == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x037940ecu, detail::fieldPtr(this, 0x48), 0.65f);
    botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x48));
    botw::abi::call<void>(0x03448b44u, ctrl, detail::readField<f32>(this, 0x48) * 30.0f);

    void* weapon = botw::abi::call<void*>(0x0378de50u, detail::ptrOf(mTargetWeapon_d), 0u, 0u);
    if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
        detail::writeGlobal<u32>(0x10485cd8u, 1u);
        detail::writeGlobal<u32>(0x10485cdcu, 0x10029768u);
    }

    if (weapon == nullptr ||
        detail::vcallAt<u32>(weapon, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
        botw::abi::call<void>(0x02b744a0u, ctrl, 0.65f);
    } else if (detail::readField<s8>(this, 0x60) != 0) {
        botw::abi::call<void>(0x02b744a0u, ctrl, 0.8f);
    } else {
        botw::abi::call<void>(0x02b815f0u, detail::fieldPtr(this, 0x24), detail::ptrOf(mActor));

        botw::GuestLocal<sead::Vector3f> up;
        computeUpFromGravity(ctrl, &*up);

        botw::GuestLocal<ScopedActorLink> link;
        acquireActorLink(&*link, detail::ptrOf(mTargetWeapon_d));

        const void* mtx = botw::abi::call<const void*>(0x030e3a9cu, &*link);
        void* actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> dir;
        dir->x = detail::readField<f32>(mtx, 0x0c) - detail::readField<f32>(actor, 0x204);
        dir->y = detail::readField<f32>(mtx, 0x1c) - detail::readField<f32>(actor, 0x214);
        dir->z = detail::readField<f32>(mtx, 0x2c) - detail::readField<f32>(actor, 0x224);
        botw::abi::call<void>(0x037cfcc4u, &*dir, &*dir, &*up);

        const f32 dx = static_cast<f32>(dir->x);
        const f32 dy = static_cast<f32>(dir->y);
        const f32 dz = static_cast<f32>(dir->z);
        const f32 dlen_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (dlen_sq > 0.0f) {
            const f32 inv = detail::rsqrtFast(dlen_sq);
            dir->x = dx * inv;
            dir->y = dy * inv;
            dir->z = dz * inv;
        }

        botw::abi::call<void>(0x037941f0u, detail::fieldPtr(this, 0x54), detail::ptrOf(mRotSpd_s),
                              0.12f);
        botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x54));
        const f32 spd = detail::readField<f32>(this, 0x54);
        botw::abi::call<void>(0x02b81b78u, detail::fieldPtr(this, 0x24), &*dir, &*up, 1u, 0.12f,
                              spd, spd * 0.1f);
        botw::abi::call<void>(0x02b8246cu, detail::fieldPtr(this, 0x24), ctrl);

        void* as_list = detail::readPtr(detail::ptrOf(mActor), 0x394);
        if (as_list == nullptr) {
            detail::setFailed(this);
        } else {
            botw::GuestLocal<EventRangeArg> range_arg;
            range_arg->first = detail::readGlobal<u32>(0x10029740u);
            range_arg->second = detail::readGlobal<u32>(0x10029744u);
            if (botw::abi::call<u32>(0x0370f324u, as_list, 69u, 0u, 0u, 0u, &*range_arg, 1u) !=
                0u) {
                bool can_catch = false;
                if (detail::readField<u8>(weapon, 0x54) != 2u) {
                    if (detail::readGlobal<u32>(0x10486440u) == 0u) {
                        detail::writeGlobal<u32>(0x10486440u, 1u);
                        detail::writeGlobal<u32>(0x104864a4u, 0x100297a8u);
                    }
                    if (detail::vcallAt<u32>(weapon, 0xe8, 0x0c, detail::globalPtr(0x104864a4u)) !=
                        0u) {
                        if (botw::abi::call<u32>(0x0295545cu, detail::ptrOf(mTargetWeapon_d),
                                                 detail::ptrOf(mActor), 999.0f, 999.0f,
                                                 3.1415927410125732f) == 0u &&
                            (detail::readField<u32>(weapon, 0x364) & 0x40u) == 0u) {
                            can_catch = true;
                        }
                    }
                }
                if (can_catch) {
                    const u8 caught = botw::abi::call<u8>(
                        0x0294dd98u, detail::ptrOf(mActor), weapon,
                        detail::readField<u32>(detail::ptrOf(mWeaponIdx_s), 0x0));
                    detail::writeField<u8>(this, 0x61, caught);
                } else {
                    detail::writeField<u8>(this, 0x61, 0u);
                }
                const f32 ang_len = botw::abi::call<f32>(
                    0x03c6fcf0u, detail::fieldPtr(detail::ptrOf(mActor), 0x268));
                detail::writeField<f32>(this, 0x54, ang_len);
                detail::writeField<f32>(this, 0x58, ang_len);
                detail::writeField<u8>(this, 0x60, 1u);
            }
        }
        botw::abi::call<void>(0x031f9d70u, &*link, 2u);
    }

    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
        if (detail::readField<u8>(this, 0x61) != 0u)
            detail::setFinished(this);
        else
            detail::setFailed(this);
    }
}

bool Catch::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b74u, 0x10487b70u, 0x10029788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10029778u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10029758u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10029748u>>(type);
}

void Catch::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetWeapon_d, "TargetWeapon");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x021341f0, &Catch::enter_);
BOTW_EXPORT(0x0213456c, &Catch::calc_);
BOTW_EXPORT(0x02134bec, &Catch::loadParams_);
BOTW_EXPORT(0x02135298, &Catch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02135398, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

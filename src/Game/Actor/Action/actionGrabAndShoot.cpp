// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGrabAndShoot.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct AsEventArg {
    be<u32> lo;
    be<u32> hi;
};

[[maybe_unused]] bool checkAsEvent(void* actor, u32 event_id) {
    botw::GuestLocal<AsEventArg> arg;
    arg->lo = detail::readGlobal<u32>(0x100666e0u);
    arg->hi = detail::readGlobal<u32>(0x100666e4u);
    return botw::abi::call<bool>(0x0370f324u, detail::readPtr(actor, 0x394), event_id, 0u, 0u, 0u,
                                 arg.ptr(), 1u);
}

[[maybe_unused]] void ensureGrabTypeInit() {
    if (detail::readGlobal<u32>(0x10485cd8u) == 0) {
        detail::writeGlobal<u32>(0x10485cd8u, 1u);
        detail::writeGlobal<u32>(0x10485cdcu, 0x10066718u);
    }
}

[[maybe_unused]] f32 applyRandomBlur(f32 value, f32 blur_max) {
    u32 r1 = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
    s32 sign = static_cast<s32>(r1 & 2u) - 1;
    u32 r2 = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
    f32 unit = std::bit_cast<f32>((r2 >> 9) | 0x3f800000u) - 1.0f;
    f32 delta = unit * blur_max;
    return std::fmaf(static_cast<f32>(sign), delta, value);
}

} // namespace

void GrabAndShoot::calc_() {
    void* ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!ctrl) {
        detail::setFailed(this);
        return;
    }

    constexpr f32 kDefaultSpeed = 0.75f;
    bool shoot_triggered = false;

    if (detail::readField<s32>(this, 0x58) == 1) {
        botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x28), detail::ptrOf(mActor));
        if (checkAsEvent(detail::ptrOf(mActor), 71u))
            detail::writeField<s32>(this, 0x58, 2);

        f32 nx = -detail::readField<f32>(ctrl, 0x40);
        f32 ny = -detail::readField<f32>(ctrl, 0x44);
        f32 nz = -detail::readField<f32>(ctrl, 0x48);
        f32 sq = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
        f32 len = sq;
        if (sq > 0.0f) {
            f32 inv = 1.0f / std::sqrt(sq);
            nx *= inv;
            ny *= inv;
            nz *= inv;
            len = sq * inv;
        }

        botw::GuestLocal<sead::Vector3f> up_dir;
        if (len < 1.1920928955078125e-07f) {
            *up_dir = *detail::globalPtr<sead::Vector3f>(0x10549de8u);
        } else {
            up_dir->x = nx;
            up_dir->y = ny;
            up_dir->z = nz;
        }

        const auto* target = detail::ptrOf(mTargetPos_d);
        void* cur_actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> to_target;
        to_target->x = static_cast<f32>(target->x) - detail::readField<f32>(cur_actor, 0x204);
        to_target->y = static_cast<f32>(target->y) - detail::readField<f32>(cur_actor, 0x214);
        to_target->z = static_cast<f32>(target->z) - detail::readField<f32>(cur_actor, 0x224);

        botw::abi::call<void>(0x037cfcc4u, to_target.ptr(), to_target.ptr(), up_dir.ptr());
        f32 tx = static_cast<f32>(to_target->x);
        f32 ty = static_cast<f32>(to_target->y);
        f32 tz = static_cast<f32>(to_target->z);
        f32 tsq = std::fmaf(tz, tz, std::fmaf(tx, tx, ty * ty));
        if (tsq > 0.0f) {
            f32 inv = 1.0f / std::sqrt(tsq);
            to_target->x = tx * inv;
            to_target->y = ty * inv;
            to_target->z = tz * inv;
        }

        f32 rot_spd = static_cast<f32>(*detail::ptrOf(mRotSpd_s));
        botw::abi::call<void>(0x02b7fe28u, detail::fieldPtr(this, 0x28), to_target.ptr(),
                              up_dir.ptr(), 1u, 0.07999999821186066f, rot_spd,
                              rot_spd * 0.10000000149011612f);
        botw::abi::call<void>(0x02b81480u, detail::fieldPtr(this, 0x28), ctrl);
        botw::abi::call<void>(0x037940ecu, detail::fieldPtr(this, 0x4c), kDefaultSpeed);
        botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x4c));
        botw::abi::call<void>(0x03448b44u, ctrl, detail::readField<f32>(this, 0x4c) * 30.0f);
        shoot_triggered = checkAsEvent(detail::ptrOf(mActor), 71u);
    } else {
        if (checkAsEvent(detail::ptrOf(mActor), 69u)) {
            void* grabbed = botw::abi::call<void*>(0x0378af4cu, detail::ptrOf(mActor));
            ensureGrabTypeInit();
            bool valid_grab =
                grabbed != nullptr &&
                detail::vcallAt<bool>(grabbed, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu));
            if (valid_grab) {
                botw::abi::call<void>(0x029517e8u, detail::ptrOf(mActor), grabbed,
                                      static_cast<s32>(*detail::ptrOf(mGrabIdx_s)));
            } else {
                botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0u);
            }
        }
        if (botw::abi::call<bool>(0x02953354u, detail::ptrOf(mActor), 41u, 0u, 0u, 0u))
            detail::writeField<s32>(this, 0x58, 1);

        botw::abi::call<void>(0x02b744a0u, ctrl, kDefaultSpeed);
        botw::abi::call<void>(0x037940ecu, detail::fieldPtr(this, 0x4c), kDefaultSpeed);
        botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x4c));
        botw::abi::call<void>(0x03448b44u, ctrl, detail::readField<f32>(this, 0x4c) * 30.0f);
        shoot_triggered = checkAsEvent(detail::ptrOf(mActor), 71u);
    }

    if (shoot_triggered) {
        void* grabbed = botw::abi::call<void*>(0x0378af4cu, detail::ptrOf(mActor));
        ensureGrabTypeInit();
        if (grabbed != nullptr &&
            detail::vcallAt<bool>(grabbed, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu))) {
            const auto* target = detail::ptrOf(mTargetPos_d);
            botw::GuestLocal<sead::Vector3f> aim_pos;
            aim_pos->x = static_cast<f32>(target->x);
            aim_pos->y = static_cast<f32>(target->y) + 1.0f;
            aim_pos->z = static_cast<f32>(target->z);

            aim_pos->x = applyRandomBlur(static_cast<f32>(aim_pos->x),
                                         static_cast<f32>(detail::ptrOf(mBlurMax_s)->x));
            aim_pos->y = applyRandomBlur(static_cast<f32>(aim_pos->y),
                                         static_cast<f32>(detail::ptrOf(mBlurMax_s)->y));
            aim_pos->z = applyRandomBlur(static_cast<f32>(aim_pos->z),
                                         static_cast<f32>(detail::ptrOf(mBlurMax_s)->z));

            botw::GuestLocal<sead::Vector3f> grab_pos;
            grab_pos->x = detail::readField<f32>(grabbed, 0x204);
            grab_pos->y = detail::readField<f32>(grabbed, 0x214);
            grab_pos->z = detail::readField<f32>(grabbed, 0x224);

            void* rb = detail::readPtr(grabbed, 0xf4);
            if (rb != nullptr)
                botw::abi::call<void>(0x0348957cu, rb, grab_pos.ptr());

            aim_pos->x = static_cast<f32>(aim_pos->x) - static_cast<f32>(grab_pos->x);
            aim_pos->y = static_cast<f32>(aim_pos->y) - static_cast<f32>(grab_pos->y);
            aim_pos->z = static_cast<f32>(aim_pos->z) - static_cast<f32>(grab_pos->z);

            botw::GuestLocal<sead::Vector3f> shoot_vel;
            bool ok = botw::abi::call<bool>(0x02952370u, shoot_vel.ptr(), grabbed, aim_pos.ptr(),
                                            static_cast<f32>(*detail::ptrOf(mShootAng_s)),
                                            static_cast<f32>(*detail::ptrOf(mShootSpeed_s)));
            if (!ok) {
                ok = botw::abi::call<bool>(0x02952430u, shoot_vel.ptr(), grabbed, aim_pos.ptr(),
                                           static_cast<f32>(*detail::ptrOf(mShootSpeed_s)));
            }
            if (ok)
                botw::abi::call<void>(0x0295185cu, grabbed, shoot_vel.ptr());
        }
    }

    if (botw::abi::call<bool>(0x03794838u, this, 0u, 0u))
        detail::setFinished(this);
}

void GrabAndShoot::loadParams_() {
    getStaticParam(&mGrabIdx_s, "GrabIdx");
    getStaticParam(&mShootSpeed_s, "ShootSpeed");
    getStaticParam(&mShootAng_s, "ShootAng");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mBlurMax_s, "BlurMax");
}

bool GrabAndShoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104891f8u, 0x104891f4u, 0x10066708u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100666f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100666e8u>>(type);
}

bool GrabAndShoot::isChangeable() const { return false; }

void GrabAndShoot::leave_() {}

BOTW_EXPORT(0x022677ac, &GrabAndShoot::calc_);
BOTW_EXPORT(0x02267f4c, &GrabAndShoot::loadParams_);

BOTW_EXPORT(0x022683fc, &GrabAndShoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022684b8, &GrabAndShoot::isChangeable);
BOTW_EXPORT(0x022684c0, &GrabAndShoot::leave_);
BOTW_EXPORT(0x022684c4, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

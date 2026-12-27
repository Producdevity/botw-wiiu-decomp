// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGearRotate.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

constexpr u32 kFadeLog = 0x100612dcu;
constexpr u32 kStartSoundKey = 0x1006130cu;
constexpr u32 kEpsAddr = 0x100612f4u;
constexpr u32 kSpdDivisorAddr = 0x10061300u;
constexpr u32 kRateScaleAddr = 0x10061304u;
constexpr u32 kAngVelEpsAddr = 0x10061308u;

void copyRawF32(be<f32>& dst, const void* base, s32 offset) {
    const be<u32> raw(detail::readField<u32>(base, offset));
    std::memcpy(&dst, &raw, sizeof(dst));
}

void copyActorAxisX(sead::Vector3f& dst, const void* actor) {
    copyRawF32(dst.x, actor, 0x1f8);
    copyRawF32(dst.y, actor, 0x208);
    copyRawF32(dst.z, actor, 0x218);
}

void updateStopCheckSpd(be<f32>& out, f32 rotate_speed, f32 stop_rate) {
    const f32 delta = detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));
    out = (rotate_speed * stop_rate * delta) / detail::readGlobal<f32>(kSpdDivisorAddr);
}

} // namespace

bool GearRotate::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e9cu, 0x10486ea0u, 0x100612ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100612bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100612acu>>(type);
}

void GearRotate::loadParams_() {
    getStaticParam(&mStopCheckSpdRate_s, "StopCheckSpdRate");
    getStaticParam(&mCheckSpdIdlingRate_s, "CheckSpdIdlingRate");
    getStaticParam(&mIsReverse_s, "IsReverse");
    getStaticParam(&mIsTwoWayGear_s, "IsTwoWayGear");
    getMapUnitParam(&mDgnRotDir_m, "DgnRotDir");
    getMapUnitParam(&mRotateSpeed_m, "RotateSpeed");
}

bool GearRotate::init_(sead::Heap* heap) {
    void* obj_1 = botw::abi::call<void*>(0x0308e5a0u, 8u, heap, 4u);
    if (obj_1 == nullptr) {
        detail::writePtr(this, 0x48, obj_1);
        return true;
    }
    detail::writeField<u32>(obj_1, 0x4, static_cast<u32>(0u));
    detail::writeField<u32>(obj_1, 0x0, static_cast<u32>(0u));
    detail::writePtr(this, 0x48, obj_1);
    return true;
}

void GearRotate::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    const bool is_two_way = detail::readBool(*detail::ptrOf(mIsTwoWayGear_s));
    if (!is_two_way) {
        f32 speed = static_cast<f32>(*detail::ptrOf(mRotateSpeed_m));
        if (static_cast<s32>(*detail::ptrOf(mDgnRotDir_m)) == 0)
            speed = -speed;
        if (detail::readBool(*detail::ptrOf(mIsReverse_s)))
            speed = -speed;
        mTargetSpeed = speed;
        mPrevSpeed = speed;
        mSpeed = speed;
    } else {
        if (void* phys_body = detail::readPtr(actor, 0xf4); phys_body != nullptr) {
            botw::GuestLocal<sead::Vector3f> vel;
            botw::abi::call<void>(0x03488be0u, vel.ptr(), phys_body);
            f32 speed = botw::abi::call<f32>(0x03c6fcf0u, vel.ptr());

            const f32 eps = detail::readGlobal<f32>(kEpsAddr);
            f32 vx = static_cast<f32>(vel->x);
            f32 vy = static_cast<f32>(vel->y);
            f32 vz = static_cast<f32>(vel->z);
            const f32 vel_sq = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
            if (vel_sq > eps) {
                const f32 inv = detail::invSqrt(vel_sq);
                vx *= inv;
                vy *= inv;
                vz *= inv;
                vel->x = vx;
                vel->y = vy;
                vel->z = vz;
            }

            f32 cx = detail::readField<f32>(actor, 0x200);
            f32 cy = detail::readField<f32>(actor, 0x210);
            f32 cz = detail::readField<f32>(actor, 0x220);
            const f32 col_sq = std::fmaf(cz, cz, std::fmaf(cx, cx, cy * cy));
            if (col_sq > eps) {
                const f32 inv = detail::invSqrt(col_sq);
                cx *= inv;
                cy *= inv;
                cz *= inv;
            }

            const f32 dot = std::fmaf(vz, cz, vx * cx + vy * cy);
            if (dot < eps)
                speed = -speed;
            mPrevSpeed = speed;
            mSpeed = speed;
        }

        f32 target = static_cast<f32>(*detail::ptrOf(mRotateSpeed_m));
        mTargetSpeed = target;
        if (static_cast<s32>(*detail::ptrOf(mDgnRotDir_m)) == 0) {
            target = -target;
            mTargetSpeed = target;
        }
        if (detail::readBool(*detail::ptrOf(mIsReverse_s)))
            mTargetSpeed = -target;
    }

    botw::abi::call<void>(0x0339a080u, actor);
    copyActorAxisX(mAxis, actor);
    updateStopCheckSpd(mStopCheckSpd, static_cast<f32>(*detail::ptrOf(mRotateSpeed_m)),
                       static_cast<f32>(*detail::ptrOf(mStopCheckSpdRate_s)));
}

void GearRotate::calc_() {
    const f32 rate =
        static_cast<f32>(*detail::ptrOf(mRotateSpeed_m)) * detail::readGlobal<f32>(kRateScaleAddr);
    botw::abi::call<void>(0x037945e8u, &mSpeed, &mTargetSpeed, rate);
    botw::abi::call<void>(0x03793fccu, &mSpeed);

    void* actor = detail::ptrOf(mActor);
    const f32 eps = detail::readGlobal<f32>(kEpsAddr);
    if (void* phys_body = detail::readPtr(actor, 0xf4); phys_body != nullptr) {
        const f32 ax = detail::readField<f32>(actor, 0x200);
        const f32 ay = detail::readField<f32>(actor, 0x210);
        const f32 az = detail::readField<f32>(actor, 0x220);
        const f32 len_sq = std::fmaf(az, az, std::fmaf(ax, ax, ay * ay));
        const f32 cur_speed = static_cast<f32>(mSpeed);
        botw::GuestLocal<sead::Vector3f> ang_vel;
        if (len_sq > eps) {
            const f32 inv = detail::invSqrt(len_sq);
            ang_vel->x = (ax * inv) * cur_speed;
            ang_vel->y = (ay * inv) * cur_speed;
            ang_vel->z = (az * inv) * cur_speed;
        } else {
            ang_vel->x = ax * cur_speed;
            ang_vel->y = ay * cur_speed;
            ang_vel->z = az * cur_speed;
        }
        botw::abi::call<void>(0x03489868u, phys_body, ang_vel.ptr(),
                              detail::readGlobal<f32>(kAngVelEpsAddr));
    }

    if (detail::readBool(*detail::ptrOf(mIsTwoWayGear_s))) {
        if (botw::abi::call<u32>(0x0339a0d8u, actor) == 0u)
            botw::abi::call<void>(0x0339a080u, actor);
    } else {
        const f32 cx = detail::readField<f32>(actor, 0x1f8);
        const f32 cy = detail::readField<f32>(actor, 0x208);
        const f32 cz = detail::readField<f32>(actor, 0x218);
        const f32 dot = std::fmaf(cz, static_cast<f32>(mAxis.z),
                                  cx * static_cast<f32>(mAxis.x) + cy * static_cast<f32>(mAxis.y));
        const f64 cos_thresh =
            botw::abi::call<f64>(0x04210d48u, static_cast<f64>(static_cast<f32>(mStopCheckSpd)));
        const bool rotated = static_cast<f64>(dot) < cos_thresh;

        updateStopCheckSpd(mStopCheckSpd, static_cast<f32>(*detail::ptrOf(mRotateSpeed_m)),
                           static_cast<f32>(*detail::ptrOf(mStopCheckSpdRate_s)));

        if (botw::abi::call<u32>(0x0339a0d8u, actor) == 0u && rotated) {
            botw::abi::call<void>(0x0339a080u, actor);
        } else if (botw::abi::call<u32>(0x0339a0d8u, actor) != 0u && !rotated) {
            botw::abi::call<void>(0x0339a0c4u, actor);
        }
    }

    copyActorAxisX(mAxis, actor);
    const f32 abs_speed = std::fabs(static_cast<f32>(mSpeed));
    if (auto* sound = detail::ptrOf(mSound); sound != nullptr) {
        if (abs_speed > eps) {
            if (!sound->isValid())
                botw::abi::call<void>(0x0359bb54u, actor, detail::globalPtr(kStartSoundKey), sound);
        } else {
            sound->fade(kFadeLog);
        }
    }
}

void GearRotate::leave_() {
    if (const auto* sound = detail::ptrOf(mSound))
        sound->fade(kFadeLog);
}

BOTW_EXPORT(0x0224dd90, &GearRotate::init_);
BOTW_EXPORT(0x0224dde0, &GearRotate::enter_);
BOTW_EXPORT(0x0224e0b4, &GearRotate::calc_);
BOTW_EXPORT(0x0224e730, &GearRotate::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0224e508, &GearRotate::loadParams_);
BOTW_EXPORT(0x0224e464, &GearRotate::leave_);

} // namespace uking::action

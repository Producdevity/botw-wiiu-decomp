// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreeMoveByGuideBase.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "math/seadVector.h"

namespace uking::action {

namespace {

[[maybe_unused]] f32 rsqrtFast(f32 x) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 half_est = est * 0.5f;
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, 3.0f);
    return nr * half_est;
}

[[maybe_unused]] f32 rsqrtFastScaled(f32 x, f32 target_len) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 sq = est * est;
    const f32 scaled_half = (est * target_len) * 0.5f;
    const f32 nr = std::fmaf(-sq, x, 3.0f);
    return nr * scaled_half;
}

[[maybe_unused]] f32 getWorldDelta() {
    void* world_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x020077c4u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const s32 offset = 0xc0 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    void* frame_ptr = detail::readPtr(world_mgr, offset);
    return detail::readField<f32>(frame_ptr, 0);
}

} // namespace

FreeMoveByGuideBase* FreeMoveByGuideBase::construct(FreeMoveByGuideBase* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<FreeMoveByGuideBase*>(detail::allocObject(0xa8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1005c448u);
    for (s32 off = 0x10; off <= 0x20; off += 4)
        detail::writeField<u32>(self, off, 0u);
    for (s32 off = 0x24; off <= 0x2c; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    detail::writeField<u32>(self, 0x34, 0u);
    detail::writeField<u32>(self, 0x38, 0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x6c));
    return self;
}

void FreeMoveByGuideBase::calc_() {
    void* sub_f4 = detail::readPtr(detail::ptrOf(mActor), 0xf4);
    if (sub_f4 == nullptr) {
        detail::setFailed(this);
        return;
    }

    if (botw::abi::call<u32>(0x0222b944u, this) != 0u)
        return;

    const auto* target_pos = detail::ptrOf(mTargetPos_d);
    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> diff{};
    diff->x = static_cast<f32>(target_pos->x) - detail::readField<f32>(actor, 0x204);
    diff->y = static_cast<f32>(target_pos->y) - detail::readField<f32>(actor, 0x214);
    diff->z = static_cast<f32>(target_pos->z) - detail::readField<f32>(actor, 0x224);

    f32 up_x = -detail::readGlobal<f32>(0x104ae464u);
    f32 up_y = -detail::readGlobal<f32>(0x104ae468u);
    f32 up_z = -detail::readGlobal<f32>(0x104ae46cu);
    const f32 up_len_sq = std::fmaf(up_z, up_z, std::fmaf(up_x, up_x, up_y * up_y));
    f32 up_len = up_len_sq;
    if (up_len_sq > 0.0f) {
        const f32 inv = rsqrtFast(up_len_sq);
        up_x *= inv;
        up_y *= inv;
        up_z *= inv;
        up_len = up_len_sq * inv;
    }
    constexpr f32 kEps = 1.1920928955078125e-07f;
    if (up_len < kEps) {
        up_x = detail::readGlobal<f32>(0x10549de8u);
        up_y = detail::readGlobal<f32>(0x10549decu);
        up_z = detail::readGlobal<f32>(0x10549df0u);
    }

    botw::GuestLocal<sead::Vector3f> up_vec{};
    up_vec->x = up_x;
    up_vec->y = up_y;
    up_vec->z = up_z;
    botw::abi::call<void>(0x037cfcc4u, diff.ptr(), diff.ptr(), up_vec.ptr());

    botw::abi::call<void>(0x0348a4bcu, sub_f4, detail::ptrOf(mTargetPos_d), 0u, kEps);
    auto* target_front = detail::ptrOf(mTargetFrontDir_d);
    botw::abi::call<void>(0x02b815f0u, detail::fieldPtr(this, 0x48), detail::ptrOf(mActor));

    constexpr f32 kRotRate = 0.1599999964237213f;
    const f32 rot_max = static_cast<f32>(*detail::ptrOf(mRotateAngleMax_s));
    botw::abi::call<void>(0x037942c0u, detail::fieldPtr(this, 0x6c), kRotRate, rot_max / 10.0f,
                          detail::ptrOf(mRotateAngleMax_s));
    botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x6c));

    const f32 cur_rot = detail::readField<f32>(this, 0x6c);
    botw::abi::call<void>(0x02b81b78u, detail::fieldPtr(this, 0x48), target_front, up_vec.ptr(), 1u,
                          kRotRate, cur_rot, cur_rot / 10.0f);

    botw::GuestLocal<sead::Vector3f> prev_ang_vel{};
    botw::abi::call<void>(0x03488be0u, prev_ang_vel.ptr(), sub_f4);
    botw::abi::call<void>(0x02b824e4u, detail::fieldPtr(this, 0x48), sub_f4);
    botw::GuestLocal<sead::Vector3f> cur_ang_vel{};
    botw::abi::call<void>(0x03488be0u, cur_ang_vel.ptr(), sub_f4);

    const f32 acc_ratio = static_cast<f32>(*detail::ptrOf(mAngleAccRatio_s));
    const f32 max_acc = static_cast<f32>(*detail::ptrOf(mMaxAngleAcc_s));
    const f32 inv_ratio = 1.0f - acc_ratio;
    const f32 dt1 = getWorldDelta();
    const f32 step_ratio = 1.0f - botw::abi::call<f32>(0x0421067cu, inv_ratio, dt1);
    const f32 dt2 = getWorldDelta();
    const f32 max_step = max_acc * dt2;

    botw::GuestLocal<sead::Vector3f> ang_diff{};
    ang_diff->x = static_cast<f32>(cur_ang_vel->x) - static_cast<f32>(prev_ang_vel->x);
    ang_diff->y = static_cast<f32>(cur_ang_vel->y) - static_cast<f32>(prev_ang_vel->y);
    ang_diff->z = static_cast<f32>(cur_ang_vel->z) - static_cast<f32>(prev_ang_vel->z);

    const f32 diff_len = botw::abi::call<f32>(0x03c6fcf0u, ang_diff.ptr());
    f32 dx = static_cast<f32>(ang_diff->x);
    f32 dy = static_cast<f32>(ang_diff->y);
    f32 dz = static_cast<f32>(ang_diff->z);
    if (diff_len * step_ratio > max_step) {
        const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (len_sq > 0.0f) {
            const f32 scale = rsqrtFastScaled(len_sq, max_step);
            dx *= scale;
            dy *= scale;
            dz *= scale;
        }
    } else {
        dx *= step_ratio;
        dy *= step_ratio;
        dz *= step_ratio;
    }

    prev_ang_vel->x = static_cast<f32>(prev_ang_vel->x) + dx;
    prev_ang_vel->y = static_cast<f32>(prev_ang_vel->y) + dy;
    prev_ang_vel->z = static_cast<f32>(prev_ang_vel->z) + dz;
    botw::abi::call<void>(0x03489868u, sub_f4, prev_ang_vel.ptr(), kEps);
}

bool FreeMoveByGuideBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488eb0u, 0x10488eacu, 0x1005c338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005c328u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005c318u>>(type);
}

bool FreeMoveByGuideBase::init_(sead::Heap* heap) { return true; }

void FreeMoveByGuideBase::leave_() {}

void FreeMoveByGuideBase::loadParams_() {
    getStaticParam(&mRotateAngleMax_s, "RotateAngleMax");
    getStaticParam(&mMaxAngleAcc_s, "MaxAngleAcc");
    getStaticParam(&mAngleAccRatio_s, "AngleAccRatio");
    getStaticParam(&mKeepPlacementRotation_s, "KeepPlacementRotation");
    getStaticParam(&mIsTraceRailPointRotation_s, "IsTraceRailPointRotation");
    getStaticParam(&mKeepRotationBaseBoneName_s, "KeepRotationBaseBoneName");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetFrontDir_d, "TargetFrontDir");
}

void FreeMoveByGuideBase::enter_(ksys::act::ai::InlineParamPack* params) {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        return;
    }
    void* ptr_2 = detail::readPtr(this, 0x2c);
    const u8 gval_3 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_4 = detail::readField<u8>(ptr_2, 0x0);
    if (static_cast<u32>(val_4) == static_cast<u32>(gval_3)) {
        detail::writeField<f32>(this, 0x70, 0.0f);
        detail::writeField<f32>(this, 0x6c, 0.0f);
        botw::abi::call<void>(0x02b816e8u, detail::fieldPtr(this, 0x48), detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b815f0u, detail::fieldPtr(this, 0x48), detail::ptrOf(mActor));
        return;
    } else {
        detail::vcallAt<void>(&mASKeyName_s, 0x4, 0x1c, params);
        u32 val_5 = detail::readField<u32>(this, 0x2c);
        botw::abi::call<void>(0x037946f0u, this, val_5, 0u, 0u, 0u, -1.0f);
        detail::writeField<f32>(this, 0x70, 0.0f);
        detail::writeField<f32>(this, 0x6c, 0.0f);
        botw::abi::call<void>(0x02b816e8u, detail::fieldPtr(this, 0x48), detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b815f0u, detail::fieldPtr(this, 0x48), detail::ptrOf(mActor));
        return;
    }
}

BOTW_EXPORT(0x0222b600, &FreeMoveByGuideBase::construct);
BOTW_EXPORT(0x0222b778, &FreeMoveByGuideBase::enter_);
BOTW_EXPORT(0x0222c210, &FreeMoveByGuideBase::calc_);
BOTW_EXPORT(0x0222ce34, &FreeMoveByGuideBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0222b71c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0222b770, &FreeMoveByGuideBase::init_);
BOTW_EXPORT(0x0222c808, &FreeMoveByGuideBase::leave_);
BOTW_EXPORT(0x0222c80c, &FreeMoveByGuideBase::loadParams_);

} // namespace uking::action

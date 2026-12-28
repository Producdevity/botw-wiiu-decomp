// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossShootNormalArrow.h"

#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

f32 invSqrtShootArrow(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estimate_squared = static_cast<f32>(estimate * estimate);
    const f32 half_estimate = static_cast<f32>(estimate) * half;
    return -std::fmaf(estimate_squared, x, -three) * half_estimate;
}

} // namespace

void SiteBossShootNormalArrow::calc_() {
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr) {
        setFailed();
        return;
    }

    botw::GuestLocal<sead::Vector3f> neg_up{};
    neg_up->x = -static_cast<f32>(botw::global_at<be<f32>, 0x10549de8u>());
    neg_up->y = -static_cast<f32>(botw::global_at<be<f32>, 0x10549decu>());
    neg_up->z = -static_cast<f32>(botw::global_at<be<f32>, 0x10549df0u>());
    botw::abi::call<void>(0x02b73c60u, body, neg_up.ptr(),
                          static_cast<f32>(botw::global_at<be<f32>, 0x100a3914u>()));

    if (detail::readBool(*detail::ptrOf(mIsTurnToTarget_s))) {
        botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x58), detail::ptrOf(mActor));

        const auto* target_pos = detail::ptrOf(mTargetPos_d);
        void* cur_actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> diff{};
        diff->x = static_cast<f32>(target_pos->x) - detail::readField<f32>(cur_actor, 0x204);
        diff->y = static_cast<f32>(target_pos->y) - detail::readField<f32>(cur_actor, 0x214);
        diff->z = static_cast<f32>(target_pos->z) - detail::readField<f32>(cur_actor, 0x224);

        const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x100a3904u>());
        const f32 half = static_cast<f32>(botw::global_at<be<f32>, 0x100a3908u>());
        const f32 three = static_cast<f32>(botw::global_at<be<f32>, 0x100a390cu>());

        const f32 dx = static_cast<f32>(diff->x);
        const f32 dy = static_cast<f32>(diff->y);
        const f32 dz = static_cast<f32>(diff->z);
        const f32 sq_len = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (sq_len > zero) {
            const f32 inv = invSqrtShootArrow(sq_len, half, three);
            diff->x = dx * inv;
            diff->y = dy * inv;
            diff->z = dz * inv;
        }

        cur_actor = detail::ptrOf(mActor);
        sead::Vector3f front{};
        const f32 fx = detail::readField<f32>(cur_actor, 0x200);
        const f32 fz = detail::readField<f32>(cur_actor, 0x220);
        front.x = fx;
        front.y = zero;
        front.z = fz;
        const f32 front_xz_sq = std::fmaf(fx, fx, fz * fz);
        if (front_xz_sq > zero) {
            const f32 inv = invSqrtShootArrow(front_xz_sq, half, three);
            front.x = fx * inv;
            front.y = zero * inv;
            front.z = fz * inv;
        }

        const f32 diff_x = static_cast<f32>(diff->x);
        const f32 diff_z = static_cast<f32>(diff->z);
        const f32 diff_xz_sq = std::fmaf(diff_x, diff_x, diff_z * diff_z);
        diff->y = zero;
        if (diff_xz_sq > zero) {
            const f32 inv = invSqrtShootArrow(diff_xz_sq, half, three);
            diff->x = diff_x * inv;
            diff->y = zero * inv;
            diff->z = diff_z * inv;
        }

        const f32 dot_xy = static_cast<f32>(front.x) * static_cast<f32>(diff->x) +
                           static_cast<f32>(front.y) * static_cast<f32>(diff->y);
        const f32 dot = std::fmaf(static_cast<f32>(front.z), static_cast<f32>(diff->z), dot_xy);
        const f64 cos_limit = botw::abi::call<f64>(
            0x04210d48u, static_cast<f64>(botw::global_at<be<f32>, 0x100a3918u>()));
        if (static_cast<f64>(dot) < cos_limit) {
            botw::abi::call<void>(0x02b7fe28u, detail::fieldPtr(this, 0x58), diff.ptr(),
                                  botw::global_ptr_at<u8, 0x10549de8u>(), 1u,
                                  static_cast<f32>(botw::global_at<be<f32>, 0x100a391cu>()),
                                  static_cast<f32>(botw::global_at<be<f32>, 0x100a3920u>()), zero);
            botw::abi::call<void>(0x02b81480u, detail::fieldPtr(this, 0x58), body);
        }
    }

    if (detail::readBool(*detail::ptrOf(mIsCheckASEvent_s))) {
        if (botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 0x47u, 0u, 0u, 0u) != 0u) {
            botw::abi::call<void>(0x023d4654u, this);
        }
    }

    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
        setFinished();
    }
}

void SiteBossShootNormalArrow::loadParams_() {
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mTargetOffsetY_s, "TargetOffsetY");
    getStaticParam(&mIsConnectChild_s, "IsConnectChild");
    getStaticParam(&mIsCheckASEvent_s, "IsCheckASEvent");
    getStaticParam(&mIsTurnToTarget_s, "IsTurnToTarget");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mIgniteOffset_s, "IgniteOffset");
    getStaticParam(&mIgniteRotate_s, "IgniteRotate");
    getStaticParam(&mDirMinAngle_s, "DirMinAngle");
    getStaticParam(&mDirMaxAngle_s, "DirMaxAngle");
    getDynamicParam(&mIndex_d, "Index");
    getDynamicParam(&mAtAttr_d, "AtAttr");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mIgniteActor_d, "IgniteActor");
    getDynamicParam(&mArrowHandle_d, "ArrowHandle");
}

bool SiteBossShootNormalArrow::init_(sead::Heap* heap) { return true; }

bool SiteBossShootNormalArrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a774u, 0x1048a778u, 0x100a387cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a386cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a385cu>>(type);
}

bool SiteBossShootNormalArrow::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

void SiteBossShootNormalArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, params);
    u32 val_1 = detail::readField<u32>(this, 0x2c);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, 0u, -1.0f);
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsCheckASEvent_s), 0x0);
    if (val_2 != 0) {
        botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x58), detail::ptrOf(mActor));
        return;
    }
    botw::abi::call<void>(0x023d4654u, this);
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x58), detail::ptrOf(mActor));
}

void SiteBossShootNormalArrow::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x023d2d6c, &SiteBossShootNormalArrow::isFinished);
BOTW_EXPORT(0x023d499c, &SiteBossShootNormalArrow::enter_);
BOTW_EXPORT(0x023d4a1c, &SiteBossShootNormalArrow::calc_);
BOTW_EXPORT(0x023d4d8c, &SiteBossShootNormalArrow::leave_);
BOTW_EXPORT(0x023d4dc4, &SiteBossShootNormalArrow::loadParams_);

BOTW_EXPORT(0x023d45f8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023d464c, &SiteBossShootNormalArrow::init_);
BOTW_EXPORT(0x023d6914, &SiteBossShootNormalArrow::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

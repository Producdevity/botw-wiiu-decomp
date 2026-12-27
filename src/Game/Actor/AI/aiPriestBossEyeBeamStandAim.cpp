// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossEyeBeamStandAim.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool PriestBossEyeBeamStandAim::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d344u, 0x1048d340u, 0x1013d9c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013d9b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013d9a0u>>(type);
}

bool PriestBossEyeBeamStandAim::init_(sead::Heap* heap) { return true; }

void PriestBossEyeBeamStandAim::calc_() {
    void* actor = detail::ptrOf(mActor);
    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    const sead::Vector3f* target_pos = detail::ptrOf(mTargetPos_d);
    const f32 target_x = static_cast<f32>(target_pos->x);
    const f32 target_y = static_cast<f32>(target_pos->y);
    const f32 target_z = static_cast<f32>(target_pos->z);
    const f32 actor_x = detail::readField<f32>(actor, 0x204);
    [[maybe_unused]] const f32 actor_y = detail::readField<f32>(actor, 0x214);
    const f32 actor_z = detail::readField<f32>(actor, 0x224);
    const f32 dx = actor_x - target_x;
    const f32 dz = actor_z - target_z;
    const f32 sq_dist = std::fmaf(dx, dx, dz * dz);
    const f32 zero = detail::readGlobal<f32>(0x1013da10u);
    f32 inv_len = zero;
    if (sq_dist > zero) {
        const f64 est = 1.0 / std::sqrt(static_cast<f64>(sq_dist));
        const f32 est_f = static_cast<f32>(est);
        const f32 half_est = est_f * detail::readGlobal<f32>(0x1013da14u);
        inv_len =
            -std::fmaf(est_f * est_f, sq_dist, -detail::readGlobal<f32>(0x1013da18u)) * half_est;
    }
    const f32 dist = inv_len * sq_dist;

    if (child == nullptr) {
        if (dist < static_cast<f32>(*mBorderDist_s) &&
            target_y < static_cast<f32>(*mBorderHeight_s)) {
            botw::abi::call<void>(0x02818e6cu, this);
        } else {
            botw::abi::call<void>(0x02818f14u, this);
        }
        return;
    }

    botw::GuestLocal<sead::SafeString> state_key(sead::SafeString::fromGuestAddr(0x1013da1cu));
    if (botw::abi::call<u32>(0x037b82e8u, this, state_key.ptr()) != 0u) {
        ksys::act::ai::ActionBase* cur = vcallGetCurrentChild();
        if (cur->callVirtual<u32>(0x2cu) != 0u || cur->callVirtual<u32>(0x24u) != 0u) {
            botw::abi::call<void>(0x02818e0cu, this);
            setFinished();
        }
        return;
    }

    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x0281997cu;

    botw::GuestLocal<sead::SafeString> aim_key(sead::SafeString::fromGuestAddr(0x1013da34u));
    child->setDynamicParamImpl<0x02819cccu>(detail::ptrOf(mAimTargetPos_d), aim_key.ptr(),
                                            setter.ptr());

    botw::GuestLocal<sead::SafeString> target_key(sead::SafeString::fromGuestAddr(0x1013da28u));
    child->setDynamicParamImpl<0x02819cccu>(detail::ptrOf(mTargetPos_d), target_key.ptr(),
                                            setter.ptr());

    if (dist < static_cast<f32>(*mBorderDist_s) && target_y < static_cast<f32>(*mBorderHeight_s)) {
        botw::abi::call<void>(0x02818e6cu, this);
        return;
    }

    ksys::act::ai::ActionBase* cur = vcallGetCurrentChild();
    if (cur->callVirtual<u32>(0x2cu) != 0u || cur->callVirtual<u32>(0x24u) != 0u) {
        setFinished();
    }
}

void PriestBossEyeBeamStandAim::leave_() {}

void PriestBossEyeBeamStandAim::loadParams_() {
    getStaticParam(&mBorderDist_s, "BorderDist");
    getStaticParam(&mBorderHeight_s, "BorderHeight");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAimTargetPos_d, "AimTargetPos");
}

BOTW_EXPORT(0x02819e60, &PriestBossEyeBeamStandAim::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02818db0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02818e04, &PriestBossEyeBeamStandAim::init_);
BOTW_EXPORT(0x02818fe8, &PriestBossEyeBeamStandAim::calc_);
BOTW_EXPORT(0x0281946c, &PriestBossEyeBeamStandAim::leave_);
BOTW_EXPORT(0x02819470, &PriestBossEyeBeamStandAim::loadParams_);

} // namespace uking::ai

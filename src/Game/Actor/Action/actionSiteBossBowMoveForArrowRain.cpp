// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossBowMoveForArrowRain.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include "math/seadVector.h"

namespace uking::action {

bool SiteBossBowMoveForArrowRain::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6d0u, 0x1048a6ccu, 0x100a0828u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a0818u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a0808u>>(type);
}

bool SiteBossBowMoveForArrowRain::init_(sead::Heap* heap) { return true; }

void SiteBossBowMoveForArrowRain::loadParams_() {
    getStaticParam(&mFirstMoveSpeed_s, "FirstMoveSpeed");
    getStaticParam(&mFirstAccelFrame_s, "FirstAccelFrame");
    getStaticParam(&mSecondMoveSpeed_s, "SecondMoveSpeed");
    getStaticParam(&mSecondAccelFrame_s, "SecondAccelFrame");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mMoveTarget_s, "MoveTarget");
}

void SiteBossBowMoveForArrowRain::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344ae90u, res_1, detail::globalPtr(0x10549dd0u));
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

void SiteBossBowMoveForArrowRain::calc_() {
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x3c), 1.0f);
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x40), -1.0f);

    const f32 timer2 = detail::readField<f32>(this, 0x40);
    void* ctrl = nullptr;
    if (timer2 < 0.0f ||
        (ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) == nullptr) {
        detail::setFailed(this);
        return;
    }

    const void* actor = detail::ptrOf(mActor);
    const f32 px = detail::readField<f32>(actor, 0x204);
    const f32 py = detail::readField<f32>(actor, 0x214);
    const f32 pz = detail::readField<f32>(actor, 0x224);

    const f32 tx = detail::readField<f32>(this, 0x30);
    const f32 ty = detail::readField<f32>(this, 0x34);
    const f32 tz = detail::readField<f32>(this, 0x38);

    const f32 dx = tx - px;
    const f32 dy = ty - py;
    const f32 dz = tz - pz;
    const f32 dist_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));

    f32 dist = dist_sq;
    f32 dir_x = dx;
    f32 dir_y = dy;
    f32 dir_z = dz;
    if (dist_sq > 0.0f) {
        const f32 inv = detail::invSqrt(dist_sq);
        dist = dist_sq * inv;
        dir_x = dx * inv;
        dir_y = dy * inv;
        dir_z = dz * inv;
    }

    f32 cur_speed = detail::readField<f32>(this, 0x2c);
    if (dist < cur_speed) {
        botw::abi::call<void>(0x0344b168u, ctrl, detail::fieldPtr(this, 0x30));
        detail::setFinished(this);
        return;
    }

    const f32 timer1 = detail::readField<f32>(this, 0x3c);
    const f32 first_accel = static_cast<f32>(*detail::ptrOf(mFirstAccelFrame_s));
    if (timer1 < first_accel) {
        if (first_accel > 0.0f) {
            const f32 first_speed = static_cast<f32>(*detail::ptrOf(mFirstMoveSpeed_s));
            botw::abi::call<void>(0x02034490u, detail::fieldPtr(this, 0x2c), first_speed,
                                  first_speed / first_accel);
            cur_speed = detail::readField<f32>(this, 0x2c);
        }
    } else {
        const f32 second_accel = static_cast<f32>(*detail::ptrOf(mSecondAccelFrame_s));
        if (timer1 < first_accel + second_accel) {
            if (second_accel > 0.0f) {
                const f32 second_speed = static_cast<f32>(*detail::ptrOf(mSecondMoveSpeed_s));
                botw::abi::call<void>(0x02034490u, detail::fieldPtr(this, 0x2c), second_speed,
                                      second_speed / second_accel);
                cur_speed = detail::readField<f32>(this, 0x2c);
            }
        } else if (dist < cur_speed * 8.0f) {
            const f32 target_speed = static_cast<f32>(*detail::ptrOf(mFirstMoveSpeed_s));
            const f32 diff = target_speed - cur_speed;
            const f32 abs_diff = std::fabs(diff);
            constexpr f32 kMinStep = 0.009999999776482582f;
            constexpr f32 kRate = 0.33000001311302185f;
            const f32 max_step = cur_speed * 0.5f;
            if (!(abs_diff > kMinStep)) {
                cur_speed = target_speed;
            } else {
                const f32 step = abs_diff * kRate;
                if (step > max_step) {
                    cur_speed = diff < 0.0f ? cur_speed - max_step : cur_speed + max_step;
                } else if (step < kMinStep) {
                    cur_speed += diff >= 0.0f ? kMinStep : -kMinStep;
                } else {
                    cur_speed = std::fmaf(diff, kRate, cur_speed);
                }
            }
            detail::writeField<f32>(this, 0x2c, cur_speed);
        } else {
            cur_speed = static_cast<f32>(*detail::ptrOf(mSecondMoveSpeed_s));
            detail::writeField<f32>(this, 0x2c, cur_speed);
        }
    }

    botw::GuestLocal<sead::Vector3f> next_pos{};
    next_pos->x = px + dir_x * cur_speed;
    next_pos->y = py + dir_y * cur_speed;
    next_pos->z = pz + dir_z * cur_speed;
    botw::abi::call<void>(0x0344b168u, ctrl, next_pos.ptr());
}

BOTW_EXPORT(0x023bf28c, &SiteBossBowMoveForArrowRain::calc_);
BOTW_EXPORT(0x023bf618, &SiteBossBowMoveForArrowRain::leave_);
BOTW_EXPORT(0x023bf85c, &SiteBossBowMoveForArrowRain::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023bf094, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023bf0e8, &SiteBossBowMoveForArrowRain::init_);
BOTW_EXPORT(0x023bf674, &SiteBossBowMoveForArrowRain::loadParams_);

} // namespace uking::action

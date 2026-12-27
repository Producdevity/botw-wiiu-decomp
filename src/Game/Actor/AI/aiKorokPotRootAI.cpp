// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKorokPotRootAI.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

KorokPotRootAI* KorokPotRootAI::construct(KorokPotRootAI* self, const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<KorokPotRootAI*>(kOperatorNew, 0x68u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x101188b4u);
    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u32>(self, 0x28, 0u);
    detail::writeField<u32>(self, 0x2c, 0u);
    for (u32 i = 0; i < 12u; ++i) {
        detail::writeField<u32>(self, static_cast<s32>(0x30u + i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }
    detail::writeField<u8>(self, 0x61, 0u);
    detail::writeField<f32>(self, 0x64, detail::readGlobal<f32>(0x1011884cu));
    detail::writeField<u8>(self, 0x60, 1u);
    return self;
}

bool KorokPotRootAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c804u, 0x1048c808u, 0x1011883cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011882cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011881cu>>(type);
}

bool KorokPotRootAI::init_(sead::Heap* heap) { return true; }

void KorokPotRootAI::leave_() {}

void KorokPotRootAI::loadParams_() {
    getStaticParam(&mCrayLaunchSpeedRate_s, "CrayLaunchSpeedRate");
    getStaticParam(&mCrayLaunchAngularSpeed_s, "CrayLaunchAngularSpeed");
    getMapUnitParam(&mCrayLaunchSpeed_m, "CrayLaunchSpeed");
    getMapUnitParam(&mIsCrayShot_m, "IsCrayShot");
}

void KorokPotRootAI::calc_() {
    if (!detail::readBool(*detail::ptrOf(mIsCrayShot_m))) {
        void* const obj = botw::abi::call<void*>(0x02b62bc8u, detail::ptrOf(mActor));
        if (obj == nullptr)
            return;
        const s32 state = detail::vcallAt<s32>(obj, 0x1c, 0x44);
        detail::vcallAt<u32>(obj, 0x1c, 0x3c);
        if (state == 0x1f || state == 0x1e)
            botw::abi::call<void>(0x0339a080u, detail::ptrOf(mActor));
        return;
    }

    if (mFlag60 == 0u) {
        if (botw::abi::call<u32>(0x0339a0d0u, detail::ptrOf(mActor)) != 0u) {
            void* const actor = detail::ptrOf(mActor);
            void* const body1 = detail::readPtr(actor, 0xf4);
            void* const body2 = detail::readPtr(actor, 0xf8);
            if (body1 != nullptr && body2 != nullptr) {
                botw::abi::call<void>(0x03487920u, body1);
                detail::writeField<u32>(body1, 0x50, detail::readField<u32>(body1, 0x50) | 0x200u);
                botw::abi::call<void>(0x03487920u, body2);
                detail::writeField<u32>(body2, 0x50, detail::readField<u32>(body2, 0x50) | 0x200u);
                botw::abi::call<void>(0x0348d10cu, body1, 0u);
                detail::writeField<u32>(this, 0x64, detail::readGlobal<u32>(0x10463268u));
            }
            mFlag60 = 1u;
            return;
        }

        void* const obj = botw::abi::call<void*>(0x02b62bc8u, detail::ptrOf(mActor));
        if (obj == nullptr)
            return;
        const s32 state = detail::vcallAt<s32>(obj, 0x1c, 0x44);
        const u32 kind = detail::vcallAt<u32>(obj, 0x1c, 0x3c);
        if (kind < 5u) {
            if (state != 0x1f && state != 0x1e) {
                mFlag61 = 1u;
                return;
            }
            botw::abi::call<void>(0x0339a080u, detail::ptrOf(mActor));
            return;
        }
        if ((state == 0x1f || state == 0x1e) && kind == 6u)
            botw::abi::call<void>(0x0339a080u, detail::ptrOf(mActor));
        return;
    }

    const f32 timer_min = detail::readGlobal<f32>(0x1011884cu);
    const f32 rate_end = detail::readGlobal<f32>(0x1011885cu);
    const f32 step = detail::readGlobal<f32>(0x10118858u);
    const f32 cur_timer = static_cast<f32>(mTimer64);
    if (cur_timer > timer_min) {
        const f32 next_timer = static_cast<f32>(cur_timer - step);
        mTimer64 = next_timer;
        if (next_timer > timer_min) {
            const f32 inv_max = detail::readGlobal<f32>(0x104df6c8u);
            botw::abi::call<void>(0x037b13acu, detail::ptrOf(mActor),
                                  static_cast<f32>(inv_max * next_timer));
        } else {
            botw::abi::call<void>(0x037b13acu, detail::ptrOf(mActor), step);
            void* const actor = detail::ptrOf(mActor);
            if (void* const body1 = detail::readPtr(actor, 0xf4); body1 != nullptr) {
                detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) | 0x20u);
                botw::abi::call<void>(0x03489294u, body1, 2u);
                botw::abi::call<void>(0x03489708u, body1, detail::globalPtr(0x10549dd0u), rate_end);
                botw::abi::call<void>(0x03486cd4u, body1, mMtx30, 1u);
            }
        }
    }

    if (botw::abi::call<u32>(0x0339a0d0u, detail::ptrOf(mActor)) != 0u)
        return;

    void* const actor = detail::ptrOf(mActor);
    void* const body1 = detail::readPtr(actor, 0xf4);
    void* const body2 = detail::readPtr(actor, 0xf8);
    if (body1 != nullptr && body2 != nullptr) {
        botw::abi::call<void>(0x03489708u, body1, detail::globalPtr(0x10549dd0u), rate_end);
        botw::abi::call<void>(0x03489868u, body1, detail::globalPtr(0x10549dd0u), rate_end);
        void* const cur_actor = detail::ptrOf(mActor);
        detail::writeField<u32>(cur_actor, 0x364,
                                detail::readField<u32>(cur_actor, 0x364) & ~0x20u);
        botw::abi::call<void>(0x0348799cu, body1);
        detail::writeField<u32>(body1, 0x50, detail::readField<u32>(body1, 0x50) & ~0x200u);
        botw::abi::call<void>(0x0348799cu, body2);
        detail::writeField<u32>(body2, 0x50, detail::readField<u32>(body2, 0x50) & ~0x200u);
        botw::abi::call<void>(0x0348d10cu, body1, 1u);
        botw::abi::call<void>(0x03489294u, body1, 0u);

        const f32 launch_speed = static_cast<f32>(*detail::ptrOf(mCrayLaunchSpeed_m));
        const f32 vx = static_cast<f32>(static_cast<f32>(mMtx30[1]) * launch_speed);
        const f32 vy = static_cast<f32>(static_cast<f32>(mMtx30[5]) * launch_speed);
        const f32 vz = static_cast<f32>(static_cast<f32>(mMtx30[9]) * launch_speed);
        const f32 speed_rate = static_cast<f32>(*detail::ptrOf(mCrayLaunchSpeedRate_s));
        botw::GuestLocal<sead::Vector3f> vel{};
        vel->x = static_cast<f32>(vx * speed_rate);
        vel->y = static_cast<f32>(vy * speed_rate);
        vel->z = static_cast<f32>(vz * speed_rate);
        botw::abi::call<void>(0x0348ca28u, body1, vel.ptr());

        auto next_ang = [&]() -> f32 {
            const f32 ang = static_cast<f32>(*detail::ptrOf(mCrayLaunchAngularSpeed_s));
            const f32 neg_ang = -ang;
            const f32 span = static_cast<f32>(ang - neg_ang);
            const u32 rnd = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
            const f32 unit = static_cast<f32>(std::bit_cast<f32>((rnd >> 9u) | 0x3f800000u) - step);
            return std::fmaf(unit, span, neg_ang);
        };
        const f32 ax = next_ang();
        const f32 ay = next_ang();
        const f32 az = next_ang();
        botw::GuestLocal<sead::Vector3f> ang_vel{};
        ang_vel->x = ax;
        ang_vel->y = ay;
        ang_vel->z = az;
        botw::abi::call<void>(0x03489868u, body1, ang_vel.ptr(), rate_end);
    }
    mFlag60 = 0u;
}

BOTW_EXPORT(0x026ed69c, &KorokPotRootAI::construct);
BOTW_EXPORT(0x026ee1c8, &KorokPotRootAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026ed768, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026ed7bc, &KorokPotRootAI::init_);
BOTW_EXPORT(0x026ed84c, &KorokPotRootAI::calc_);
BOTW_EXPORT(0x026ede44, &KorokPotRootAI::leave_);
BOTW_EXPORT(0x026ede48, &KorokPotRootAI::loadParams_);

} // namespace uking::ai

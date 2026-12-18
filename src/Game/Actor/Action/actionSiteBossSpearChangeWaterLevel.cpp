// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSpearChangeWaterLevel.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include "math/seadVector.h"

namespace uking::action {

namespace {

struct Matrix34Buf {
    be<f32> m[12]{};
};

struct SafeStringBuf {
    gptr<const char> mStringTop{};
    be<u32> mVtable{};
};
BOTW_CHECK_SIZE(SafeStringBuf, 0x08);

using detail::getWorldDelta;
using detail::rsqrtFast;

[[maybe_unused]] void* castSiteBoss(void* actor) {
    if (detail::readGlobal<u32>(0x10487aa4u) == 0u) {
        detail::writeGlobal<u32>(0x10487aa0u, 0x100a42ccu);
        detail::writeGlobal<u32>(0x10487aa4u, 1u);
    }
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x10487aa0u)) != 0u) {
        return actor;
    }
    return nullptr;
}

} // namespace

void SiteBossSpearChangeWaterLevel::calc_() {
    botw::GuestLocal<SafeStringBuf> empty_str{};
    empty_str->mStringTop = detail::globalPtr<const char>(0x10263a00u);
    empty_str->mVtable = 0x10263910u;

    if (botw::abi::call<u32>(0x02953354u, detail::ptrOf(mActor), 47u, empty_str.ptr(), 0u, 0u) !=
        0u) {
        botw::GuestLocal<sead::Vector3f> pos{};
        botw::abi::call<void>(0x0379864cu, detail::ptrOf(mActor), pos.ptr());
        if (void* boss = castSiteBoss(detail::ptrOf(mActor)); boss != nullptr)
            botw::abi::call<void>(0x02488000u, boss, 17u, 1u);

        detail::writeField<f32>(this, 0x20, static_cast<f32>(pos->x));
        detail::writeField<f32>(this, 0x24, static_cast<f32>(pos->y) + 3.0f);
        detail::writeField<f32>(this, 0x28, static_cast<f32>(pos->z));

        botw::GuestLocal<Matrix34Buf> mtx{};
        botw::abi::call<void>(0x037985e0u, detail::ptrOf(mActor), mtx.ptr());
        mtx->m[3] = detail::readField<f32>(this, 0x20);
        mtx->m[7] = detail::readField<f32>(this, 0x24);
        mtx->m[11] = detail::readField<f32>(this, 0x28);
        botw::abi::call<void>(0x037986e4u, detail::ptrOf(mActor), mtx.ptr());
    }

    if (botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 57u, empty_str.ptr(), 0u, 0u) !=
        0u) {
        if (void* boss = castSiteBoss(detail::ptrOf(mActor)); boss != nullptr) {
            if (detail::readBool(*detail::ptrOf(mIsSignalOn_s))) {
                botw::abi::call<void>(0x0339a080u, detail::ptrOf(mActor));
                detail::writeField<u32>(boss, 0xf00, detail::readField<u32>(boss, 0xf00) | 0x1000u);
            } else {
                botw::abi::call<void>(0x0339a0c4u, detail::ptrOf(mActor));
                detail::writeField<u32>(boss, 0xf00,
                                        detail::readField<u32>(boss, 0xf00) & ~0x1000u);
            }
        }
    }

    u32 arrived_or_timeout = 0u;
    void* motion_acc = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    bool checked_timer = false;
    bool as_finished = false;

    if (motion_acc != nullptr) {
        void* actor = detail::ptrOf(mActor);
        const f32 ax = detail::readField<f32>(actor, 0x204);
        const f32 ay = detail::readField<f32>(actor, 0x214);
        const f32 az = detail::readField<f32>(actor, 0x224);
        const f32 target_y = detail::readField<f32>(this, 0x24);
        constexpr f32 kMinSpeed = 0.009999999776482582f;
        if (std::fabs(ay - target_y) < kMinSpeed) {
            botw::abi::call<void>(0x0344ae90u, motion_acc, detail::globalPtr(0x10549dd0u));
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x2c));
            arrived_or_timeout = 1u;
            as_finished = (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u);
            checked_timer = true;
        } else {
            f32 dx = detail::readField<f32>(this, 0x20) - ax;
            f32 dy = detail::readField<f32>(this, 0x24) - ay;
            f32 dz = detail::readField<f32>(this, 0x28) - az;
            f32 dist = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
            if (dist > 0.0f) {
                const f32 inv = rsqrtFast(dist);
                dx *= inv;
                dy *= inv;
                dz *= inv;
                dist = dist * inv;
            }

            botw::GuestLocal<sead::Vector3f> cur_vel{};
            botw::abi::call<void>(0x0344a890u, motion_acc, cur_vel.ptr());
            const f32 vx = static_cast<f32>(cur_vel->x);
            const f32 vy = static_cast<f32>(cur_vel->y);
            const f32 vz = static_cast<f32>(cur_vel->z);
            f32 cur_spd = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
            if (cur_spd > 0.0f) {
                const f32 inv = rsqrtFast(cur_spd);
                cur_spd = cur_spd * inv;
            }

            const f32 dt = getWorldDelta();
            const f32 rate = 1.0f - botw::abi::call<f32>(0x0421067cu, 0.8999999761581421f, dt);
            f32 spd = std::fmaf(dist - cur_spd, rate, cur_spd);
            spd = (kMinSpeed - spd >= 0.0f) ? kMinSpeed : spd;

            botw::GuestLocal<sead::Vector3f> new_vel{};
            new_vel->x = dx * spd;
            new_vel->y = dy * spd;
            new_vel->z = dz * spd;
            botw::abi::call<void>(0x0344ae90u, motion_acc, new_vel.ptr());
        }
    }

    if (!checked_timer) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x2c));
        if (!(detail::readField<f32>(this, 0x2c) > 1.1920928955078125e-07f))
            arrived_or_timeout |= 1u;
        as_finished = (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u);
    }

    if (as_finished) {
        detail::writeField<u8>(this, 0x1c, 1u);
        if (void* boss = castSiteBoss(detail::ptrOf(mActor)); boss != nullptr)
            botw::abi::call<void>(0x02488000u, boss, 17u, 1u);
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100a4300u), 0u, 0u, 0u, -1.0f);
    }

    if (detail::readField<u8>(this, 0x1c) != 0u && arrived_or_timeout != 0u)
        detail::setFinished(this);
}

bool SiteBossSpearChangeWaterLevel::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7acu, 0x1048a7a8u, 0x100a427cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a426cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a425cu>>(type);
}

bool SiteBossSpearChangeWaterLevel::init_(sead::Heap* heap) { return true; }

void SiteBossSpearChangeWaterLevel::loadParams_() {
    getStaticParam(&mIsSignalOn_s, "IsSignalOn");
    getStaticParam(&mASName_s, "ASName");
}

void SiteBossSpearChangeWaterLevel::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344ae90u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x023d91e4, &SiteBossSpearChangeWaterLevel::calc_);
BOTW_EXPORT(0x023d9758, &SiteBossSpearChangeWaterLevel::leave_);
BOTW_EXPORT(0x023d9acc, &SiteBossSpearChangeWaterLevel::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023d90c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023d9114, &SiteBossSpearChangeWaterLevel::init_);
BOTW_EXPORT(0x023d9790, &SiteBossSpearChangeWaterLevel::loadParams_);

} // namespace uking::action

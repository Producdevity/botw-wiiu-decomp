// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordThrowElectricBall.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

inline f32 invSqrtSafe(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * 0.5);
    return -std::fmaf(est_sq, x, -3.0f) * half_est;
}

struct ActorMtxPosView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX;
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY;
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ;
};
BOTW_CHECK_OFFSET(ActorMtxPosView, mPosX, 0x204);
BOTW_CHECK_OFFSET(ActorMtxPosView, mPosY, 0x214);
BOTW_CHECK_OFFSET(ActorMtxPosView, mPosZ, 0x224);

struct ElectricBallActorLink {
    gptr<void> mPool{};
    be<s32> mId{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(ElectricBallActorLink, 0x0c);

struct ElectricBallActorRef {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mPtr4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(ElectricBallActorRef, 0x0c);

struct ElectricBallBossView {
    BOTW_PAD(0x00, 0xbf0);
    u8 mSubBf0[0x10]{};
};
BOTW_CHECK_OFFSET(ElectricBallBossView, mSubBf0, 0xbf0);

} // namespace

bool SiteBossSwordThrowElectricBall::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x023e60f8u, this, heap))
        return false;
    botw::abi::call<void>(0x030b0e10u, mEffectName1, detail::globalPtr(0x100a5fd8u));
    botw::abi::call<void>(0x030b0e10u, mEffectName2, detail::globalPtr(0x100a5fe8u));
    botw::abi::call<void>(0x030b0e10u, mEffectName3, detail::globalPtr(0x100a5ff8u));
    return true;
}

void SiteBossSwordThrowElectricBall::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x023e6100u, this, params);
    const auto* actor = reinterpret_cast<const ActorMtxPosView*>(detail::ptrOf(mActor));
    const f32 ax = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosX)));
    mTargetPos.x = ax;
    const f32 ay = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosY)));
    const auto* offset = detail::ptrOf(mMoveOffset_s);
    mTargetPos.y = ay;
    const f32 az = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosZ)));
    mTargetPos.z = az;

    mTargetPos.x = static_cast<f32>(mTargetPos.x) + static_cast<f32>(offset->x);
    mTargetPos.y = static_cast<f32>(mTargetPos.y) + static_cast<f32>(offset->y);
    mTargetPos.z = az + static_cast<f32>(offset->z);

    const f32 y_scale = detail::readGlobal<f32>(0x100a6008u);
    const sead::Vector3f base_pos = *detail::ptrOf(mBaseTargetPos);
    const f32 max_y = std::fmaf(static_cast<f32>(offset->y), y_scale, static_cast<f32>(base_pos.y));
    if (static_cast<f32>(mTargetPos.y) > max_y)
        mTargetPos.y = max_y;

    mTimer = detail::readGlobal<f32>(0x100a5fd4u);
    botw::abi::call<void>(0x02b7f8a0u, mSubHelper, detail::ptrOf(mActor));
}

void SiteBossSwordThrowElectricBall::calc_() {
    botw::abi::call<void>(0x023e6178u, this);
    if (botw::abi::call<u32>(0x029534d8u, detail::ptrOf(mActor), 0x2fu, 0u, 0u, 0u) == 0u) {
        void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
        if (body == nullptr)
            return;

        botw::GuestLocal<sead::Vector3f> vel{};
        const f32 damp = detail::readGlobal<f32>(0x100a6024u);
        botw::abi::call<void>(0x0344e698u, body, vel.ptr());
        vel->x = static_cast<f32>(vel->x) * damp;
        vel->y = static_cast<f32>(vel->y) * damp;
        vel->z = static_cast<f32>(vel->z) * damp;
        botw::abi::call<void>(0x0344afc8u, body, vel.ptr());

        botw::abi::call<void>(0x0344a890u, body, vel.ptr());
        vel->x = static_cast<f32>(vel->x) * damp;
        vel->y = static_cast<f32>(vel->y) * damp;
        vel->z = static_cast<f32>(vel->z) * damp;
        botw::abi::call<void>(0x0344ae90u, body, vel.ptr());
        return;
    }

    const auto* actor = reinterpret_cast<const ActorMtxPosView*>(detail::ptrOf(mActor));
    const f32 pos_x = static_cast<f32>(actor->mPosX);
    const f32 pos_y = static_cast<f32>(actor->mPosY);
    const f32 pos_z = static_cast<f32>(actor->mPosZ);

    const f32 blend_base = detail::readGlobal<f32>(0x100a600cu);
    const f32 dt1 = detail::getWorldDelta(botw::abi::call<u32>(0x04005070u));
    const f32 pow1 = botw::abi::call<f32>(0x0421067cu, blend_base, dt1);
    const f32 one = detail::readGlobal<f32>(0x100a6010u);
    const f32 cur_timer = static_cast<f32>(mTimer);
    const f32 move_speed = static_cast<f32>(*detail::ptrOf(mMoveSpeed_s));
    const f32 next_timer = std::fmaf(move_speed - cur_timer, one - pow1, cur_timer);
    mTimer = next_timer;

    const f32 dt2 = detail::getWorldDelta(botw::abi::call<u32>(0x04005070u));
    const f32 pow2 = botw::abi::call<f32>(0x0421067cu, one - next_timer, dt2);
    const f32 interp = one - pow2;
    const f32 new_x = pos_x + (static_cast<f32>(mTargetPos.x) - pos_x) * interp;
    const f32 new_y = pos_y + (static_cast<f32>(mTargetPos.y) - pos_y) * interp;
    const f32 new_z = pos_z + (static_cast<f32>(mTargetPos.z) - pos_z) * interp;

    botw::abi::call<void>(0x02b7f998u, mSubHelper, detail::ptrOf(mActor));

    const auto* base_target = detail::ptrOf(mBaseTargetPos);
    const f32 dx = static_cast<f32>(base_target->x) - new_x;
    const f32 dy = static_cast<f32>(base_target->y) - new_y;
    const f32 dz = static_cast<f32>(base_target->z) - new_z;
    botw::GuestLocal<sead::Vector3f> dir{};
    dir->x = dx;
    dir->y = dy;
    dir->z = dz;

    const f32 zero_f = detail::readGlobal<f32>(0x100a5fd4u);
    const f32 sq_len = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (sq_len > zero_f) {
        const f32 inv_len = invSqrtSafe(sq_len);
        dir->x = dx * inv_len;
        dir->y = dy * inv_len;
        dir->z = dz * inv_len;
    }

    botw::abi::call<void>(0x02b7fe28u, mSubHelper, dir.ptr(), detail::globalPtr(0x10549de8u), 1u,
                          detail::readGlobal<f32>(0x100a601cu),
                          detail::readGlobal<f32>(0x100a6020u), zero_f);

    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr)
        return;

    botw::GuestLocal<std::array<std::array<be<u32>, 4>, 3>> mtx{};
    for (s32 row = 0; row < 3; ++row) {
        const s32 src_off = row * 12;
        (*mtx)[row][0] = detail::readField<u32>(mSubHelper, src_off + 0);
        (*mtx)[row][1] = detail::readField<u32>(mSubHelper, src_off + 4);
        (*mtx)[row][2] = detail::readField<u32>(mSubHelper, src_off + 8);
    }
    (*mtx)[0][3] = std::bit_cast<u32>(new_x);
    (*mtx)[1][3] = std::bit_cast<u32>(new_y);
    (*mtx)[2][3] = std::bit_cast<u32>(new_z);
    botw::abi::call<void>(0x0344b07cu, body, mtx.ptr());
}

void SiteBossSwordThrowElectricBall::leave_() {
    botw::abi::call<void>(0x023e6230u, this);
    if (botw::abi::call<u32>(0x030ea31cu, this) == 0u)
        return;

    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x100a5fc4u);
    }
    auto* boss = reinterpret_cast<ElectricBallBossView*>(detail::ptrOf(mActor));
    if (boss == nullptr ||
        detail::vcallAt<u32>(boss, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) == 0u) {
        return;
    }

    for (u32 i = 0; i < 3u; ++i) {
        botw::GuestLocal<ElectricBallActorRef> ref{};
        const auto* link = botw::abi::call<const ElectricBallActorLink*>(0x031271f0u, boss->mSubBf0,
                                                                         mEffectName1 + i * 0x2cu);
        if (static_cast<s32>(link->mId) != -1) {
            void* lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link->mPool));
            void* obj =
                botw::abi::call<void*>(0x0378d8dcu, detail::ptrOf(link->mPool),
                                       static_cast<s32>(link->mId), static_cast<u8>(link->mFlag8));
            if (obj != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x100a5f94u);
                }
                if (detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
                    obj = nullptr;
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), obj);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        } else {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        }

        if (detail::ptrOf(ref->mPtr4) != nullptr &&
            botw::abi::call<u32>(0x030e0facu, ref.ptr()) != 0u) {
            botw::abi::call<void>(0x030e0bd0u, ref.ptr(), 0u);
        }
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }
}

bool SiteBossSwordThrowElectricBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a81cu, 0x1048a818u, 0x100a5f1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a814u, 0x1048a810u, 0x100a5f0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a5efcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a5eecu>>(type);
}

void SiteBossSwordThrowElectricBall::loadParams_() {
    botw::abi::call<void>(0x023e6234u, this);
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mMoveOffset_s, "MoveOffset");
}

bool SiteBossSwordThrowElectricBall::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x023e4920, &SiteBossSwordThrowElectricBall::init_);
BOTW_EXPORT(0x023e49ac, &SiteBossSwordThrowElectricBall::enter_);
BOTW_EXPORT(0x023e4a6c, &SiteBossSwordThrowElectricBall::calc_);
BOTW_EXPORT(0x023e4dfc, &SiteBossSwordThrowElectricBall::leave_);
BOTW_EXPORT(0x023e5458, &SiteBossSwordThrowElectricBall::isFinished);
BOTW_EXPORT(0x023e4fe4, &SiteBossSwordThrowElectricBall::loadParams_);
BOTW_EXPORT(0x023e546c, &SiteBossSwordThrowElectricBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordThrowElectricBall.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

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
BOTW_EXPORT(0x023e4dfc, &SiteBossSwordThrowElectricBall::leave_);
BOTW_EXPORT(0x023e5458, &SiteBossSwordThrowElectricBall::isFinished);
BOTW_EXPORT(0x023e4fe4, &SiteBossSwordThrowElectricBall::loadParams_);
BOTW_EXPORT(0x023e546c, &SiteBossSwordThrowElectricBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

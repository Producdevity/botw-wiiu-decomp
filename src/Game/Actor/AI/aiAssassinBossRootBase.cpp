// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossRootBase.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x100cf1d0u>;

struct ActorFlagsView {
    BOTW_PAD(0x00, 0x364);
    be<u32> flags{};
    BOTW_PAD(0x368, 0x6b0);
    be<s32> mode{};
};
BOTW_CHECK_OFFSET(ActorFlagsView, flags, 0x364);
BOTW_CHECK_OFFSET(ActorFlagsView, mode, 0xa18);

struct PhysicsView {
    BOTW_PAD(0x00, 0xe8);
    be<u32> flags{};
};
BOTW_CHECK_OFFSET(PhysicsView, flags, 0xe8);

struct ActorRefLocal {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(ActorRefLocal, 0x0c);

} // namespace

void AssassinBossRootBase::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mChangeModeLifeRatio_s, "ChangeModeLifeRatio");
    getStaticParam(&mRockBallDamage_s, "RockBallDamage");
}

bool AssassinBossRootBase::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025e7548u, this, heap);
}

void AssassinBossRootBase::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025e754cu, this, params);
    if (botw::abi::call<u32>(0x030ea2f4u, this) != 0) {
        mActorLinkA.mFlag = 0;
        botw::abi::call<void>(0x0378da14u, &mActorLinkA);
        virtualCall<void>(&mActorLinkA, 0x20u, 2);

        mActorLinkB.mFlag = 0;
        botw::abi::call<void>(0x0378da14u, &mActorLinkB);
        virtualCall<void>(&mActorLinkB, 0x20u, 2);
    }

    auto* actor = reinterpret_cast<ActorFlagsView*>(rawPtr(mActor));
    actor->flags = static_cast<u32>(actor->flags) | 0x02000000u;

    botw::GuestLocal<ActorRefLocal> targetRef;
    targetRef->ptr4 = 0;
    targetRef->flag0 = 0;
    targetRef->flag8 = 0;
    botw::abi::call<void>(0x02d41c94u, targetRef.ptr());
    void* argA = botw::abi::call<void*>(0x02d41258u, targetRef.ptr());
    void* argB = botw::abi::call<void*>(0x02b62ba8u, argA);
    void* argC = botw::abi::call<void*>(0x030e3a9cu, targetRef.ptr());
    void* argD = botw::abi::call<void*>(0x030e3b74u, targetRef.ptr());
    botw::abi::call<void>(0x0294e1d0u, rawPtr(mActor), argB, argC, argD);

    auto* enemy = dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xe8u);
    if (enemy != nullptr)
        reinterpret_cast<ActorFlagsView*>(enemy)->mode = 4;

    mActorLinkA.mFlag = 0;
    botw::abi::call<void>(0x0378da14u, &mActorLinkA);
    virtualCall<void>(&mActorLinkA, 0x20u, 2);

    mActorLinkB.mFlag = 0;
    botw::abi::call<void>(0x0378da14u, &mActorLinkB);
    virtualCall<void>(&mActorLinkB, 0x20u, 2);

    const u32 guard = mField1a4;
    mTimer = 10.0f;
    if (guard == 0) {
        mRockBallDamageCached = *rawPtr(mRockBallDamage_s);
        botw::abi::call<void>(0x0294f720u, rawPtr(mActor), 2, &mField19c);
    }

    auto* phys = botw::abi::call<PhysicsView*>(0x037966a8u, rawPtr(mActor));
    if (phys != nullptr)
        phys->flags = static_cast<u32>(phys->flags) | 0xc00u;

    botw::abi::call<void>(0x031f9d70u, targetRef.ptr(), 2);
}

bool AssassinBossRootBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b438u, 0x1048b43cu, 0x100cf170u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100cf108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cf0f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cf080u>>(type);
}

BOTW_EXPORT(0x024f6a10, &AssassinBossRootBase::loadParams_);

BOTW_EXPORT(0x024f5ed4, &AssassinBossRootBase::init_);
BOTW_EXPORT(0x024f5ed8, &AssassinBossRootBase::enter_);
BOTW_EXPORT(0x024f7de4, &AssassinBossRootBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

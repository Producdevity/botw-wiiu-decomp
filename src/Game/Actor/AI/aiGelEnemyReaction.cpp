#include "Game/Actor/AI/aiGelEnemyReaction.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct GelActorVtableView {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mVtable;
};
BOTW_CHECK_OFFSET(GelActorVtableView, mVtable, 0xe8);

const char* guestCString(u32 addr, const char* fallback) {
#if BOTW_GUEST_LAYOUT
    (void)fallback;
    return botw::guest_to_host<const char>(addr);
#else
    (void)addr;
    return fallback;
#endif
}

struct GelEnemyFlagView {
    BOTW_PAD(0x00, 0xfb8);
    u8 mFlagsFB8{};
};
BOTW_CHECK_OFFSET(GelEnemyFlagView, mFlagsFB8, 0xfb8);

struct GelActorPosView {
    BOTW_PAD(0x00, 0x1f8);
    u8 mPos1F8[0x0c]{};
    BOTW_PAD(0x204, 0x9ec);
    u8 mLinkBaseBF0[0x10]{};
};
BOTW_CHECK_OFFSET(GelActorPosView, mPos1F8, 0x1f8);
BOTW_CHECK_OFFSET(GelActorPosView, mLinkBaseBF0, 0xbf0);

struct GelActorLinkEntry {
    gptr<void> mMgr{};
    be<s32> mIndex{};
    u8 mFlag{};
    u8 mPad[3]{};
};
BOTW_CHECK_SIZE(GelActorLinkEntry, 0x0c);

struct GelActorRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(GelActorRef, 0x0c);

struct GelVec3f {
    be<f32> x{};
    be<f32> y{};
    be<f32> z{};
};
BOTW_CHECK_SIZE(GelVec3f, 0x0c);

} // namespace

void GelEnemyReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025a1ce8u, this, params);

    using GelEnemyType = sead::RuntimeTypeInfo::TypeNode<0x10486b28u, 0x10486b24u, 0x100ffaf0u>;
    if (auto* gel = dynamicCast<GelEnemyType>(rawPtr(mActor), 0xe8u)) {
        auto* view = reinterpret_cast<GelEnemyFlagView*>(gel);
        view->mFlagsFB8 |= 1u;
    }

    if (vcallSelf<s32, 0x12cu>(this) == 0)
        return;

    using EnemyType = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x100ffae0u>;
    auto* enemy = dynamicCast<EnemyType>(rawPtr(mActor), 0xe8u);
    if (!enemy)
        return;

    auto* enemyView = reinterpret_cast<GelActorPosView*>(enemy);
    botw::GuestLocal<sead::SafeString> linkKey(sead::SafeString::fromGuestAddr(0x100ffb08u));
    auto* link =
        botw::abi::call<GelActorLinkEntry*>(0x031271f0u, enemyView->mLinkBaseBF0, linkKey.ptr());
    if (botw::abi::call<s32>(0x0378da88u, link) == 0)
        return;

    botw::GuestLocal<GelActorRef> ref;
    ref->mFlag0 = 0u;
    ref->mActor = nullptr;
    ref->mFlag8 = 0u;

    if (static_cast<s32>(link->mIndex) != -1) {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mMgr));
        void* targetRaw =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mMgr), static_cast<s32>(link->mIndex),
                                   static_cast<u32>(link->mFlag));
        if (targetRaw != nullptr) {
            using ActorType =
                sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100ffab0u>;
            void* target = dynamicCast<ActorType>(targetRaw, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    } else {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), static_cast<void*>(nullptr));
    }

    botw::GuestLocal<GelVec3f> offset;
    offset->x = 0.0f;
    offset->y = 0.2f;
    offset->z = 0.0f;
    auto* actorView = reinterpret_cast<GelActorPosView*>(rawPtr(mActor));
    botw::abi::call<void>(0x030e0e24u, ref.ptr(), actorView->mPos1F8, offset.ptr(), 0, 0, 0, 0, -1);
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2);
}

void GelEnemyReaction::calc_() {
    auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (vcallSelf<s32, 0x2cu>(child) == 0 && vcallSelf<s32, 0x24u>(child) == 0) {
        vcallSelf<void, 0x34u>(child);
        botw::abi::call<void>(0x025a0444u, this);
        return;
    }

    const u32 handle = botw::abi::call<u32>(0x02b17090u, static_cast<ksys::act::Actor*>(mActor));
    bool shouldChange = false;
    if (handle != 0u) {
#if BOTW_GUEST_LAYOUT
        auto* actor = reinterpret_cast<GelActorVtableView*>(static_cast<ksys::act::Actor*>(mActor));
        const u32 fn = *botw::guest_to_host<be<u32>>(static_cast<u32>(actor->mVtable) + 0x30cu);
        const u32 val = botw::abi::call<u32>(fn, actor);
#else
        const u32 val = 0u;
#endif
        botw::GuestLocal<be<u32>> h;
        *h = handle;
        if (botw::abi::call<s32>(0x02b17410u, h.ptr(), val) == 0) {
            botw::GuestLocal<sead::SafeString> k1(sead::SafeString::fromGuestAddr(0x100ffb1cu));
            if (botw::abi::call<s32>(0x037b82e8u, this, k1.ptr()) == 0) {
                botw::GuestLocal<sead::SafeString> k2(sead::SafeString::fromGuestAddr(0x100ffb14u));
                if (botw::abi::call<s32>(0x037b82e8u, this, k2.ptr()) == 0)
                    shouldChange = true;
            }
        }
    }

    if (shouldChange) {
        botw::abi::call<void>(0x037b8284u, this, guestCString(0x100ffb1cu, "Wait"),
                              static_cast<ksys::act::ai::InlineParamPack*>(nullptr));
    } else {
        botw::abi::call<void>(0x025a0444u, this);
    }
}

bool GelEnemyReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c1a8u, 0x1048c1acu, 0x100ffaa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x100ffa90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ffa80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ffa70u>>(type);
}

void GelEnemyReaction::leave_() {
    struct GelEnemyView {
        BOTW_PAD(0x00, 0xfb8);
        u8 mFlagsFB8{};
    };
    BOTW_CHECK_OFFSET(GelEnemyView, mFlagsFB8, 0xfb8);
    using GelEnemyType = sead::RuntimeTypeInfo::TypeNode<0x10486b28u, 0x10486b24u, 0x100ffaf0u>;
    if (auto* gel = dynamicCast<GelEnemyType>(rawPtr(mActor), 0xe8u)) {
        auto* view = reinterpret_cast<GelEnemyView*>(gel);
        view->mFlagsFB8 &= static_cast<u8>(~1u);
    }
    botw::abi::call<void>(0x025a1dd8u, this);
}

void GelEnemyReaction::loadParams_() { botw::abi::call<void>(0x025a1c34u, this); }

BOTW_EXPORT(0x0264ccc0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0264d4ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0264d4e8, &aiPostLeave);
BOTW_EXPORT(0x0264d4f4, &GelEnemyReaction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0264cc5c, (&constructAiZero<GelEnemyReaction, 0x025a0360u, 0x100ffb50u, 0x0u>));
BOTW_EXPORT(0x0264cd1c, &GelEnemyReaction::enter_);
BOTW_EXPORT(0x0264cf98, &GelEnemyReaction::calc_);
BOTW_EXPORT(0x0264d120, &GelEnemyReaction::leave_);
BOTW_EXPORT(0x0264d1c0, &GelEnemyReaction::loadParams_);

} // namespace uking::ai

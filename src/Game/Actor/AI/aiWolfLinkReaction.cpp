#include "Game/Actor/AI/aiWolfLinkReaction.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct WolfLinkActorView {
    BOTW_PAD(0x00, 0x364);
    be<u32> mFlags364{};
};
BOTW_CHECK_OFFSET(WolfLinkActorView, mFlags364, 0x364);

bool isCurrentChildGuest(ksys::act::ai::Ai* ai, u32 strAddr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(strAddr));
    return botw::abi::call<s32>(0x037b82e8u, ai, key.ptr()) != 0;
}

} // namespace

void WolfLinkReaction::calc_() {
    if (mFlag20 != 0u) {
        const bool isDamage =
            isCurrentChildGuest(this, 0x101764d0u) || isCurrentChildGuest(this, 0x101764e0u) ||
            isCurrentChildGuest(this, 0x101764b0u) || isCurrentChildGuest(this, 0x101764b8u) ||
            isCurrentChildGuest(this, 0x101764c0u) || isCurrentChildGuest(this, 0x101764c8u);
        if (isDamage) {
            botw::abi::call<void>(0x024b8160u, rawPtr(mField24), 1, 1);
            botw::abi::call<void>(0x030e9a40u, this, 0);
        }
    }

    if (mFlag20 != 0u) {
        mFlag20 = 0u;
        return;
    }

    using EnemyType = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10176490u>;
    void* actorRaw = rawPtr(mActor);
    void* enemy = dynamicCast<EnemyType>(actorRaw, 0xe8u);
    void* sub = botw::abi::call<void*>(0x02b62bc8u, actorRaw);
    if (!sub || !enemy)
        return;

    const s32 state = virtualCall<s32>(sub, 0x1cu, 7);
    auto* actorView = reinterpret_cast<WolfLinkActorView*>(actorRaw);
    if ((static_cast<u32>(actorView->mFlags364) & 0x04000000u) != 0u)
        return;

    if (isCurrentChildGuest(this, 0x101764b8u)) {
        if (state == 23)
            aiChangeChildRaw(this, rodataStr<0x101764e0u>("SmallDamage"), nullptr);
        return;
    }

    if (isCurrentChildGuest(this, 0x101764c0u)) {
        if (virtualCall<s32>(enemy, 0xe8u, 150, 3) != 0)
            aiChangeChildRaw(this, rodataStr<0x101764b8u>("Freeze"), nullptr);
        return;
    }

    if (vcallSelf<s32, 0x11cu>(this) == 0)
        mFlag20 = 0u;
}

bool WolfLinkReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e378u, 0x1048e37cu, 0x101763e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101763d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101763c8u>>(type);
}

BOTW_EXPORT(0x0299a8e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0299aa04, &WolfLinkReaction::calc_);
BOTW_EXPORT(0x0299b510, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0299b54c, &aiPostLeave);
BOTW_EXPORT(0x0299b728, &WolfLinkReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

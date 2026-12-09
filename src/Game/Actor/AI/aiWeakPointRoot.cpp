// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWeakPointRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x101709dcu>;
using DamageMgrTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486510u, 0x10486254u, 0x101709acu>;
using DamageSubTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104864acu, 0x1048624cu, 0x1017099cu>;

} // namespace

bool WeakPointRoot::init_(sead::Heap* heap) {
    (void)heap;
    auto* self_bytes = static_cast<u8*>(static_cast<void*>(this));
    auto* actor_bytes = static_cast<u8*>(static_cast<void*>(rawPtr(mActor)));
    botw::abi::call<void>(0x0378dc60u, self_bytes + 0x34u, actor_bytes + 0x4B4u);
    botw::abi::call<bool>(0x0378da88u, self_bytes + 0x34u);
    fieldAt<be<u32>>(rawPtr(mActor), 0x364u) = fieldAt<be<u32>>(rawPtr(mActor), 0x364u) | 0x2000u;
    return true;
}

void WeakPointRoot::leave_() {
    if (void* ctrl = virtualCall<void*>(rawPtr(mActor), 0xE8u, 126)) {
        virtualCall<void>(ctrl, 0x1Cu, 11, static_cast<u8*>(static_cast<void*>(this)) + 0x40u);
    }
}

void WeakPointRoot::loadParams_() {
    getStaticParam(&mOwnerDamage_s, "OwnerDamage");
    getStaticParam(&mIsBreakable_s, "IsBreakable");
    getStaticParam(&mIsSyncDamage_s, "IsSyncDamage");
    getStaticParam(&mIsShowCriticalEffect_s, "IsShowCriticalEffect");
    getStaticParam(&mIsNoReaction_s, "IsNoReaction");
}

bool WeakPointRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c2bcu, 0x1048c2c0u, 0x1017094cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1017093cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10170904u>>(type);
}

BOTW_EXPORT(0x0296df0c, &WeakPointRoot::init_);
BOTW_EXPORT(0x0296ed68, &WeakPointRoot::leave_);
BOTW_EXPORT(0x0296edc0, &WeakPointRoot::loadParams_);
BOTW_EXPORT(0x0296f494, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0296f4e0, &WeakPointRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWeakPointRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x101709dcu>;
using DamageMgrTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486510u, 0x10486254u, 0x101709acu>;
using DamageSubTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104864acu, 0x1048624cu, 0x1017099cu>;

#if BOTW_GUEST_LAYOUT
void initWeakPointSlot(void* base, u32 offset, u32 vtbl) {
    u8* slot = static_cast<u8*>(base) + offset;
    fieldAt<be<u32>>(slot, 0x20u) = 0x1017096cu;
    botw::abi::call<void>(0x0378dca0u, slot);
    fieldAt<be<u32>>(slot, 0x0cu) = 0xffffffffu;
    fieldAt<be<u32>>(slot, 0x10u) = 0xffffffffu;
    fieldAt<be<u32>>(slot, 0x14u) = 0u;
    fieldAt<be<u32>>(slot, 0x18u) = 0u;
    fieldAt<u8>(slot, 0x1cu) = 0u;
    fieldAt<be<u32>>(slot, 0x20u) = vtbl;
}
#endif

} // namespace

WeakPointRoot* WeakPointRoot::construct(WeakPointRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<WeakPointRoot*>(kOperatorNew, 0xecu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10170b30u);

    for (u32 off = 0x20u; off <= 0x30u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x34u);

    for (u32 off = 0x40u; off <= 0x4cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x10170b08u;
    fieldAt<u8>(self, 0x54u) = 0u;
    fieldAt<u8>(self, 0x55u) = 0u;
    fieldAt<u8>(self, 0x58u) = 0u;
    fieldAt<u8>(self, 0x59u) = 0u;

    initWeakPointSlot(self, 0x5cu, 0x101709ecu);
    initWeakPointSlot(self, 0x80u, 0x10170a0cu);
    initWeakPointSlot(self, 0xa4u, 0x10170a2cu);
    initWeakPointSlot(self, 0xc8u, 0x10170a4cu);
    return self;
#else
    (void)arg;
    return self;
#endif
}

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

BOTW_EXPORT(0x0296da68, &WeakPointRoot::construct);
BOTW_EXPORT(0x0296df0c, &WeakPointRoot::init_);
BOTW_EXPORT(0x0296ed68, &WeakPointRoot::leave_);
BOTW_EXPORT(0x0296edc0, &WeakPointRoot::loadParams_);
BOTW_EXPORT(0x0296f494, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0296f4e0, &WeakPointRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

#include "Game/Actor/AI/aiWeaponThrowerSelector.h"

namespace uking::ai {

namespace {

struct ThrowerActorView {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mVtable;
    BOTW_PAD(0xec, 0x8b0);
    be<u32> mEquipSlotA;
    be<u32> mEquipSlotB;
    BOTW_PAD(0x9a4, 0x70);
    be<u16> mEquipFlags;
};
BOTW_CHECK_OFFSET(ThrowerActorView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(ThrowerActorView, mEquipSlotA, 0x99c);
BOTW_CHECK_OFFSET(ThrowerActorView, mEquipSlotB, 0x9a0);
BOTW_CHECK_OFFSET(ThrowerActorView, mEquipFlags, 0xa14);

bool checkActorType(const ThrowerActorView* actor,
                    const sead::RuntimeTypeInfo::Interface* typeInfo) {
#if BOTW_GUEST_LAYOUT
    const u32 fn = *botw::guest_to_host<be<u32>>(static_cast<u32>(actor->mVtable) + 0xcu);
    return botw::abi::call<bool>(fn, actor, typeInfo);
#else
    (void)actor;
    (void)typeInfo;
    return false;
#endif
}

const char* guestCString(u32 addr, const char* fallback) {
#if BOTW_GUEST_LAYOUT
    (void)fallback;
    return botw::guest_to_host<const char>(addr);
#else
    (void)addr;
    return fallback;
#endif
}

} // namespace

void WeaponThrowerSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = reinterpret_cast<ThrowerActorView*>(static_cast<ksys::act::Actor*>(mActor));
    const auto* typeInfo =
        sead::RuntimeTypeInfo::TypeNode<0x10486440u, 0x104864a4u, 0x10171a28u>::get();
    if (actor != nullptr && checkActorType(actor, typeInfo) &&
        (static_cast<u16>(actor->mEquipFlags) & 0x2u) != 0u &&
        static_cast<u32>(actor->mEquipSlotA) == static_cast<u32>(actor->mEquipSlotB)) {
        botw::abi::call<void>(0x037b8284u, this, guestCString(0x10171a50u, "Throw"), params);
    } else {
        botw::abi::call<void>(0x037b8284u, this, guestCString(0x10171a38u, "Normal"), params);
    }
}

bool WeaponThrowerSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e274u, 0x1048e278u, 0x101719f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101719e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101719d8u>>(type);
}

bool WeaponThrowerSelector::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool WeaponThrowerSelector::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool WeaponThrowerSelector::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0297314c, (&constructAiZero<WeaponThrowerSelector, kAiCtor, 0x10171a80u>));
BOTW_EXPORT(0x029731b0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0297320c, &WeaponThrowerSelector::enter_);
BOTW_EXPORT(0x02973554, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02973590, &aiPostLeave);
BOTW_EXPORT(0x0297359c, &WeaponThrowerSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02973658, &WeaponThrowerSelector::isChangeable);
BOTW_EXPORT(0x02973694, &WeaponThrowerSelector::isFinished);
BOTW_EXPORT(0x029736d0, &WeaponThrowerSelector::isFailed);

} // namespace uking::ai

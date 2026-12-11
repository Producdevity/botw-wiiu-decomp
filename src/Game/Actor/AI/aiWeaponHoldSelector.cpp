#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiWeaponHoldSelector.h"

namespace uking::ai {

void WeaponHoldSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    struct EquipSlot {
        BOTW_PAD(0x00, 0xc);
        u8 mIsSheathed{};
        BOTW_PAD(0xd, 0x3);
    };
    BOTW_CHECK_SIZE(EquipSlot, 0x10);
    BOTW_CHECK_OFFSET(EquipSlot, mIsSheathed, 0xc);

    if (auto* slots = virtualCall<const EquipSlot*>(rawPtr(mActor), 0xe8u, 97u)) {
        const u32 idx = static_cast<u32>(*rawPtr(mWeaponIdx_s));
        const EquipSlot& slot = (idx < 6u) ? slots[idx] : slots[0];
        if (slot.mIsSheathed != 0u) {
            aiChangeChildRaw(this, rodataStr<0x1017106cu>("納刀"), params);
            return;
        }
    }
    aiChangeChildRaw(this, rodataStr<0x10171074u>("抜刀"), params);
}

bool WeaponHoldSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e244u, 0x1048e248u, 0x1017105cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1017104cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1017103cu>>(type);
}

BOTW_EXPORT(0x029707dc, (&constructAiZero<WeaponHoldSelector, kAiCtor, 0x101710a0u>));
BOTW_EXPORT(0x02970848, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029708a4, &WeaponHoldSelector::enter_);
BOTW_EXPORT(0x02970c40, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02970c7c, &aiPostLeave);
BOTW_EXPORT(0x02970c88, &WeaponHoldSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

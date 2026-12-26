// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyChangeWeapon.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct WeaponSlotView {
    gptr<void> mMgr;
    be<s32> mHandle;
    u8 mFlag8;
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_OFFSET(WeaponSlotView, mMgr, 0x00);
BOTW_CHECK_OFFSET(WeaponSlotView, mHandle, 0x04);
BOTW_CHECK_OFFSET(WeaponSlotView, mFlag8, 0x08);
BOTW_CHECK_SIZE(WeaponSlotView, 0x0c);

struct EnemyWeaponActorView {
    BOTW_PAD(0x00, 0x838);
    be<u32> mSlotCount;
    gptr<WeaponSlotView> mSlots;
};
BOTW_CHECK_OFFSET(EnemyWeaponActorView, mSlotCount, 0x838);
BOTW_CHECK_OFFSET(EnemyWeaponActorView, mSlots, 0x83c);

struct WeaponLockView {
    u8 mLocked{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mActor{};
    u8 mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_OFFSET(WeaponLockView, mLocked, 0x00);
BOTW_CHECK_OFFSET(WeaponLockView, mActor, 0x04);
BOTW_CHECK_OFFSET(WeaponLockView, mFlag8, 0x08);
BOTW_CHECK_SIZE(WeaponLockView, 0x0c);

} // namespace

void EnemyChangeWeapon::leave_() {
    auto* enemy = dynamicCastActor<EnemyWeaponActorView, 0x104867bcu, 0x104867b8u, 0x10038c54u>(
        detail::ptrOf(mActor));
    auto* equipCtrl = detail::vcallAt<void*>(enemy, 0xe8, 0x314);
    if (botw::abi::call<u32>(0x033bccd8u, equipCtrl, 0u) != 0u) {
        return;
    }
    const s32 slotIdx = static_cast<s32>(mSelectedWeaponSlot);
    if (slotIdx == -1) {
        return;
    }

    auto* slots = detail::ptrOf(enemy->mSlots);
    auto* slot =
        (static_cast<u32>(slotIdx) < static_cast<u32>(enemy->mSlotCount)) ? &slots[slotIdx] : slots;

    botw::GuestLocal<WeaponLockView> lock;
    lock->mActor = nullptr;
    lock->mFlag8 = 0;
    lock->mLocked = 0;

    if (static_cast<s32>(slot->mHandle) == -1) {
        botw::abi::call<void>(0x031f9dc0u, lock.ptr(), nullptr);
        botw::abi::call<void>(0x031f9d70u, lock.ptr(), 2u);
        return;
    }

    auto* guardObj = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(slot->mMgr));
    auto* rawActor = botw::abi::call<ksys::act::Actor*>(0x0378d8dcu, detail::ptrOf(slot->mMgr),
                                                        static_cast<s32>(slot->mHandle),
                                                        static_cast<u32>(slot->mFlag8));

    void* locked = nullptr;
    if (rawActor) {
        auto* casted = dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x10038c14u>(rawActor);
        locked = botw::abi::call<void*>(0x031f9dc0u, lock.ptr(), casted);
    }
    if (guardObj) {
        botw::abi::call<void>(0x030bb69cu, guardObj);
    }
    if (locked) {
        botw::abi::call<void>(0x030e0bd0u, lock.ptr(), 0u);
    }
    botw::abi::call<void>(0x031f9d70u, lock.ptr(), 2u);
}

void EnemyChangeWeapon::loadParams_() {
    getAITreeVariable(&mEquipWeaponBufIndex_a, "EquipWeaponBufIndex");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool EnemyChangeWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488160u, 0x10488164u, 0x10038c04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10038bf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10038be4u>>(type);
}

void EnemyChangeWeapon::calc_() {
    constexpr u32 kUpdateWeapon = 0x021841a8u;
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) == 0u &&
        detail::vcallAt<u32>(this, 0x0c, 0x24) == 0u) {
        switch (static_cast<s32>(mState)) {
        case 1:
            botw::abi::call<void>(0x02183954u, this);
            break;
        case 2:
            botw::abi::call<void>(0x02183b9cu, this);
            break;
        case 3:
            botw::abi::call<void>(0x02183ee8u, this);
            break;
        default:
            break;
        }
    }
    botw::abi::call<void>(kUpdateWeapon, this, static_cast<s32>(mPrevWeaponSlot));
    botw::abi::call<void>(kUpdateWeapon, this, static_cast<s32>(mSelectedWeaponSlot));
}

BOTW_EXPORT(0x021838e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021844dc, &EnemyChangeWeapon::leave_);
BOTW_EXPORT(0x021846ac, &EnemyChangeWeapon::loadParams_);
BOTW_EXPORT(0x021849e8, &EnemyChangeWeapon::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021843e0, &EnemyChangeWeapon::calc_);

} // namespace uking::action

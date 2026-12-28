// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/AI/aiWeaponEquipEnemyWakeUp.h"

namespace uking::ai {

namespace {

using WeaponEquipEnemyTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10170e78u>;
using WeaponActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486440u, 0x104864a4u, 0x10170e58u>;

u32 getWeaponLink(void* enemy, u32 idx) {
    const u32 count = fieldAt<be<u32>>(enemy, 0x838);
    u32 base = fieldAt<be<u32>>(enemy, 0x83C);
    if (idx < count)
        base += idx * 12u;
    return base;
}

void* findWeaponInRange(void* actor, s32 idx, const be<f32>* range) {
    if (idx < 0)
        return nullptr;
    void* enemy = dynamicCast<WeaponEquipEnemyTypeNode>(actor, 0xE8u);
    if (!enemy)
        return nullptr;
    const u32 link = getWeaponLink(enemy, static_cast<u32>(idx));
    void* raw = botw::abi::call<void*>(0x0378de50u, link, 0u, 0u);
    void* weapon = dynamicCast<WeaponActorTypeNode>(raw, 0xE8u);
    if (!weapon)
        return nullptr;

    const f32 dz = static_cast<f32>(fieldAt<be<f32>>(weapon, 0x224u)) -
                   static_cast<f32>(fieldAt<be<f32>>(enemy, 0x224u));
    const f32 dx = static_cast<f32>(fieldAt<be<f32>>(weapon, 0x204u)) -
                   static_cast<f32>(fieldAt<be<f32>>(enemy, 0x204u));
    const f32 sq_dist = std::fmaf(dx, dx, dz * dz);
    const f32 zero_f = static_cast<f32>(botw::global_at<be<f32>, 0x10170ed0u>());
    const f32 inv = (sq_dist > zero_f) ? invSqrt(sq_dist) : zero_f;
    return (inv * sq_dist < static_cast<f32>(*range)) ? weapon : nullptr;
}

} // namespace

void WeaponEquipEnemyWakeUp::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mShieldIdx_s, "ShieldIdx");
    getStaticParam(&mWeaponGetRange_s, "WeaponGetRange");
}

bool WeaponEquipEnemyWakeUp::init_(sead::Heap* heap) { return true; }

void WeaponEquipEnemyWakeUp::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* enemy = dynamicCast<WeaponEquipEnemyTypeNode>(static_cast<void*>(mActor), 0xE8u)) {
        const u32 link = getWeaponLink(enemy, static_cast<u32>(static_cast<s32>(*mWeaponIdx_s)));
        void* raw = botw::abi::call<void*>(0x0378de50u, link, 0u, 0u);
        void* weapon = dynamicCast<WeaponActorTypeNode>(raw, 0xE8u);
        botw::abi::call<void>(0x020194ecu, enemy, weapon);
    }
    botw::abi::call<void>(0x0296fabcu, this);
}

void WeaponEquipEnemyWakeUp::calc_() {
    auto* child = vcallGetCurrentChild();
    if (!aiIsChildFinished(child) && !aiIsChildFailed(child))
        return;

    botw::GuestLocal<sead::SafeString> key1(rodataStr<0x10170edcu>(""));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key1.ptr()) == 0u) {
        botw::GuestLocal<sead::SafeString> key2(rodataStr<0x10170ee8u>(""));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key2.ptr()) == 0u) {
            if (void* weapon = findWeaponInRange(rawPtr(mActor), static_cast<s32>(*mWeaponIdx_s),
                                                 rawPtr(mWeaponGetRange_s))) {
                botw::abi::call<void>(0x0296fcacu, this, weapon);
                return;
            }
        } else {
            if (void* weapon = findWeaponInRange(rawPtr(mActor), static_cast<s32>(*mShieldIdx_s),
                                                 rawPtr(mWeaponGetRange_s))) {
                botw::abi::call<void>(0x0296fbf8u, this, weapon);
                return;
            }
        }
    }

    setFinished();
}

void WeaponEquipEnemyWakeUp::leave_() {
    if (void* enemy = dynamicCast<WeaponEquipEnemyTypeNode>(static_cast<void*>(mActor), 0xE8u)) {
        const u32 link = getWeaponLink(enemy, static_cast<u32>(static_cast<s32>(*mWeaponIdx_s)));
        void* raw = botw::abi::call<void*>(0x0378de50u, link, 0u, 0u);
        void* weapon = dynamicCast<WeaponActorTypeNode>(raw, 0xE8u);
        botw::abi::call<void>(0x020196d0u, enemy, weapon);
        void* equipped =
            botw::abi::call<void*>(0x0294d734u, enemy, static_cast<s32>(*mWeaponIdx_s));
        botw::abi::call<void>(0x020196d0u, enemy, equipped);
    }
}

bool WeaponEquipEnemyWakeUp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e240u, 0x1048e23cu, 0x10170e28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10170e18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10170e08u>>(type);
}

BOTW_EXPORT(0x029702c4, &WeaponEquipEnemyWakeUp::loadParams_);

BOTW_EXPORT(0x0296fa60, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0296fab4, &WeaponEquipEnemyWakeUp::init_);
BOTW_EXPORT(0x0296facc, &WeaponEquipEnemyWakeUp::enter_);
BOTW_EXPORT(0x0296fd60, &WeaponEquipEnemyWakeUp::calc_);
BOTW_EXPORT(0x02970184, &WeaponEquipEnemyWakeUp::leave_);
BOTW_EXPORT(0x02970720, &WeaponEquipEnemyWakeUp::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0296f9d4, (&constructAiZero<WeaponEquipEnemyWakeUp, kAiCtor, 0x10170f2cu>));

} // namespace uking::ai

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalBattleAggressive.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AnimalBattleAggressive::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mForceAttackTimer_s, "ForceAttackTimer");
    getStaticParam(&mCounterAttackTimer_s, "CounterAttackTimer");
    getStaticParam(&mForceAttackRange_s, "ForceAttackRange");
    getStaticParam(&mCounterAttackRange_s, "CounterAttackRange");
    getAITreeVariable(&mAnimalEnableCounterFlag_a, "AnimalEnableCounterFlag");
}

bool AnimalBattleAggressive::init_(sead::Heap* heap) { return true; }

void AnimalBattleAggressive::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02596b9cu, this, params);
    botw::abi::call<void>(0x024ce5bcu, this);
    const f32 force_timer = static_cast<f32>(static_cast<s32>(*mForceAttackTimer_s));
    fieldAt<be<f32>>(this, 0x60) = force_timer;
    fieldAt<be<f32>>(this, 0x64) = force_timer;
    fieldAt<be<f32>>(this, 0x68) = -1.0f;
    const f32 counter_timer = static_cast<f32>(static_cast<s32>(*mCounterAttackTimer_s));
    fieldAt<be<f32>>(this, 0x6C) = counter_timer;
    fieldAt<be<f32>>(this, 0x70) = counter_timer;
    fieldAt<be<f32>>(this, 0x74) = -1.0f;
    if (botw::abi::call<bool>(0x030e9a80u, this, 0u)) {
        virtualCall<void>(this, 0x0Cu, 43);
        return;
    }
    if (virtualCall<bool>(this, 0x0Cu, 39) && virtualCall<bool>(this, 0x0Cu, 40)) {
        virtualCall<void>(this, 0x0Cu, 37);
        return;
    }
    virtualCall<void>(this, 0x0Cu, 36);
}

void AnimalBattleAggressive::leave_() { botw::abi::call<void>(0x02596e60u, this); }

bool AnimalBattleAggressive::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b290u, 0x1048b28cu, 0x100c95e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100c95c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c95b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c95a8u>>(type);
}

BOTW_EXPORT(0x024cee10, &AnimalBattleAggressive::loadParams_);

BOTW_EXPORT(0x024ce560, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024ce5b4, &AnimalBattleAggressive::init_);
BOTW_EXPORT(0x024ce648, &AnimalBattleAggressive::enter_);
BOTW_EXPORT(0x024cee0c, &AnimalBattleAggressive::leave_);
BOTW_EXPORT(0x024cf5bc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024cf680, &AnimalBattleAggressive::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDynamicAttackPowerExplode.h"

namespace uking::action {

void DynamicAttackPowerExplode::loadParams_() {
    botw::abi::call<void>(0x0217e004u, this); // base::loadParams_
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mMinDamage_s, "MinDamage");
    getStaticParam(&mPlayerDamage_s, "PlayerDamage");
}

bool DynamicAttackPowerExplode::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104880d0u, 0x104880d4u, 0x10036d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x104880c8u, 0x104880ccu, 0x10036d20u>,
        sead::RuntimeTypeInfo::TypeNode<0x104880c0u, 0x104880c4u, 0x10036d10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10036d00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10036cf0u>>(type);
}

bool DynamicAttackPowerExplode::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0217dff4u, this, heap);
}
void DynamicAttackPowerExplode::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0217dff8u, this, params);
}
void DynamicAttackPowerExplode::calc_() { botw::abi::tail_call<void>(0x0217dffcu, this); }
void DynamicAttackPowerExplode::leave_() { botw::abi::tail_call<void>(0x0217e000u, this); }

BOTW_EXPORT(0x0217b704, &DynamicAttackPowerExplode::init_);
BOTW_EXPORT(0x0217b708, &DynamicAttackPowerExplode::enter_);
BOTW_EXPORT(0x0217b70c, &DynamicAttackPowerExplode::calc_);
BOTW_EXPORT(0x0217b710, &DynamicAttackPowerExplode::leave_);
BOTW_EXPORT(0x0217b714, &DynamicAttackPowerExplode::loadParams_);

BOTW_EXPORT(0x0217b6b0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0217dfa0u>);
BOTW_EXPORT(0x0217b994, &DynamicAttackPowerExplode::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

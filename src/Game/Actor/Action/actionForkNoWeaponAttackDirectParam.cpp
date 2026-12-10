// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNoWeaponAttackDirectParam.h"

namespace uking::action {

bool ForkNoWeaponAttackDirectParam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ca8u, 0x10488cacu, 0x10057398u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488c98u, 0x10488c9cu, 0x10057388u>,
        sead::RuntimeTypeInfo::TypeNode<0x104889c8u, 0x104889ccu, 0x10057378u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x10057368u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10057358u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10057348u>>(type);
}

bool ForkNoWeaponAttackDirectParam::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022168e0u, this, heap);
}
void ForkNoWeaponAttackDirectParam::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022168e4u, this, params);
}
void ForkNoWeaponAttackDirectParam::calc_() { botw::abi::tail_call<void>(0x022168e8u, this); }
void ForkNoWeaponAttackDirectParam::leave_() { botw::abi::tail_call<void>(0x022169d8u, this); }

void ForkNoWeaponAttackDirectParam::loadParams_() {
    botw::abi::call<void>(0x02216a0cu, this);
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mGuardBreakPower_s, "GuardBreakPower");
    getStaticParam(&mImpulse_s, "Impulse");
}

BOTW_EXPORT(0x022181cc, &ForkNoWeaponAttackDirectParam::loadParams_);
BOTW_EXPORT(0x022181bc, &ForkNoWeaponAttackDirectParam::init_);
BOTW_EXPORT(0x022181c0, &ForkNoWeaponAttackDirectParam::enter_);
BOTW_EXPORT(0x022181c4, &ForkNoWeaponAttackDirectParam::calc_);
BOTW_EXPORT(0x022181c8, &ForkNoWeaponAttackDirectParam::leave_);
BOTW_EXPORT(0x02218168, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221688cu>);
BOTW_EXPORT(0x02218408, &ForkNoWeaponAttackDirectParam::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

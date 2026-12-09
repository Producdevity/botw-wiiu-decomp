// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkWeaponShockWaveCheckValue.h"

namespace uking::action {

void ForkWeaponShockWaveCheckValue::loadParams_() {
    botw::abi::call<void>(0x02229c50u, this); // uking::action::ForkWeaponShockWave::loadParams_
    getStaticParam(&mAtEventValue_s, "AtEventValue");
}

bool ForkWeaponShockWaveCheckValue::init_(sead::Heap* heap) { return true; }

void ForkWeaponShockWaveCheckValue::leave_() {}

bool ForkWeaponShockWaveCheckValue::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e9cu, 0x10488ea0u, 0x1005bf40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488e94u, 0x10488e98u, 0x1005bf30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005bf20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005bf10u>>(type);
}

void ForkWeaponShockWaveCheckValue::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02229798u, this, params);
}
void ForkWeaponShockWaveCheckValue::calc_() { botw::abi::tail_call<void>(0x02229bf4u, this); }

BOTW_EXPORT(0x0222a280, &ForkWeaponShockWaveCheckValue::enter_);
BOTW_EXPORT(0x0222a284, &ForkWeaponShockWaveCheckValue::calc_);
BOTW_EXPORT(0x0222a28c, &ForkWeaponShockWaveCheckValue::loadParams_);

BOTW_EXPORT(0x0222a224, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02229744u>);
BOTW_EXPORT(0x0222a278, &ForkWeaponShockWaveCheckValue::init_);
BOTW_EXPORT(0x0222a288, &ForkWeaponShockWaveCheckValue::leave_);
BOTW_EXPORT(0x0222a538, &ForkWeaponShockWaveCheckValue::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

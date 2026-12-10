// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNoWeaponAttackAllTime.h"

namespace uking::action {

void ForkNoWeaponAttackAllTime::loadParams_() {
    botw::abi::call<void>(0x022177b4u, this); // uking::action::ForkNoWeaponAttackBase::loadParams_
    getStaticParam(&mAtDirString_s, "AtDirString");
}

bool ForkNoWeaponAttackAllTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889d0u, 0x104889d4u, 0x10056e8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104889c8u, 0x104889ccu, 0x10056e7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x10056e6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10056e5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10056e4cu>>(type);
}

bool ForkNoWeaponAttackAllTime::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221776cu, this, heap);
}
void ForkNoWeaponAttackAllTime::calc_() { botw::abi::tail_call<void>(0x022177acu, this); }

void ForkNoWeaponAttackAllTime::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02217774u, this);
    botw::abi::call<void>(0x0221799cu, this, &mAtDirString_s);
}

void ForkNoWeaponAttackAllTime::leave_() {
    botw::abi::call<void>(0x02217c54u, this);
    botw::abi::call<void>(0x022177b0u, this);
}

BOTW_EXPORT(0x02216f80, &ForkNoWeaponAttackAllTime::enter_);
BOTW_EXPORT(0x02216fbc, &ForkNoWeaponAttackAllTime::leave_);
BOTW_EXPORT(0x02216f7c, &ForkNoWeaponAttackAllTime::init_);
BOTW_EXPORT(0x02216fb8, &ForkNoWeaponAttackAllTime::calc_);
BOTW_EXPORT(0x02216ff0, &ForkNoWeaponAttackAllTime::loadParams_);

BOTW_EXPORT(0x02216f28, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022176f0u>);
BOTW_EXPORT(0x0221712c, &ForkNoWeaponAttackAllTime::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

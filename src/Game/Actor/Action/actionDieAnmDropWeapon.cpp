// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDieAnmDropWeapon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DieAnmDropWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ed8u, 0x10487edcu, 0x10031cccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487ed0u, 0x10487ed4u, 0x10031cbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10031cacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10031c9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10031c8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10031c7cu>>(type);
}

void DieAnmDropWeapon::loadParams_() {
    botw::abi::call<void>(0x0215fe78u, this);
    getStaticParam(&mWeaponDropSpeedY_s, "WeaponDropSpeedY");
}

void DieAnmDropWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0215fda8u, this);
    botw::abi::call<void>(0x0216021cu, this);
}

BOTW_EXPORT(0x02160290, &DieAnmDropWeapon::enter_);
BOTW_EXPORT(0x021602c4, &DieAnmDropWeapon::loadParams_);
BOTW_EXPORT(0x0216040c, &DieAnmDropWeapon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02160154, &constructActionWithPad<DieAnmDropWeapon, 0x10031cf8u, 0x0215fd0cu, 0x10u>);

} // namespace uking::action

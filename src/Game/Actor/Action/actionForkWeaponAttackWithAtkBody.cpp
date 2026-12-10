// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkWeaponAttackWithAtkBody.h"

namespace uking::action {

bool ForkWeaponAttackWithAtkBody::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e8cu, 0x10488e90u, 0x1005bbc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488e84u, 0x10488e88u, 0x1005bbb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488e7cu, 0x10488e80u, 0x1005bba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x1005bb98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005bb88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005bb78u>>(type);
}

bool ForkWeaponAttackWithAtkBody::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022289e8u, this, heap);
}
void ForkWeaponAttackWithAtkBody::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022289f0u, this, params);
}
void ForkWeaponAttackWithAtkBody::calc_() { botw::abi::tail_call<void>(0x02228a30u, this); }
void ForkWeaponAttackWithAtkBody::leave_() { botw::abi::tail_call<void>(0x02228b14u, this); }

void ForkWeaponAttackWithAtkBody::loadParams_() {
    botw::abi::call<void>(0x02228684u, this);
    getStaticParam(&mAtkBodyName_s, "AtkBodyName");
}

BOTW_EXPORT(0x022290a0, &ForkWeaponAttackWithAtkBody::loadParams_);
BOTW_EXPORT(0x02229090, &ForkWeaponAttackWithAtkBody::init_);
BOTW_EXPORT(0x02229094, &ForkWeaponAttackWithAtkBody::enter_);
BOTW_EXPORT(0x02229098, &ForkWeaponAttackWithAtkBody::calc_);
BOTW_EXPORT(0x0222909c, &ForkWeaponAttackWithAtkBody::leave_);
BOTW_EXPORT(0x0222903c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02228630u>);
BOTW_EXPORT(0x0222952c, &ForkWeaponAttackWithAtkBody::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

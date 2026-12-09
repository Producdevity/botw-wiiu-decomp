// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantArmorEquip.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GiantArmorEquip::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890d0u, 0x104890d4u, 0x10063944u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879f8u, 0x104879fcu, 0x10063934u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10063914u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10063904u>>(type);
}

void GiantArmorEquip::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x03261774u, this, params);
}
void GiantArmorEquip::calc_() { botw::abi::tail_call<void>(0x03261828u, this); }
void GiantArmorEquip::leave_() { botw::abi::tail_call<void>(0x0326182cu, this); }
void GiantArmorEquip::loadParams_() { botw::abi::tail_call<void>(0x032613e4u, this); }

BOTW_EXPORT(0x02258e18, &GiantArmorEquip::enter_);
BOTW_EXPORT(0x02258e1c, &GiantArmorEquip::calc_);
BOTW_EXPORT(0x02258e20, &GiantArmorEquip::leave_);
BOTW_EXPORT(0x02258e24, &GiantArmorEquip::loadParams_);
BOTW_EXPORT(0x02258ff4, &GiantArmorEquip::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02258d28, &constructActionWithPad<GiantArmorEquip, 0x1006397cu, 0x03261350u, 0x78u>);

} // namespace uking::action

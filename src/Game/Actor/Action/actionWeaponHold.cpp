// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWeaponHold.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WeaponHold::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048afe8u, 0x1048afecu, 0x100bc66cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100bc65cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100bc64cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100bc63cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100bc62cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bc61cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bc60cu>>(type);
}

void WeaponHold::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02344914u, this, params);
}
void WeaponHold::leave_() { botw::abi::tail_call<void>(0x02344990u, this); }

void WeaponHold::loadParams_() {
    botw::abi::call<void>(0x02344994u, this);
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

BOTW_EXPORT(0x02463128, &WeaponHold::loadParams_);
BOTW_EXPORT(0x024630a4, &WeaponHold::enter_);
BOTW_EXPORT(0x02463124, &WeaponHold::leave_);
BOTW_EXPORT(0x024632b4, &WeaponHold::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02462fd4, &constructActionWithPad<WeaponHold, 0x100bc690u, 0x02344874u, 0x14u>);

} // namespace uking::action

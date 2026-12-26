// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWeaponHold.h"

#include "Game/Actor/Action/actionCommon.h"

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

bool WeaponHold::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x02463264, &WeaponHold::isFinished);
BOTW_EXPORT(0x02463128, &WeaponHold::loadParams_);
BOTW_EXPORT(0x024630a4, &WeaponHold::enter_);
BOTW_EXPORT(0x02463124, &WeaponHold::leave_);
BOTW_EXPORT(0x024632b4, &WeaponHold::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02462fd4, &constructActionWithPad<WeaponHold, 0x100bc690u, 0x02344874u, 0x14u>);

} // namespace uking::action

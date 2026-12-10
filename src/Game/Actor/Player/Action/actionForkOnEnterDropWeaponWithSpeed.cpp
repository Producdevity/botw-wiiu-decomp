// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionForkOnEnterDropWeaponWithSpeed.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkOnEnterDropWeaponWithSpeed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdb4u, 0x10490eb4u, 0x101c8168u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488a34u, 0x10488a38u, 0x101c8158u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c8148u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c8138u>>(type);
}

bool ForkOnEnterDropWeaponWithSpeed::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021fd330u, this, heap);
}
void ForkOnEnterDropWeaponWithSpeed::calc_() { botw::abi::tail_call<void>(0x021fd348u, this); }
void ForkOnEnterDropWeaponWithSpeed::leave_() { botw::abi::tail_call<void>(0x021fd34cu, this); }
void ForkOnEnterDropWeaponWithSpeed::loadParams_() {
    botw::abi::tail_call<void>(0x021fd350u, this);
}

void ForkOnEnterDropWeaponWithSpeed::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x021fd338u, this);
    botw::abi::call<void>(0x021fd424u, this);
}

BOTW_EXPORT(0x02c5f96c, &ForkOnEnterDropWeaponWithSpeed::enter_);
BOTW_EXPORT(0x02c5f968, &ForkOnEnterDropWeaponWithSpeed::init_);
BOTW_EXPORT(0x02c5f9a0, &ForkOnEnterDropWeaponWithSpeed::calc_);
BOTW_EXPORT(0x02c5f9a4, &ForkOnEnterDropWeaponWithSpeed::leave_);
BOTW_EXPORT(0x02c5f9a8, &ForkOnEnterDropWeaponWithSpeed::loadParams_);
BOTW_EXPORT(0x02c5f914, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021fd2dcu>);
BOTW_EXPORT(0x02c5fa8c, &ForkOnEnterDropWeaponWithSpeed::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x02c5f8b0,
    &constructActionWithPad<ForkOnEnterDropWeaponWithSpeed, 0x101c8180u, 0x021fd248u, 0x14u>);

} // namespace uking::action

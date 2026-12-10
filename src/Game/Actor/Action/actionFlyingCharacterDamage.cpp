// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterDamage.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FlyingCharacterDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104886acu, 0x104886b0u, 0x10047c5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488688u, 0x10488684u, 0x10047c4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488680u, 0x1048867cu, 0x10047c3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10047c2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10047c1cu>>(type);
}

bool FlyingCharacterDamage::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021d5514u, this, heap);
}
void FlyingCharacterDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021d5860u, this, params);
}
void FlyingCharacterDamage::calc_() { botw::abi::tail_call<void>(0x021d59ccu, this); }
void FlyingCharacterDamage::leave_() { botw::abi::tail_call<void>(0x021d5a28u, this); }
void FlyingCharacterDamage::loadParams_() { botw::abi::tail_call<void>(0x021d5a2cu, this); }

BOTW_EXPORT(0x021d77b0, &FlyingCharacterDamage::init_);
BOTW_EXPORT(0x021d77b4, &FlyingCharacterDamage::enter_);
BOTW_EXPORT(0x021d77b8, &FlyingCharacterDamage::calc_);
BOTW_EXPORT(0x021d77bc, &FlyingCharacterDamage::leave_);
BOTW_EXPORT(0x021d77c0, &FlyingCharacterDamage::loadParams_);
BOTW_EXPORT(0x021d786c, &FlyingCharacterDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021d79ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d54c0u>);

BOTW_EXPORT(0x021d774c,
            &constructActionWithPad<FlyingCharacterDamage, 0x10047c6cu, 0x021d53acu, 0x84u>);

} // namespace uking::action

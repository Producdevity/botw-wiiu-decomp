// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelDrawWeapon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool LynelDrawWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104899ecu, 0x104899f0u, 0x1007ad10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488c10u, 0x10488c14u, 0x1007ad00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488c08u, 0x10488c0cu, 0x1007acf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007ace0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007acd0u>>(type);
}

bool LynelDrawWeapon::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02212854u, this, heap);
}
void LynelDrawWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02212858u, this, params);
}
void LynelDrawWeapon::leave_() { botw::abi::tail_call<void>(0x022128b0u, this); }
void LynelDrawWeapon::loadParams_() { botw::abi::tail_call<void>(0x022128b4u, this); }

BOTW_EXPORT(0x022ec9e8, &LynelDrawWeapon::init_);
BOTW_EXPORT(0x022ec9ec, &LynelDrawWeapon::enter_);
BOTW_EXPORT(0x022eca74, &LynelDrawWeapon::leave_);
BOTW_EXPORT(0x022eca78, &LynelDrawWeapon::loadParams_);
BOTW_EXPORT(0x022ec994, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02212800u>);
BOTW_EXPORT(0x022ecb5c, &LynelDrawWeapon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022ec930, &constructActionWithPad<LynelDrawWeapon, 0x1007ad28u, 0x0221279cu, 0x1cu>);

} // namespace uking::action

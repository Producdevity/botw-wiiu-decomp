// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoGetWeapon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DemoGetWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e48u, 0x10487e4cu, 0x10030614u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e38u, 0x10487e3cu, 0x10030604u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100305f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100305e4u>>(type);
}

bool DemoGetWeapon::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x031124f8u, this, heap);
}
void DemoGetWeapon::loadParams_() { botw::abi::tail_call<void>(0x03112500u, this); }

BOTW_EXPORT(0x021589a0, &DemoGetWeapon::init_);
BOTW_EXPORT(0x021589a4, &DemoGetWeapon::loadParams_);
BOTW_EXPORT(0x02158804, &ksys::act::ai::ActionBase::destroyBaseDefault<0x03112434u>);
BOTW_EXPORT(0x02158c74, &DemoGetWeapon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021587a0, &constructActionWithPad<DemoGetWeapon, 0x10030668u, 0x031123d0u, 0x0u>);

} // namespace uking::action

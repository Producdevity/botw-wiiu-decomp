// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurnAndChargeAndShoot.h"

namespace uking::action {

bool TurnAndChargeAndShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad40u, 0x1048ad3cu, 0x100b3f68u>,
        sead::RuntimeTypeInfo::TypeNode<0x104872bcu, 0x104872c0u, 0x100b3f58u>,
        sead::RuntimeTypeInfo::TypeNode<0x104872b4u, 0x104872b8u, 0x100b3f48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b3f38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3f28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b3f18u>>(type);
}

bool TurnAndChargeAndShoot::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020e0d30u, this, heap);
}
void TurnAndChargeAndShoot::calc_() { botw::abi::tail_call<void>(0x020e0d3cu, this); }
void TurnAndChargeAndShoot::leave_() { botw::abi::tail_call<void>(0x020e0e20u, this); }

void TurnAndChargeAndShoot::loadParams_() {
    botw::abi::call<void>(0x020e0ef8u, this);
    getStaticParam(&mRotSpeed_s, "RotSpeed");
}

BOTW_EXPORT(0x02430e50, &TurnAndChargeAndShoot::loadParams_);
BOTW_EXPORT(0x02430df0, &TurnAndChargeAndShoot::init_);
BOTW_EXPORT(0x02430e48, &TurnAndChargeAndShoot::calc_);
BOTW_EXPORT(0x02430e4c, &TurnAndChargeAndShoot::leave_);
BOTW_EXPORT(0x02430d9c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020e0cd4u>);
BOTW_EXPORT(0x024314d8, &TurnAndChargeAndShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

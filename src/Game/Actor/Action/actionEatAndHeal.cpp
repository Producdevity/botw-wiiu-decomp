// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEatAndHeal.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EatAndHeal::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488108u, 0x1048810cu, 0x10037228u>,
        sead::RuntimeTypeInfo::TypeNode<0x104873dcu, 0x104873e0u, 0x10037218u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10037208u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100371f8u>>(type);
}

bool EatAndHeal::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020c2b54u, this, heap);
}
void EatAndHeal::calc_() { botw::abi::tail_call<void>(0x020c2c84u, this); }
void EatAndHeal::leave_() { botw::abi::tail_call<void>(0x020c30d0u, this); }
void EatAndHeal::loadParams_() { botw::abi::tail_call<void>(0x020c30d4u, this); }

BOTW_EXPORT(0x0217c5c8, &EatAndHeal::init_);
BOTW_EXPORT(0x0217c720, &EatAndHeal::calc_);
BOTW_EXPORT(0x0217c724, &EatAndHeal::leave_);
BOTW_EXPORT(0x0217c728, &EatAndHeal::loadParams_);
BOTW_EXPORT(0x0217c574, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020c2b00u>);
BOTW_EXPORT(0x0217cd10, &EatAndHeal::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0217c510, &constructActionWithPad<EatAndHeal, 0x100372a0u, 0x020c2a28u, 0x18u>);

} // namespace uking::action

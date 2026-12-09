// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWizzrobeChanceTime.h"

namespace uking::action {

bool WizzrobeChanceTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b038u, 0x1048b03cu, 0x100bda5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487928u, 0x10487924u, 0x100bda4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487920u, 0x1048791cu, 0x100bda3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bda2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bda1cu>>(type);
}

bool WizzrobeChanceTime::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022a01c0u, this, heap);
}

void WizzrobeChanceTime::leave_() { botw::abi::tail_call<void>(0x022a02a8u, this); }

void WizzrobeChanceTime::loadParams_() {
    botw::abi::call<void>(0x022a02acu, this); // base::loadParams_
    getStaticParam(&mDefaultCounter_s, "DefaultCounter");
    getStaticParam(&mDamageCounter_s, "DamageCounter");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0246addc, &WizzrobeChanceTime::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0246aa08, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022316e4u>);
BOTW_EXPORT(0x0246aa5c, &WizzrobeChanceTime::init_);
BOTW_EXPORT(0x0246ac48, &WizzrobeChanceTime::leave_);
BOTW_EXPORT(0x0246ac4c, &WizzrobeChanceTime::loadParams_);

} // namespace uking::action

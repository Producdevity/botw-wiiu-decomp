// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonBeastASPlayFromActiveWp.h"

namespace uking::action {

bool GanonBeastASPlayFromActiveWp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f64u, 0x10488f68u, 0x1005f014u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048888cu, 0x10488890u, 0x1005f004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005eff4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005efe4u>>(type);
}

bool GanonBeastASPlayFromActiveWp::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021eae40u, this, heap);
}
void GanonBeastASPlayFromActiveWp::calc_() { botw::abi::tail_call<void>(0x021eaf7cu, this); }
void GanonBeastASPlayFromActiveWp::leave_() { botw::abi::tail_call<void>(0x021eb0e4u, this); }

void GanonBeastASPlayFromActiveWp::loadParams_() {
    botw::abi::call<void>(0x021eb0e8u, this);
    getStaticParam(&mASName_s, "ASName");
    getAITreeVariable(&mWeakPointActiveFlag_a, "WeakPointActiveFlag");
}

BOTW_EXPORT(0x0223d2c4, &GanonBeastASPlayFromActiveWp::loadParams_);
BOTW_EXPORT(0x0223d12c, &GanonBeastASPlayFromActiveWp::init_);
BOTW_EXPORT(0x0223d2bc, &GanonBeastASPlayFromActiveWp::calc_);
BOTW_EXPORT(0x0223d2c0, &GanonBeastASPlayFromActiveWp::leave_);
BOTW_EXPORT(0x0223d0d8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021eadecu>);
BOTW_EXPORT(0x0223d414, &GanonBeastASPlayFromActiveWp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

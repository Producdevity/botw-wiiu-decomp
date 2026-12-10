// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionElectricParalysis.h"

namespace uking::action {

bool ElectricParalysis::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b30u, 0x10487b34u, 0x100382e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100382d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100382c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100382b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100382a8u>>(type);
}

void ElectricParalysis::leave_() { botw::abi::tail_call<void>(0x023fec98u, this); }

void ElectricParalysis::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02181538, &ElectricParalysis::loadParams_);
BOTW_EXPORT(0x02181534, &ElectricParalysis::leave_);
BOTW_EXPORT(0x02181854, &ElectricParalysis::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02181994, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
